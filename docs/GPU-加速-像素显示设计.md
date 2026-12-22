# GPU 加速：像素显示（"最后一公里"）设计

> 范围声明：本文只做**设计 + 新文件代码骨架**。不修改任何现有文件、不碰设备、不跑 CI。
> 配套骨架：`guest/vfl/rpc/vfl_present.c`（新文件，未纳入现有构建）。

## 1. 现状与要解决的问题

已验证的链路（见 `docs/GPU-加速-转发方案-简化版.md:177-200`）：

```
guest glClearColor/glClear/glViewport
  → libGL_vfl.so 拦截（LD_PRELOAD）
  → AF_VSOCK 6666 → App bridge → unix socket
  → VMM hook → ANGLE(Metal) 渲染
  → VFL_OP_READ_PIXELS → RGBA 回传（实测 [255,0,0,255] 正确）
```

**剩下的问题**：host 已经能算对像素，但 guest 窗口里还看不到。需要在 guest 侧 swap 时把
host 的 RGBA "贴"到窗口对应的 drawing buffer，然后调用**真正的** swap。

原则不变：**guest 侧不写渲染逻辑，只做转发 + 贴像素**。

## 2. 总体数据流（swap 时刻）

```
guest app: glXSwapBuffers(dpy, drawable)
        │
        ▼
libGL_vfl.so 中的 vfl_present 拦截器
        │  1) 取 drawable 尺寸（glXQueryDrawable / eglQuerySurface / 最近 glViewport）
        │  2) vfl_rpc_call(VFL_OP_READ_PIXELS, {x,y,w,h}, pixels)
        │        → vsock → App → VMM → ANGLE glReadPixels → RGBA 回传
        │  3) 贴回 guest drawing buffer
        │       主路径：real_glDrawPixels(...) 写入当前 GL back buffer
        │       回退路径：real swap 之后 XShmPutImage 写窗口 front buffer
        │  4) real_glXSwapBuffers(dpy, drawable)   ← dlsym(RTLD_NEXT)
        ▼
guest 窗口系统照常呈现（我们不再插手）
```

`eglSwapBuffers` 走同一套逻辑，只是尺寸来源换成 `eglQuerySurface`。

## 3. 贴回路径对比

| 路径 | 做法 | 优点 | 缺点 / 限制 |
|---|---|---|---|
| **A. GL back buffer blit** | `dlsym(RTLD_NEXT,"glDrawPixels")` 写入当前 back buffer，**再**真 swap | 不需要 X11/Wayland 细节；顺序正好是"swap 前贴、再 swap"；底行在前的像素布局与 `glReadPixels` 天然一致 | 需要桌面 GL 兼容 profile；GLES2/EGL 没有 `glDrawPixels`；要小心 pixel-store 状态 |
| **B. X11 XShmPutImage** | 直接把 XImage 画到 X drawable | Xorg 环境通用；不依赖 GL 状态 | X 写的是窗口 **front buffer**，必须在**真 swap 之后**画，否则会被 swap 覆盖；需垂直翻转；需 `-lX11 -lXext` 和 XShm 头 |
| **C. Wayland shm buffer** | `wl_shm_pool` → `wl_buffer` → `wl_surface_attach/damage/commit` | Wayland 原生 | 必须先 hook `eglCreateWindowSurface`/wl_surface 拿到 native surface，工作量大；v2 再做 |
| **D. EGL + GL blit** | 拦截 `eglSwapBuffers`，用路径 A 的 `glDrawPixels` | X11-EGL 与 Wayland-EGL 的 GL 兼容上下文都能用 | 同 A；GLES2 需改成"纹理四边形"贴图（属于渲染逻辑，超出本最小方案） |

**最小方案选择**：v1 走 **A 为主 + B 为回退**，两者都在 `glXSwapBuffers` 拦截器里；
`eglSwapBuffers` 拦截器先实现 A（路径 D），Wayland shm（C）留到 v2。

## 4. 最小可落地方案（X11-first）

### 4.1 拦截点与接线

- 新文件 `guest/vfl/rpc/vfl_present.c` 导出 `glXSwapBuffers` / `eglSwapBuffers`。
- 它必须和 `libGL_vfl.c` 编进**同一个** `libGL_vfl.so`，否则 `RTLD_NEXT` 会解析到另一个
  override 库而不是系统 libGL（见 §5.1）。
- 当前 `libGL_vfl.c` 只拦截 5 个函数，**没有**定义 swap，所以现在接入不会符号冲突。
  将来接入 `gl_stubs.c`（666 个函数）时，必须从生成列表里排除 `glXSwapBuffers` /
  `eglSwapBuffers`，统一由本文件定义。
- 激活方式：`vfl-run` 的 `LD_PRELOAD` 不变；只改 `.so` 的链接命令（本次不改）。

### 4.2 每帧步骤

1. `ensure_real()`：`dlsym(RTLD_NEXT, ...)` 解析真函数（只做一次）。
2. 取尺寸：
   - `glXQueryDrawable(dpy, drawable, GLX_WIDTH/GLX_HEIGHT, ...)`；
   - 失败则用最近一次 `glViewport` 的 w/h（提供 `vfl_present_set_viewport()`，
     将来由 `glViewport` 拦截器调用）；
   - 再失败用 64x64（与 host 当前 POC 上限一致）。
3. 读回：`vfl_rpc_call(VFL_OP_READ_PIXELS, int32[4]{x,y,w,h}, buf, &len)`，
   `buf` 容量 `w*h*4`，并校验实际返回长度。
4. 贴回：
   - 主路径 `real_glDrawPixels(w,h,GL_RGBA,GL_UNSIGNED_BYTE,buf)`；
   - 若没有 `glDrawPixels`：记住"像素已就绪"，先调真 swap，再 `XShmPutImage` 到窗口。
5. **无论 RPC 成功与否都调用真 swap**，保证应用不挂死；失败帧显示上一帧/空白。
6. X11 回退细节：`XShmCreateImage` + `shmget/shmat` + `XShmAttach`，
   逐行反向拷贝（host/glReadPixels 底行在前，XImage 顶行在前），
   `glXWaitGL` → `XShmPutImage` → `XSync` → `glXWaitX`。
   生产版应改双 buffer + `XShmCompletionEvent`，避免 `XSync` 阻塞。

### 4.3 尺寸与 host 前置条件（重要）

以下限制来自现有代码，**本次不改，但实现前必须处理**，否则大窗口会失败/读到黑：

| 文件 | 现状 | 需要改成 |
|---|---|---|
| `src/VFLRenderServer.c:51` | `uint8_t result[64*64*4]`（16KB 栈缓冲） | 按 `w*h*4` 堆分配或分块返回 |
| `src/VFLANGLEBackend.c:252` | `need > 64*64*4` 直接返回 -3 | 解除上限（或分块） |
| `src/VFLANGLEBackend.c:177` | pbuffer 固定 16x16 | 按 guest drawable/viewport 重建 pbuffer 或改 FBO |
| `guest/vfl/rpc/vfl_rpc_client.c:68-71` | 只读取 `min(result_len, *rlen)` 字节后关闭连接 | 调用方传足容量即可（本方案已满足）；分块方案需另做 |

因此骨架里加了 `vfl_present_set_host_max(n)`：v1 默认 64（与现有 host 匹配），
host 放宽后设为 0 即按 drawable 尺寸读。

## 5. 难点与对策

### 5.1 避免递归

- 所有"真函数"只通过 `dlsym(RTLD_NEXT, ...)` 取得并缓存在静态指针里；
  `vfl_present.c` **绝不直接调用**任何可能被 override 的 `gl*`/`egl*` 符号。
- 本文件必须与 override 编进**同一个** `.so`。如果单独编成另一个 preload 库，
  `RTLD_NEXT` 会落到 `libGL_vfl.so` 自己身上 → 无限递归。
  更稳妥的备选：显式 `dlopen("libGL.so.1", RTLD_NOW)` 取句柄后 `dlsym(handle, ...)`。
- `static __thread int g_in_present` 作为二道防线：万一间接调用又进了拦截器，
  直接放行真 swap，不再读回。
- `gl_stubs.c` 生成列表需排除 swap 函数（见 §4.1）。

### 5.2 性能

- 1080p RGBA ≈ 8.3 MB/帧，vsock 逐帧传不现实。v1 限定 64x64（POC）→ 640x480（1.2MB）。
- 后续：`wl_shm`/XShm 共享内存替代 RPC 大 payload、脏矩形、菱形双缓冲异步读回、
  降帧率/跳帧、host 侧直接渲染到可共享的 IOSurface 风格 buffer。
- 骨架用全局 `pthread_mutex` 串行化"读回+贴图"，避免多线程同时改像素缓冲。

### 5.3 窗口尺寸同步

- 权威尺寸取 drawable，不取 viewport（viewport 可能只占窗口一角）；
  host 的 `READ_PIXELS` x/y 用最近一次 viewport 的 x/y。
- drawable 变化（用户 resize）时 `ensure_xshm()` 重建 XImage/SHM。
- host pbuffer/FBO 尺寸必须同步（§4.3）；可选新增 `VFL_OP_RESIZE` 或
  `VFL_OP_QUERY_FB` 让 guest 启动时握手，避免猜。

### 5.4 像素方向

- `glReadPixels` 与 `glDrawPixels` 都以**底行优先**，直接 `memcpy` 语义一致，无需翻转。
- `XImage`（`ZPixmap`）是**顶行优先**，X11 回退必须按 `y → h-1-y` 逐行拷贝。

## 6. 代码骨架说明

`guest/vfl/rpc/vfl_present.c`（本次新建）提供：

- `vfl_present_install()` / constructor：解析真函数；
- `vfl_present_set_viewport(x,y,w,h)`：由 GL viewport 拦截器喂尺寸（未来接线）；
- `vfl_present_set_host_max(n)`：host 读回上限（默认 64，0=不限）；
- `void glXSwapBuffers(Display*, GLXDrawable)`：X11 主拦截点（A + B）；
- `void eglSwapBuffers(EGLDisplay, EGLSurface)`：EGL 拦截点（D，A 路径）；
- X11 回退在 `VFL_HAVE_X11` 宏下编译（需要 `X11/Xlib.h`、`X11/extensions/XShm.h`）。

未来接入时的编译示意（**本次不执行**）：

```sh
gcc -shared -fPIC -O2 -DVFL_HAVE_X11 \
    -o /opt/vfl/lib/libGL_vfl.so \
    guest/vfl/rpc/libGL_vfl.c \
    guest/vfl/rpc/vfl_present.c \
    -ldl -lpthread -lX11 -lXext
```

注意：`libGL_vfl.c` 当前用 `#include "vfl_rpc_client.c"` 内联了 client，
所以 `vfl_present.c` 只写 `extern vfl_rpc_call`，**不要**再单独链接 `vfl_rpc_client.c`
（会重复定义）。长期应把 include 改成正常编译+链接。

## 7. 后续验证清单（设备阶段，本次不做）

1. guest 起 64x64 X11 窗口 + `glxgears`（或最小 GLX 程序），`LD_PRELOAD` 新 `.so`；
2. host 清红 → guest 窗口应为红色，与 `READ_PIXELS` 读回值一致；
3. `LD_DEBUG=bindings` 确认 `glXSwapBuffers` 绑定到 override 库，且真 swap 来自系统 libGL；
4. 检查无递归（无栈溢出）、VM 存活、`angle-backend.log` 无异常；
5. 放大窗口前先按 §4.3 改 host，再验证 resize 与 XShm 重建；
6. v2：EGL/Wayland shm、共享内存高帧率、脏矩形。
