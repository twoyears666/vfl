# GPU 加速：转发方案（用户思路，最终版）

## 核心洞察（用户指出）

> "GL 和 VK 最终不都是经过 ANGLE 然后转成 iPad 运行的 Metal 啊"

对。本质就是**转发**：
- guest 产生 GL/VK 调用
- 转发到 iPad
- iPad 用 ANGLE（GL/VK → Metal）执行

guest 侧**不用写驱动**，只要一个薄的 RPC 转发层（拦截 API + 打包参数）。
ANGLE 已经实现了所有 API，我们只做 ABI 转发。

## 架构

```
guest 游戏
   ├─ libGL.so.1 override (LD_PRELOAD)   ─┐
   └─ libvulkan.so.1 override / ICD       ─┤
         拦截 GL/VK 函数，打包成 RPC         │
                                            ↓
                                    vsock 通道
                                            ↓
                              App 主进程转发（vsock → unix socket）
                                            ↓
                              VMM 进程 (有 Metal ✅)
                                   ├─ ANGLE server 端
                                   │   (GL/VK → Metal, arm64e ✅)
                                   └─ Metal GPU
```

## 为什么这个方案对

1. **guest 侧薄**：只拦截+转发，不实现渲染逻辑
2. **host 侧用现成 ANGLE**：GL→Metal、VK→Metal 都是 ANGLE 现成能力
3. **跨发行版**：脚本 + 环境变量注入（LD_PRELOAD / VK_ICD_FILENAMES），不改系统文件
4. **不碰 VZ 内部**：不用 hook codesign 保护的 virtio-gpu，避免所有 SIGSEGV

## 工作量

- guest RPC 转发层：中（拦截 50-80 个常用 GL 函数 + Vulkan 入口）
- host ANGLE server：中（RPC 解包 + 调 ANGLE）
- vsock 转发：小
- 脚本注入：小（已做 vfl-run）

比之前"写完整驱动"的思路简单很多——因为渲染逻辑全在 ANGLE 里。

## 前提验证状态

- ✅ VMM 进程能加载 arm64e 库（virglrenderer/epoxy 已验证）
- ✅ ANGLE arm64e 静态库（正在修完整产物）
- ✅ guest vsock 支持
- ✅ VZ vsock API
- ✅ 脚本注入方案
- ⚠️ MoltenVK dlopen SIGBUS（Vulkan 路径待查；GL 路径不依赖它，ANGLE 有 Metal 后端）

## 渲染结果回传（关键missing环节）

guest RPC 让 host ANGLE 渲染后，画面要回传显示：

**方案 A（先做）**：host ANGLE readPixels → vsock 回传 → guest 画到 framebuffer
- 优点：guest 桌面/窗口合成正常，MC 窗口内渲染能显示
- 缺点：每帧 8MB（1080p RGBA），vsock 带宽可能不够
- 优化：降分辨率（640x480 = 1.2MB/帧）、脏矩形、共享内存

**方案 B（后续）**：host 直接 Metal 显示（绕过 guest framebuffer）
- 无回传开销，但和 VZ 2D 桌面冲突

**最小 POC 流程**：
1. guest glClearColor/glClear/glViewport → RPC → host ANGLE 执行
2. guest glSwapBuffers → RPC VFL_OP_READ_PIXELS → host readPixels → 回传
3. guest 把回传像素画到自己的 framebuffer（用 X11/XShmPutImage 或直接 write /dev/fb0）

注意：guest 的 libGL override 拦截 glSwapBuffers 时，系统 libGL 已经把（软件渲染的）画面画到窗口了。
我们要用回传的 Metal 渲染结果**覆盖**它——需要 guest 侧拿到窗口的 X11 drawable 或 framebuffer fd。
这是 guest 侧最麻烦的部分。
