# GPU 加速：Vulkan ICD 转发设计（guest → vsock → host ANGLE/MoltenVK → Metal）

> 状态：**设计 + 代码骨架**，未修改任何现有文件，未碰设备、未跑 CI。
> 适用范围：VZ Linux guest（x86_64 / aarch64 均可）上的任意 Vulkan 应用；host 为 iPadOS VMM 进程（arm64e）。
> 目标：与 GL 转发一样，做到「通用 100%」，但按 **P0 最小集 → P1 常用集 → P2 完整集** 分层落地。

---

## 1. 现状与已知事实（来自仓库）

| 事实 | 证据 |
|---|---|
| guest 启动器已预留 Vulkan 注入 | `guest/vfl/bin/vfl-run`：`--vulkan` 分支设置 `VK_ICD_FILENAMES="$VFL_ROOT/share/vulkan/icd.d/vfl_icd.json..."`，且把 VFL ICD 放在列表最前 |
| ICD manifest 已存在 | `guest/vfl/share/vulkan/icd.d/vfl_icd.json`：`library_path=/opt/vfl/lib/libvulkan_vfl.so`，`api_version=1.3.0`。**但 `libvulkan_vfl.so` 尚未实现** |
| RPC 协议已预留 VK 段 | `guest/vfl/rpc/vfl_rpc_protocol.h`：`VFL_OP_VK_BASE=0x2000`；帧为 `[magic,seq,opcode,payload_len]` / `[magic,seq,opcode,status,result_len]`，小端 |
| host 传输链路已打通 | `src/VFLRenderServer.c`（unix socket）← `VFLServerConnection.m`（vsock bridge）← guest `vfl_rpc_client.c`；GL 全链路已实测（`docs/GPU-加速-转发方案-简化版.md`） |
| host ANGLE 已提供 Metal 后端 | `src/VFLANGLEBackend.c`：`dlopen libGLESv2.dylib` → `EGL_*` → Metal；`glClearColor/glClear/readPixels` 实测红色像素正确 |
| host Vulkan 能力已具备 | 用户确认：`libGLESv2.dylib` 内含 MoltenVK-backed Vulkan 后端（`ANGLE_ENABLE_VULKAN=1`、`VK_USE_PLATFORM_METAL_EXT`）。`src/VFLGPUPOC.m` 记录了 MoltenVK `vkCreateInstance` 在 iOS 上需要 surface 扩展，否则 `-9 VK_ERROR_INCOMPATIBLE_DRIVER` |
| 历史坑 | 早期 MoltenVK dylib 在 VMM 进程 dlopen 可 SIGBUS（`docs/GPU-加速-方案2-实现计划.md`）；现在 ANGLE 自包含 dylib 方案已解决同类状态分裂问题，Vulkan host 后端必须复用同一经验：**单一 dylib 内保存所有 Vulkan/ANGLE 状态** |

结论：**不需要改 vfl-run、不需要改协议头、不需要改现有 host 文件**。新增一个 ICD 动态库、一组新 opcode、一个 host Vulkan 后端分发器即可。

---

## 2. Vulkan ICD 加载机制（研究结论）

### 2.1 loader 如何找到我们

```
app 调 vkCreateInstance()
  → libvulkan.so.1 (Khronos loader)
      → 读 VK_ICD_FILENAMES（冒号分隔；优先于 /usr/share/vulkan/icd.d/*.json）
      → 解析 vfl_icd.json
      → dlopen("/opt/vfl/lib/libvulkan_vfl.so")
      → dlsym("vk_icdGetInstanceProcAddr")            [必须]
      → 可选 dlsym("vk_icdNegotiateLoaderICDInterfaceVersion")
      → 可选 dlsym("vk_icdGetPhysicalDeviceProcAddr")
      → ICD 返回各 vkXXX 函数指针，loader 建分发表
```

`vfl-run --vulkan` 已经把 VFL manifest 放在 `VK_ICD_FILENAMES` 最前，因此**无需 LD_PRELOAD**；这是比 GL 更干净的接口。

### 2.2 manifest 现状与建议（仅文档建议，不改文件）

当前 `guest/vfl/share/vulkan/icd.d/vfl_icd.json`：

```json
{
  "file_format_version": "1.0.0",
  "ICD": {
    "library_path": "/opt/vfl/lib/libvulkan_vfl.so",
    "api_version": "1.3.0"
  }
}
```

- `library_path` 为绝对路径，正确；若是相对路径则相对 manifest 所在目录。
- 使用标准 ICD 入口名，所以**不需要** `ICD.functions` 映射表。
- `api_version=1.3.0` 会让 loader 认为 ICD 支持较高接口版本；我们的 ICD 应实现 `vk_icdNegotiateLoaderICDInterfaceVersion`，在 P0 阶段**协商回较低接口版本**（只做 core 1.0 查询与对象创建），避免被迫实现 `vk_icdGetPhysicalDeviceProcAddr` 等扩展分发。若后续某 loader 严格拒绝降级，再考虑在打包脚本里生成 `api_version=1.0.0` 的 manifest（本任务不修改现有 JSON）。

### 2.3 ICD 必须实现的入口（loader 契约）

| 入口 | 谁调用 | 要求 |
|---|---|---|
| `vk_icdGetInstanceProcAddr(VkInstance, const char*)` | loader，**必须导出** | `instance=NULL` 时返回 global 函数（`vkCreateInstance`、`vkEnumerateInstanceExtensionProperties`、`vkGetInstanceProcAddr`…）；非 NULL 时返回 instance 级函数；未知名字返回 `NULL` |
| `vkGetInstanceProcAddr(VkInstance, const char*)` | loader/app | 返回本 ICD 的 instance 级与 global 函数；**不能回调 loader** 自己，否则递归 |
| `vkGetDeviceProcAddr(VkDevice, const char*)` | loader | 返回 device 级函数和所有 `vkCmd*`；loader 用它填满 device/command-buffer 分发表 |
| `vkCreateInstance` | loader | 过滤扩展/层：只接受白名单，否则 `VK_ERROR_EXTENSION_NOT_PRESENT` |
| `vkEnumerateInstanceExtensionProperties` / `vkEnumerateInstanceLayerProperties` | loader/app | P0 至少返回 `VK_KHR_surface` 可选；不返回 WSI 平台扩展可大幅简化 |
| `vk_icdNegotiateLoaderICDInterfaceVersion` | loader，可选 | 协商接口版本；P0 返回降级版本 |
| `vk_icdGetPhysicalDeviceProcAddr` | loader，可选 | P1 物理设备扩展才需要；P0 不导出即可 |

### 2.4 dispatchable handle 的包裹语义（非常重要）

Vulkan loader 会**包裹** dispatchable handle：`VkInstance`、`VkPhysicalDevice`、`VkDevice`、`VkQueue`、`VkCommandBuffer`。loader 把手里的分发表指针放在 handle 槽位，把 ICD 返回的真实值藏在后面；app 传来时再解包。因此：

- 我们的 ICD 可以返回**任意 64 位整数 ID**（不是指针），loader 不会解引用它。
- ICD 内部所有函数都必须用**自己解包后的 ID**查表，绝不能把 loader 传来的 handle 原样发给 host（在多层 loader/layer 场景下两者可能不同——当前无 layer 时相同，但不能依赖）。
- 非 dispatchable handle（`VkImage`、`VkBuffer`、`VkDeviceMemory`、`VkFence`、`VkPipeline`…）本来就是 uint64_t，同样用 ID。

---

## 3. 总体架构

```
guest 应用
  │ vkCreateInstance / vkCmdXXX / vkQueueSubmit ...
  ▼
libvulkan.so.1 (系统 loader, 未改)
  │ 通过 vk_icdGetInstanceProcAddr 拿到我们的函数
  ▼
libvulkan_vfl.so  [新增 ICD]
  ├─ 分发表：global / instance / device 三张
  ├─ 参数深拷贝 → 紧凑 wire payload（长度前缀 + blob 表）
  ├─ handle ID 映射（类型 tag + 序号 + refcount）
  └─ vfl_vk_rpc_client（vsock，线程安全 seq）
  │ VFL_OP_VK_BASE + opcode
  ▼
AF_VSOCK guest→host:2 cid
  │
  ▼
App VFLServerConnection（现有 bridge，未改）
  │ unix socket render.sock（现有，未改）
  ▼
VMM hook: VFLRenderServer（现有框架，需后续接一行 switch）
  │ opcode >= 0x2000 → VFLVulkanCall()
  ▼
VFLVulkanBackend  [新增 host 骨架]
  ├─ dlopen MoltenVK / ANGLE Vulkan loader（dlsym，无链接期依赖）
  ├─ host handle 表：guest ID → host Vk* 对象
  └─ 真正 vkCreate*/vkCmd*/vkQueueSubmit → Metal
  │
  └─ vkQueuePresent / VFL_VK_READ_PIXELS → RGBA blob → guest 贴回窗口
```

**与 GL 路径共用**：vsock 通道、App bridge、unix socket、帧头、RPC client 的 `connect_once()` 思路。差异只在 opcode 段和参数编码。

---

## 4. 关键难点与对策

### 4.1 函数数量 500+：代码生成 + 三级分发

- Vulkan core + 常用扩展约 500–600 个 entry point（来源：Khronos `vk.xml`），远多于 GL 的 666 个但**结构更规整**。
- 对策（与 `tools/gengl/gen_gl_stubs.py` 同思路）：
  1. 新增 `tools/genvk/gen_vk_stubs.py`（骨架已建），从 `vk.xml` 读 `<command>` 生成 `vk_opcodes.h` 和 `vk_stubs.c`；
  2. 生成三张分发表 `g_globalDispatch[]`、`g_instanceDispatch[]`、`g_deviceDispatch[]`，数组下标就是 opcode；
  3. 每个 stub 只做「按描述符打包 → RPC → 解包返回值」，不含业务逻辑；
  4. P0 阶段**手写** ~30 个函数，P2 再换生成物，接口不变。
- 不支持的函数：从 `vkGet*ProcAddr` 返回 `NULL`；对 core 函数额外提供返回 `VK_ERROR_FEATURE_NOT_PRESENT` 的占位 stub，避免 app 空指针调用（layer 探测时尤其常见）。

### 4.2 结构体指针深拷贝：元数据驱动的两遍序列化

问题：`VkInstanceCreateInfo.pApplicationInfo`、`ppEnabledExtensionNames`、`pNext` 链、数组指针、输出指针（如 `vkEnumeratePhysicalDevices` 的 `pPhysicalDeviceCount`）都指向 guest 内存，host 无法直接解引用。

对策（新增 `vk_wire.h` 定义 wire 格式）：

1. **两遍法**：`vfl_vk_wire_size()` 先算总长，`vfl_vk_wire_write()` 再填；单帧上限 8 KB，超限自动切 blob。
2. **描述符表**（P2 由 `vk.xml` 的 `len`/`lenmember` 属性生成）：

   ```c
   typedef struct {
       uint16_t sType;          /* 0 = 顶层结构体 */
       uint8_t  member_count;
       VFLVkMember members[16]; /* offset, kind, elem_size, len_source */
   } VFLVkStructDesc;
   /* kind: SCALAR | HANDLE | STRING | ARRAY | STRUCT_PTR | PNEXT | BLOB */
   ```

3. **pNext 链**：按 `sType` 递归序列化；未知 `sType` 记录日志并跳过，不猜测布局。
4. **字符串**：长度前缀 + 字节，不含 NUL。
5. **数组**：长度来自 descriptor 指定的另一个参数（如 `queueCreateInfoCount`）或结构体成员。
6. **输出参数**：`vkEnumerate*` 走「先查 count、再取定长数组」两步；结果用固定 stride 打包返回，guest 侧按 app 提供的容量截断并写回。
7. **host 侧重建**：收到 payload 后按同一描述符把指针补到一块 arena 上，再调用真实 Vulkan 函数；这样 host 侧代码像普通 Vulkan 程序一样写。

### 4.3 入口与动态查询：三张分发表，禁止反向递归

- `vk_icdGetInstanceProcAddr` 是 loader 唯一硬性入口；它本身**不转发 RPC**，只在本地查表返回函数指针。
- 注意两个"同名不同层"的函数：
  - ICD 导出的 `vkGetInstanceProcAddr` 必须返回**本 ICD 的**函数，不能调用 loader 的 `vkGetInstanceProcAddr`；
  - loader 的 `vkGetDeviceProcAddr` 会向 ICD 查询 device 级函数，所以我们的 `vkGetDeviceProcAddr` 必须覆盖所有 `vkCmd*`。
- app 可能先 `vkGetInstanceProcAddr(instance, "vkCreateDevice")` 再调用，所以 global/instance/device 三张表要有一致的命名查找。
- layer（validation）会额外查询 `vkGetPhysicalDeviceProcAddr` 等；P0 通过 `vfl-run` 不设 `VK_INSTANCE_LAYERS`，并在文档里注明「validation layer 属 P1/P2」。

### 4.4 对象生命周期跨 RPC：类型化 ID + refcount + 双向表

- guest 侧 ID 编码：`(tag << 48) | serial`，tag 区分 `Instance / PhysDev / Device / Queue / CmdBuf / Image / Buffer / Memory / RenderPass / Pipeline / Fence / Semaphore / ...`。高 16 位用 `0x5646`（"VF"）前缀便于日志识别。
- guest 表项：`{ id, type, parent_id, refcount, host_valid }`；host 表项镜像 `{ id, type, host_handle, parent_id }`。
- 规则：
  - `vkCreate*` 分配 ID → RPC 带 ID 让 host 建对象；返回失败则回收 ID；
  - `vkDestroy*/vkFree*` 先发 RPC 让 host 销毁，再删本地表项；删除父对象时级联删除子对象；
  - `vkGetDeviceQueue` 返回的 queue ID 必须稳定（loader 会包裹它）；
  - `vkAllocateCommandBuffers` 批量返回 ID 数组；命令录制在 guest 侧缓存，`vkEndCommandBuffer` 时一次性打包提交（见 §5.1）；
  - 多线程 app：ID 表用 `pthread_mutex` 保护，RPC seq 用 `__atomic_add_fetch`；当前 `vfl_rpc_client.c` 的静态 `g_seq` 不是线程安全的，所以新增 `vfl_vk_rpc_client.c` 而不改它。

---

## 5. 分层方案

### 5.1 P0：最小集（能初始化 + 清屏）

目标：`vulkaninfo` 能列出一个虚拟 GPU；一个 headless triangle/clear 示例能跑通 `vkCreateInstance → vkEnumeratePhysicalDevices → vkCreateDevice → 录命令 → vkQueueSubmit → 像素回传`。

关键取舍：**不实现 WSI/swapchain**。清屏目标是 host 侧创建的 offscreen `VkImage`，通过新增 `VFL_VK_READ_PIXELS` opcode 把 RGBA 回传；app 若要显示，可复用 GL 路径的贴回机制。

| 层 | 函数 |
|---|---|
| ICD 入口（本地） | `vk_icdGetInstanceProcAddr`, `vk_icdNegotiateLoaderICDInterfaceVersion`, `vkGetInstanceProcAddr`, `vkGetDeviceProcAddr` |
| Global | `vkCreateInstance`, `vkDestroyInstance`, `vkEnumerateInstanceExtensionProperties`, `vkEnumerateInstanceLayerProperties` |
| Instance | `vkEnumeratePhysicalDevices`, `vkGetPhysicalDeviceProperties`, `vkGetPhysicalDeviceQueueFamilyProperties`, `vkGetPhysicalDeviceMemoryProperties`, `vkGetPhysicalDeviceFeatures`, `vkEnumerateDeviceExtensionProperties`, `vkCreateDevice`, `vkDestroyDevice` |
| Device/Queue | `vkGetDeviceQueue`, `vkDeviceWaitIdle`, `vkQueueWaitIdle`, `vkCreateFence`, `vkWaitForFences`, `vkResetFences`, `vkDestroyFence` |
| 资源 | `vkCreateImage`, `vkDestroyImage`, `vkGetImageMemoryRequirements`, `vkAllocateMemory`, `vkBindImageMemory`, `vkFreeMemory`, `vkCreateCommandPool`, `vkDestroyCommandPool`, `vkAllocateCommandBuffers`, `vkFreeCommandBuffers` |
| 命令（批处理） | `vkBeginCommandBuffer`, `vkEndCommandBuffer`, `vkCmdPipelineBarrier`, `vkCmdClearColorImage`, `vkQueueSubmit` |
| 自定义 | `VFL_VK_READ_PIXELS`（image ID + rect → RGBA blob） |

**批处理是关键**：guest 不逐条 `vkCmd*` 发 RPC，而是把命令录制为紧凑流存在 `VkCommandBuffer` ID 的本地 buffer；`vkEndCommandBuffer` 一次性发 `VFL_VK_END_COMMAND_BUFFER` + blob。这样清屏只有 ~10 次 RPC，而不是上百次。骨架中已留 `VFL_VK_CMD_RECORD`/`VFL_VK_END_COMMAND_BUFFER` opcode。

### 5.2 P1：常用集（triangle / 现代引擎子集）

在 P0 上增加：

- 缓冲与内存：`vkCreateBuffer`, `vkGetBufferMemoryRequirements`, `vkBindBufferMemory`, `vkMapMemory`/`vkUnmapMemory`（guest staging + `VFL_VK_MEMORY_WRITE` 惰性上传）, `vkFlushMappedMemoryRanges`, `vkInvalidateMappedMemoryRanges`。
- 图形管线：`vkCreateShaderModule`（SPIR-V blob 直接透传，host MoltenVK 转 Metal）, `vkCreateDescriptorSetLayout`, `vkCreatePipelineLayout`, `vkCreateGraphicsPipelines`, `vkCreateRenderPass`, `vkCreateFramebuffer`, `vkCreateImageView`, `vkCreateSampler`, `vkCreateDescriptorPool`, `vkAllocateDescriptorSets`, `vkUpdateDescriptorSets`。
- 绘制：`vkCmdBeginRenderPass`, `vkCmdEndRenderPass`, `vkCmdBindPipeline`, `vkCmdSetViewport`, `vkCmdSetScissor`, `vkCmdBindVertexBuffers`, `vkCmdBindIndexBuffer`, `vkCmdBindDescriptorSets`, `vkCmdDraw`, `vkCmdDrawIndexed`, `vkCmdCopyBuffer`, `vkCmdCopyBufferToImage`, `vkCmdCopyImageToBuffer`, `vkCmdBlitImage`。
- 同步：`vkCreateSemaphore`, `vkCreateEvent`, `vkSetEvent`, `vkResetEvent`, `vkWaitForFences` 增强。
- 虚拟 WSI（可选但重要）：对外声明 `VK_KHR_surface` + `VK_KHR_swapchain`，把 app 的 surface 创建调用转为本地 ID；`vkCreateSwapchainKHR` 创建 N 张 host offscreen image，`vkAcquireNextImageKHR`/`vkQueuePresentKHR` 走 `VFL_VK_READ_PIXELS` 贴回 guest 窗口。host 侧仍需启用 `VK_MVK_ios_surface`/`VK_EXT_metal_surface` 才能让 MoltenVK 建实例（见 `src/VFLGPUPOC.m`），但**不暴露给 guest**。
- Vulkaninfo 完整查询：`vkGetPhysicalDeviceFormatProperties`, `vkGetPhysicalDeviceImageFormatProperties`, `vkGetPhysicalDeviceSurface*`（若声明 WSI）。

### 5.3 P2：完整集（通用 100%）

- 用 `vk.xml` 生成**全部 core + 所有 host 支持的扩展**：函数 stub、opcode、结构体描述符、pNext 描述符、分发表。
- 完整 layer 支持（validation / tracking）、`vk_icdGetPhysicalDeviceProcAddr`、接口版本 6。
- 多 instance / 多 device / 多 queue 并发；异步与并行队列提交。
- 传输升级：持久连接（替代一请求一连接）、批量帧、大 blob 分块、host 侧零拷贝 arena，必要时共享内存。
- 性能：命令录制全本地化，只在 submit 时一次 RPC；缓存物理设备属性/格式属性等只读查询。
- 错误处理：完整 `VkResult` 映射；host 崩溃时 guest 收到确定错误而非挂死。

---

## 6. RPC 扩展设计（新文件，不改现有协议头）

### 6.1 opcode 分配

`guest/vfl/rpc/vk_opcodes.h`（新）：所有 opcode = `VFL_OP_VK_BASE + n`，分段：

| 范围 | 用途 |
|---|---|
| `0x0000–0x00FF` | 生命周期/查询/资源创建销毁（P0） |
| `0x0100–0x01FF` | 命令录制与提交（P0/P1） |
| `0x0200–0x02FF` | 内存/Blob 上传下载（P1） |
| `0x0300–0x03FF` | WSI/swapchain（P1） |
| `0x0400–0xFFFF` | 由生成器从 `vk.xml` 顺序分配（P2） |

### 6.2 payload 格式

现有 16 字节帧头不变。payload 内部统一以 8 字节元信息开头：

```c
typedef struct {
    uint32_t magic;      /* 'VFLK' */
    uint16_t version;    /* 1 */
    uint16_t flags;      /* bit0: 有 blob; bit1: 需要大 result */
    uint32_t blob_count; /* 后续 blob 表项数 */
} VFLVkWireMeta;
```

随后是「按描述符打包的标量/句柄/字符串/数组」和 `[blob_id, offset, len]` 表。大对象（SPIR-V、顶点数据、readback 像素）走 blob 表：`VFL_VK_BLOB_BEGIN` + 若干 `VFL_VK_BLOB_CHUNK` + 正式调用引用 `blob_id`；host 用带 TTL 的 blob 表暂存（key 为 `seq+blob_id`）。

### 6.3 返回值

`VFLRpcResponseHeader.status`：0 成功，负数为 `VkResult` 的负值映射（例如 `VK_ERROR_OUT_OF_HOST_MEMORY=-1` → status=-1；自定义 `-100` 表示「该 opcode 未实现」）。`result` 区放：句柄 ID 数组、`VkPhysicalDeviceProperties` 紧凑结构、像素 blob、枚举数组等。

---

## 7. 新增代码骨架清单

| 文件 | 作用 |
|---|---|
| `guest/vfl/rpc/vk_opcodes.h` | VK opcode、wire 常量、限制值 |
| `guest/vfl/rpc/vk_wire.h` | wire 元信息、blob、紧凑结构、描述符定义（P2 描述符由生成器填） |
| `guest/vfl/rpc/vk_handle_map.h` / `.c` | 类型化 ID 分配、查找、refcount、级联销毁 |
| `guest/vfl/rpc/vfl_vk_rpc_client.h` / `.c` | 线程安全 seq、vsock 调用、blob 分块收发 |
| `guest/vfl/rpc/libvulkan_vfl.c` | ICD 入口与 P0 stub（分发表 + RPC） |
| `host/src/VFLVulkanBackend.h` / `.c` | host Vulkan 加载/dispatch/handle 镜像骨架 |
| `tools/genvk/gen_vk_stubs.py` | 从 `vk.xml` 生成 opcode/stub/描述符的脚本骨架 |

**集成点（后续任务，本次不做）**：`src/VFLRenderServer.c` 的 `handle_request()` 里加 `case VFL_OP_VK_BASE ... : resp.status = VFLVulkanCall(...)`；`Makefile`/打包脚本增加 `libvulkan_vfl.so` 与 host Vulkan 后端源文件。

---

## 8. 验证路径（本次不执行）

1. guest 编译 ICD（在 guest 内，`gcc -shared -fPIC -O2 -o /opt/vfl/lib/libvulkan_vfl.so libvulkan_vfl.c ... -ldl -lpthread`）。
2. `vfl-run --vulkan vulkaninfo`：应列出一个名为 `VFL Virtual GPU` 的设备、1 个 graphics queue。
3. headless clear 示例：`vkCmdClearColorImage` → `VFL_VK_READ_PIXELS` 返回纯色像素（与 GL 路径红色像素验证同构）。
4. 再加入 triangle（P1）：SPIR-V 透传 → MoltenVK 转 Metal → 回读校验。
5. 回归 GL 路径，确认新增 VK opcode 不影响现有 `handle_request()`。

---

## 9. 风险与未决问题

| 风险 | 对策 / 状态 |
|---|---|
| MoltenVK 曾在 VMM 进程 SIGBUS | 复用 ANGLE 自包含 dylib 经验：单一 dylib 保存 loader/device 状态；host 后端 `dlopen` 顺序可回退到 ANGLE 内置 Vulkan loader；P0 清屏也可先走 ANGLE GLES/Metal（由 host 决定） |
| `api_version=1.3.0` 触发高接口版本要求 | 实现 `vk_icdNegotiateLoaderICDInterfaceVersion` 降级；必要时打包时另生成 1.0 manifest（本次不改现有 JSON） |
| guest loader 与 ICD 的函数指针递归 | 三张本地分发表，ICD 内部绝不调用 loader 的 `vkGet*ProcAddr` |
| WSI 复杂度高 | P0/P1 初期不声明 WSI；P1 用虚拟 swapchain + 回读贴回；P2 再完整支持 |
| 大 payload / 多线程 | blob 分块 + 原子 seq + 分段锁；P0 命令批处理避免高频 RPC |
| 生成器的 ABI 正确性 | 从 `vk.xml` 生成而非手抄；生成物在 guest 本地编译，使用 guest 的 Vulkan 头保证布局一致 |

---

### 附：与 GL 方案的对照

| 维度 | GL | Vulkan |
|---|---|---|
| 注入 | `LD_PRELOAD libGL_vfl.so` | `VK_ICD_FILENAMES` → ICD JSON（更标准） |
| 入口 | 直接覆盖 `glXXX` 符号 | loader 通过 `vk_icdGetInstanceProcAddr` 动态取函数 |
| 对象 | 全局 context，handle 少 | 大量 handle，需类型化 ID 映射 |
| 参数 | 多为标量 + 少量指针 | 大量结构体指针 + pNext 链 + 数组 |
| 宿主 | ANGLE GLES→Metal | ANGLE/MoltenVK Vulkan→Metal（同进程） |
| 通用化 | `gl.xml` 生成 666 stub | `vk.xml` 生成 ~500 stub + 描述符 |
