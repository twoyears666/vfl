# guest GL ABI 转发层（通用 100%）

## 生成

```sh
python3 tools/gengl/gen_gl_stubs.py /tmp/gl.xml guest/vfl/rpc/gl_stubs.c
```

gl.xml 从 Khronos OpenGL-Registry 下载。生成 666 个核心 GL 1.0-3.2 函数的转发 stub。

## 编译（guest 内）

```sh
gcc -shared -fPIC -O2 -o /opt/vfl/lib/libGL_vfl.so \
    guest/vfl/rpc/gl_stubs.c guest/vfl/rpc/vfl_rpc_client.c -ldl
```

## 通用性

- 666 个核心 GL 函数全部覆盖（Khronos 官方规范）
- 不针对任何应用（MC/glxgears/Blender 都透明）
- 所有参数机械序列化，渲染逻辑全在 host ANGLE

## 待完成

- 指针参数深拷贝（glShaderSource 的字符串、glBufferData 的数据）——
  需要 guest→host 共享内存或按 size 参数批量拷贝
- 返回值函数（glGetString/glGetIntegerv）的 host 回传
