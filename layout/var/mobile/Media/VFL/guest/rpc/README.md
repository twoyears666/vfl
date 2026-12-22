# guest 侧 GPU 转发组件

## 文件

- `vfl_rpc_protocol.h` — RPC 协议定义（guest ↔ host）
- `vfl_rpc_client.c` — vsock RPC client
- `libGL_vfl.c` — libGL.so.1 override（拦截 GL 函数转发）
- `../bin/vfl-run` — 启动器（LD_PRELOAD / VK_ICD_FILENAMES 注入）

## 编译（在 guest 内）

```sh
gcc -shared -fPIC -O2 -o /opt/vfl/lib/libGL_vfl.so \
    libGL_vfl.c -ldl
```

## 使用

```sh
vfl-run glxgears
vfl-run minecraft-launcher
```

## 状态

最小 POC：只实现 glClearColor / glClear / glViewport 的转发。
需要扩展到 MC 用的完整 GL 3.2 函数集（约 50-80 个）。
