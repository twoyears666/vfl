/* Auto-generated Vulkan host dispatch - DO NOT EDIT */
#include <unistd.h>
#include "vk_marshal.h"
#include "vulkan_core.h"
#include "vfl_rpc_protocol.h"
#include "vk_gen_opcodes.h"
#include "vk_gen_handles.h"
#include "vk_gen_codec.c"
extern void (*vfl_hook_logf)(const char *fmt, ...);

uint64_t VFLVkMirrorGet(uint64_t id);
void *VFLVkGenLookup(const char *name);
void VFLVkLogMissing(const char *name);
void VFLVkLogError(const char *name, int result);
void VFLVkPatchDrmProps(void *pNext);
void VFLVkMirrorPut(uint64_t id, uint64_t host);
void VFLVkMirrorDel(uint64_t id);
void VFLVkNoteEmulatedImportSemaphore(uint64_t hostSemaphore);
void VFLVkForgetEmulatedSemaphore(uint64_t hostSemaphore);
void VFLVkForgetDescriptorTemplate(uint64_t id);
VkDevice VFLVkHostDevice(void);
VkPhysicalDevice VFLVkHostPhysical(void);
static uint64_t VFLVkCodecHandle(uint64_t id) {
    uint64_t h = VFLVkMirrorGet(id);
    if (id && !h && vfl_hook_logf) vfl_hook_logf("[VFL VK] codec handle miss id=%llu", (unsigned long long)id);
    return h;
}

/* 反序列化 guest 传来的 pNext 链（返回堆上结构体链） */
void *VFLVkUnpackPnextFromBuf(const uint8_t *buf, uint32_t len) {
    VflVkReader r = { buf, 0, len };
    return vfl_vk_unpack_pnext(&r, NULL);
}

#include "desc_dummy.h"

static void vfl_vk_disp_vkGetPhysicalDeviceProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pProperties_present; vfl_vk_r_u32(r, &_pProperties_present);
    VkPhysicalDeviceProperties pProperties; memset(&pProperties, 0, sizeof(pProperties));
    if (_pProperties_present) vfl_vk_unpack_VkPhysicalDeviceProperties(r, &pProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkPhysicalDeviceProperties*))_fn)(physicalDevice, &pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPhysicalDeviceProperties(w, &pProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceQueueFamilyProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pQueueFamilyPropertyCount_v; vfl_vk_r_bytes(r, &_pQueueFamilyPropertyCount_v, (uint32_t)sizeof(_pQueueFamilyPropertyCount_v));
    uint32_t *pQueueFamilyPropertyCount = &_pQueueFamilyPropertyCount_v;
    uint32_t _pQueueFamilyProperties_n; vfl_vk_r_u32(r, &_pQueueFamilyProperties_n);
    if (_pQueueFamilyProperties_n > 4096) _pQueueFamilyProperties_n = 0;   /* 容量上限保护 */
    VkQueueFamilyProperties *pQueueFamilyProperties = NULL;
    if (_pQueueFamilyProperties_n) pQueueFamilyProperties = calloc(_pQueueFamilyProperties_n, sizeof(VkQueueFamilyProperties));
    if (!pQueueFamilyProperties && pQueueFamilyPropertyCount) *pQueueFamilyPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceQueueFamilyProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceQueueFamilyProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, uint32_t*, VkQueueFamilyProperties*))_fn)(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); else VFLVkLogMissing("vkGetPhysicalDeviceQueueFamilyProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pQueueFamilyPropertyCount) vfl_vk_w_bytes(w, pQueueFamilyPropertyCount, (uint32_t)sizeof(*pQueueFamilyPropertyCount));
    { uint32_t _n = (uint32_t)((*pQueueFamilyPropertyCount)); if (_n > _pQueueFamilyProperties_n) _n = _pQueueFamilyProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkQueueFamilyProperties(w, &pQueueFamilyProperties[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceMemoryProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pMemoryProperties_present; vfl_vk_r_u32(r, &_pMemoryProperties_present);
    VkPhysicalDeviceMemoryProperties pMemoryProperties; memset(&pMemoryProperties, 0, sizeof(pMemoryProperties));
    if (_pMemoryProperties_present) vfl_vk_unpack_VkPhysicalDeviceMemoryProperties(r, &pMemoryProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceMemoryProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceMemoryProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties*))_fn)(physicalDevice, &pMemoryProperties); else VFLVkLogMissing("vkGetPhysicalDeviceMemoryProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPhysicalDeviceMemoryProperties(w, &pMemoryProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceFeatures(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pFeatures_present; vfl_vk_r_u32(r, &_pFeatures_present);
    VkPhysicalDeviceFeatures pFeatures; memset(&pFeatures, 0, sizeof(pFeatures));
    if (_pFeatures_present) vfl_vk_unpack_VkPhysicalDeviceFeatures(r, &pFeatures);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceFeatures");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceFeatures: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkPhysicalDeviceFeatures*))_fn)(physicalDevice, &pFeatures); else VFLVkLogMissing("vkGetPhysicalDeviceFeatures");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPhysicalDeviceFeatures(w, &pFeatures);
}
static void vfl_vk_disp_vkGetPhysicalDeviceFormatProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    VkFormat format; vfl_vk_r_bytes(r, &format, (uint32_t)sizeof(format));
    uint32_t _pFormatProperties_present; vfl_vk_r_u32(r, &_pFormatProperties_present);
    VkFormatProperties pFormatProperties; memset(&pFormatProperties, 0, sizeof(pFormatProperties));
    if (_pFormatProperties_present) vfl_vk_unpack_VkFormatProperties(r, &pFormatProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceFormatProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceFormatProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkFormat, VkFormatProperties*))_fn)(physicalDevice, format, &pFormatProperties); else VFLVkLogMissing("vkGetPhysicalDeviceFormatProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkFormatProperties(w, &pFormatProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceImageFormatProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    VkFormat format; vfl_vk_r_bytes(r, &format, (uint32_t)sizeof(format));
    VkImageType type; vfl_vk_r_bytes(r, &type, (uint32_t)sizeof(type));
    VkImageTiling tiling; vfl_vk_r_bytes(r, &tiling, (uint32_t)sizeof(tiling));
    VkImageUsageFlags usage; vfl_vk_r_bytes(r, &usage, (uint32_t)sizeof(usage));
    VkImageCreateFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    uint32_t _pImageFormatProperties_present; vfl_vk_r_u32(r, &_pImageFormatProperties_present);
    VkImageFormatProperties pImageFormatProperties; memset(&pImageFormatProperties, 0, sizeof(pImageFormatProperties));
    if (_pImageFormatProperties_present) vfl_vk_unpack_VkImageFormatProperties(r, &pImageFormatProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceImageFormatProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceImageFormatProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, VkFormat, VkImageType, VkImageTiling, VkImageUsageFlags, VkImageCreateFlags, VkImageFormatProperties*))_fn)(physicalDevice, format, type, tiling, usage, flags, &pImageFormatProperties); else VFLVkLogMissing("vkGetPhysicalDeviceImageFormatProperties");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceImageFormatProperties", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkImageFormatProperties(w, &pImageFormatProperties);
}
static void vfl_vk_disp_vkEnumerateDeviceLayerProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkLayerProperties *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkLayerProperties));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkEnumerateDeviceLayerProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkEnumerateDeviceLayerProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkLayerProperties*))_fn)(physicalDevice, pPropertyCount, pProperties); else VFLVkLogMissing("vkEnumerateDeviceLayerProperties");
    if ((int)_ret < 0) VFLVkLogError("vkEnumerateDeviceLayerProperties", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkLayerProperties(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkFlushMappedMemoryRanges(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t memoryRangeCount; vfl_vk_r_bytes(r, &memoryRangeCount, (uint32_t)sizeof(memoryRangeCount));
    uint32_t _pMemoryRanges_n; vfl_vk_r_u32(r, &_pMemoryRanges_n);
    if (_pMemoryRanges_n > 4096) _pMemoryRanges_n = 0;   /* 容量上限保护 */
    VkMappedMemoryRange *pMemoryRanges = NULL;
    if (_pMemoryRanges_n) { pMemoryRanges = calloc(_pMemoryRanges_n, sizeof(VkMappedMemoryRange)); for (uint32_t _i = 0; _i < _pMemoryRanges_n; ++_i) vfl_vk_unpack_VkMappedMemoryRange(r, &pMemoryRanges[_i]); }
    void *_fn = VFLVkGenLookup("vkFlushMappedMemoryRanges");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkFlushMappedMemoryRanges: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkFlushMappedMemoryRanges: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkMappedMemoryRange*))_fn)(device, memoryRangeCount, pMemoryRanges); else VFLVkLogMissing("vkFlushMappedMemoryRanges");
    if ((int)_ret < 0) VFLVkLogError("vkFlushMappedMemoryRanges", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkInvalidateMappedMemoryRanges(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t memoryRangeCount; vfl_vk_r_bytes(r, &memoryRangeCount, (uint32_t)sizeof(memoryRangeCount));
    uint32_t _pMemoryRanges_n; vfl_vk_r_u32(r, &_pMemoryRanges_n);
    if (_pMemoryRanges_n > 4096) _pMemoryRanges_n = 0;   /* 容量上限保护 */
    VkMappedMemoryRange *pMemoryRanges = NULL;
    if (_pMemoryRanges_n) { pMemoryRanges = calloc(_pMemoryRanges_n, sizeof(VkMappedMemoryRange)); for (uint32_t _i = 0; _i < _pMemoryRanges_n; ++_i) vfl_vk_unpack_VkMappedMemoryRange(r, &pMemoryRanges[_i]); }
    void *_fn = VFLVkGenLookup("vkInvalidateMappedMemoryRanges");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkInvalidateMappedMemoryRanges: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkInvalidateMappedMemoryRanges: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkMappedMemoryRange*))_fn)(device, memoryRangeCount, pMemoryRanges); else VFLVkLogMissing("vkInvalidateMappedMemoryRanges");
    if ((int)_ret < 0) VFLVkLogError("vkInvalidateMappedMemoryRanges", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeviceMemoryCommitment(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _memory_id; vfl_vk_r_u64(r, &_memory_id);
    VkDeviceMemory memory = (VkDeviceMemory)VFLVkMirrorGet(_memory_id);
    VkDeviceSize _pCommittedMemoryInBytes_v; vfl_vk_r_bytes(r, &_pCommittedMemoryInBytes_v, (uint32_t)sizeof(_pCommittedMemoryInBytes_v));
    VkDeviceSize *pCommittedMemoryInBytes = &_pCommittedMemoryInBytes_v;
    void *_fn = VFLVkGenLookup("vkGetDeviceMemoryCommitment");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceMemoryCommitment: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceMemoryCommitment: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_memory_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceMemoryCommitment: null handle (memory)"); _fn = NULL; }
    if (_fn && _memory_id && !memory) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceMemoryCommitment: handle mirror miss (memory=%llu)", (unsigned long long)_memory_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDeviceMemory, VkDeviceSize*))_fn)(device, memory, pCommittedMemoryInBytes); else VFLVkLogMissing("vkGetDeviceMemoryCommitment");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pCommittedMemoryInBytes) vfl_vk_w_bytes(w, pCommittedMemoryInBytes, (uint32_t)sizeof(*pCommittedMemoryInBytes));
}
static void vfl_vk_disp_vkGetBufferMemoryRequirements(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    uint32_t _pMemoryRequirements_present; vfl_vk_r_u32(r, &_pMemoryRequirements_present);
    VkMemoryRequirements pMemoryRequirements; memset(&pMemoryRequirements, 0, sizeof(pMemoryRequirements));
    if (_pMemoryRequirements_present) vfl_vk_unpack_VkMemoryRequirements(r, &pMemoryRequirements);
    void *_fn = VFLVkGenLookup("vkGetBufferMemoryRequirements");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferMemoryRequirements: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferMemoryRequirements: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferMemoryRequirements: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferMemoryRequirements: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkBuffer, VkMemoryRequirements*))_fn)(device, buffer, &pMemoryRequirements); else VFLVkLogMissing("vkGetBufferMemoryRequirements");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkMemoryRequirements(w, &pMemoryRequirements);
}
static void vfl_vk_disp_vkBindBufferMemory(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    uint64_t _memory_id; vfl_vk_r_u64(r, &_memory_id);
    VkDeviceMemory memory = (VkDeviceMemory)VFLVkMirrorGet(_memory_id);
    VkDeviceSize memoryOffset; vfl_vk_r_bytes(r, &memoryOffset, (uint32_t)sizeof(memoryOffset));
    void *_fn = VFLVkGenLookup("vkBindBufferMemory");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    if (_fn && !_memory_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory: null handle (memory)"); _fn = NULL; }
    if (_fn && _memory_id && !memory) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory: handle mirror miss (memory=%llu)", (unsigned long long)_memory_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkBuffer, VkDeviceMemory, VkDeviceSize))_fn)(device, buffer, memory, memoryOffset); else VFLVkLogMissing("vkBindBufferMemory");
    if ((int)_ret < 0) VFLVkLogError("vkBindBufferMemory", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetImageSparseMemoryRequirements(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _image_id; vfl_vk_r_u64(r, &_image_id);
    VkImage image = (VkImage)VFLVkMirrorGet(_image_id);
    uint32_t _pSparseMemoryRequirementCount_v; vfl_vk_r_bytes(r, &_pSparseMemoryRequirementCount_v, (uint32_t)sizeof(_pSparseMemoryRequirementCount_v));
    uint32_t *pSparseMemoryRequirementCount = &_pSparseMemoryRequirementCount_v;
    uint32_t _pSparseMemoryRequirements_n; vfl_vk_r_u32(r, &_pSparseMemoryRequirements_n);
    if (_pSparseMemoryRequirements_n > 4096) _pSparseMemoryRequirements_n = 0;   /* 容量上限保护 */
    VkSparseImageMemoryRequirements *pSparseMemoryRequirements = NULL;
    if (_pSparseMemoryRequirements_n) pSparseMemoryRequirements = calloc(_pSparseMemoryRequirements_n, sizeof(VkSparseImageMemoryRequirements));
    if (!pSparseMemoryRequirements && pSparseMemoryRequirementCount) *pSparseMemoryRequirementCount = 0;
    void *_fn = VFLVkGenLookup("vkGetImageSparseMemoryRequirements");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSparseMemoryRequirements: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSparseMemoryRequirements: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_image_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSparseMemoryRequirements: null handle (image)"); _fn = NULL; }
    if (_fn && _image_id && !image) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSparseMemoryRequirements: handle mirror miss (image=%llu)", (unsigned long long)_image_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkImage, uint32_t*, VkSparseImageMemoryRequirements*))_fn)(device, image, pSparseMemoryRequirementCount, pSparseMemoryRequirements); else VFLVkLogMissing("vkGetImageSparseMemoryRequirements");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_w_bytes(w, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); if (_n > _pSparseMemoryRequirements_n) _n = _pSparseMemoryRequirements_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageMemoryRequirements(w, &pSparseMemoryRequirements[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceSparseImageFormatProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    VkFormat format; vfl_vk_r_bytes(r, &format, (uint32_t)sizeof(format));
    VkImageType type; vfl_vk_r_bytes(r, &type, (uint32_t)sizeof(type));
    VkSampleCountFlagBits samples; vfl_vk_r_bytes(r, &samples, (uint32_t)sizeof(samples));
    VkImageUsageFlags usage; vfl_vk_r_bytes(r, &usage, (uint32_t)sizeof(usage));
    VkImageTiling tiling; vfl_vk_r_bytes(r, &tiling, (uint32_t)sizeof(tiling));
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkSparseImageFormatProperties *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkSparseImageFormatProperties));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceSparseImageFormatProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceSparseImageFormatProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkFormat, VkImageType, VkSampleCountFlagBits, VkImageUsageFlags, VkImageTiling, uint32_t*, VkSparseImageFormatProperties*))_fn)(physicalDevice, format, type, samples, usage, tiling, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceSparseImageFormatProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageFormatProperties(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkQueueBindSparse(VflVkReader *r, VflVkWriter *w) {
    uint64_t _queue_id; vfl_vk_r_u64(r, &_queue_id);
    VkQueue queue = (VkQueue)VFLVkMirrorGet(_queue_id);
    uint32_t bindInfoCount; vfl_vk_r_bytes(r, &bindInfoCount, (uint32_t)sizeof(bindInfoCount));
    uint32_t _pBindInfo_n; vfl_vk_r_u32(r, &_pBindInfo_n);
    if (_pBindInfo_n > 4096) _pBindInfo_n = 0;   /* 容量上限保护 */
    VkBindSparseInfo *pBindInfo = NULL;
    if (_pBindInfo_n) { pBindInfo = calloc(_pBindInfo_n, sizeof(VkBindSparseInfo)); for (uint32_t _i = 0; _i < _pBindInfo_n; ++_i) vfl_vk_unpack_VkBindSparseInfo(r, &pBindInfo[_i]); }
    uint64_t _fence_id; vfl_vk_r_u64(r, &_fence_id);
    VkFence fence = (VkFence)VFLVkMirrorGet(_fence_id);
    void *_fn = VFLVkGenLookup("vkQueueBindSparse");
    if (_fn && pBindInfo->pWaitSemaphores) for (uint32_t _i = 0; _i < (uint32_t)(pBindInfo->waitSemaphoreCount); ++_i) if (!pBindInfo->pWaitSemaphores[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueBindSparse: null handle in VkBindSparseInfo.pWaitSemaphores[%u]", _i); _fn = NULL; break; }
    if (_fn && pBindInfo->pSignalSemaphores) for (uint32_t _i = 0; _i < (uint32_t)(pBindInfo->signalSemaphoreCount); ++_i) if (!pBindInfo->pSignalSemaphores[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueBindSparse: null handle in VkBindSparseInfo.pSignalSemaphores[%u]", _i); _fn = NULL; break; }
    if (_fn && !_queue_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueBindSparse: null handle (queue)"); _fn = NULL; }
    if (_fn && _queue_id && !queue) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueBindSparse: handle mirror miss (queue=%llu)", (unsigned long long)_queue_id); _fn = NULL; }
    if (_fn && _fence_id && !fence) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueBindSparse: handle mirror miss (fence=%llu)", (unsigned long long)_fence_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkQueue, uint32_t, const VkBindSparseInfo*, VkFence))_fn)(queue, bindInfoCount, pBindInfo, fence); else VFLVkLogMissing("vkQueueBindSparse");
    if ((int)_ret < 0) VFLVkLogError("vkQueueBindSparse", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetFenceStatus(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _fence_id; vfl_vk_r_u64(r, &_fence_id);
    VkFence fence = (VkFence)VFLVkMirrorGet(_fence_id);
    void *_fn = VFLVkGenLookup("vkGetFenceStatus");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetFenceStatus: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetFenceStatus: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _fence_id && !fence) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetFenceStatus: handle mirror miss (fence=%llu)", (unsigned long long)_fence_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkFence))_fn)(device, fence); else VFLVkLogMissing("vkGetFenceStatus");
    if ((int)_ret < 0) VFLVkLogError("vkGetFenceStatus", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateSemaphore(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkSemaphoreCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkSemaphoreCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pSemaphore_id = 0; vfl_vk_r_u64(r, &_pSemaphore_id);
    VkSemaphore pSemaphore = (VkSemaphore)0;
    void *_fn = VFLVkGenLookup("vkCreateSemaphore");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSemaphore: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSemaphore: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSemaphoreCreateInfo*, const VkAllocationCallbacks*, VkSemaphore*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pSemaphore); else VFLVkLogMissing("vkCreateSemaphore");
    if ((int)_ret < 0) VFLVkLogError("vkCreateSemaphore", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pSemaphore_id, (uint64_t)pSemaphore);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroySemaphore(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _semaphore_id; vfl_vk_r_u64(r, &_semaphore_id);
    VkSemaphore semaphore = (VkSemaphore)VFLVkMirrorGet(_semaphore_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroySemaphore");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroySemaphore: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _semaphore_id && !semaphore) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroySemaphore: handle mirror miss (semaphore=%llu)", (unsigned long long)_semaphore_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkSemaphore, const VkAllocationCallbacks*))_fn)(device, semaphore, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroySemaphore");
    if ((int)_ret >= 0) VFLVkMirrorDel(_semaphore_id);
    VFLVkForgetEmulatedSemaphore((uint64_t)semaphore);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateEvent(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkEventCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkEventCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pEvent_id = 0; vfl_vk_r_u64(r, &_pEvent_id);
    VkEvent pEvent = (VkEvent)0;
    void *_fn = VFLVkGenLookup("vkCreateEvent");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateEvent: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateEvent: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkEventCreateInfo*, const VkAllocationCallbacks*, VkEvent*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pEvent); else VFLVkLogMissing("vkCreateEvent");
    if ((int)_ret < 0) VFLVkLogError("vkCreateEvent", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pEvent_id, (uint64_t)pEvent);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyEvent(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyEvent");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyEvent: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyEvent: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkEvent, const VkAllocationCallbacks*))_fn)(device, event, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyEvent");
    if ((int)_ret >= 0) VFLVkMirrorDel(_event_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetEventStatus(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    void *_fn = VFLVkGenLookup("vkGetEventStatus");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetEventStatus: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetEventStatus: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetEventStatus: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkEvent))_fn)(device, event); else VFLVkLogMissing("vkGetEventStatus");
    if ((int)_ret < 0) VFLVkLogError("vkGetEventStatus", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkSetEvent(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    void *_fn = VFLVkGenLookup("vkSetEvent");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetEvent: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetEvent: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetEvent: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkEvent))_fn)(device, event); else VFLVkLogMissing("vkSetEvent");
    if ((int)_ret < 0) VFLVkLogError("vkSetEvent", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkResetEvent(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    void *_fn = VFLVkGenLookup("vkResetEvent");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetEvent: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetEvent: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetEvent: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkEvent))_fn)(device, event); else VFLVkLogMissing("vkResetEvent");
    if ((int)_ret < 0) VFLVkLogError("vkResetEvent", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateQueryPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkQueryPoolCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkQueryPoolCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pQueryPool_id = 0; vfl_vk_r_u64(r, &_pQueryPool_id);
    VkQueryPool pQueryPool = (VkQueryPool)0;
    void *_fn = VFLVkGenLookup("vkCreateQueryPool");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateQueryPool: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateQueryPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkQueryPoolCreateInfo*, const VkAllocationCallbacks*, VkQueryPool*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pQueryPool); else VFLVkLogMissing("vkCreateQueryPool");
    if ((int)_ret < 0) VFLVkLogError("vkCreateQueryPool", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pQueryPool_id, (uint64_t)pQueryPool);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyQueryPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyQueryPool");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyQueryPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyQueryPool: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkQueryPool, const VkAllocationCallbacks*))_fn)(device, queryPool, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyQueryPool");
    if ((int)_ret >= 0) VFLVkMirrorDel(_queryPool_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetQueryPoolResults(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t firstQuery; vfl_vk_r_bytes(r, &firstQuery, (uint32_t)sizeof(firstQuery));
    uint32_t queryCount; vfl_vk_r_bytes(r, &queryCount, (uint32_t)sizeof(queryCount));
    size_t dataSize; vfl_vk_r_bytes(r, &dataSize, (uint32_t)sizeof(dataSize));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    VkDeviceSize stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    VkQueryResultFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkGetQueryPoolResults");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetQueryPoolResults: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetQueryPoolResults: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetQueryPoolResults: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkQueryPool, uint32_t, uint32_t, size_t, void*, VkDeviceSize, VkQueryResultFlags))_fn)(device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags); else VFLVkLogMissing("vkGetQueryPoolResults");
    if ((int)_ret < 0) VFLVkLogError("vkGetQueryPoolResults", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkResetQueryPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t firstQuery; vfl_vk_r_bytes(r, &firstQuery, (uint32_t)sizeof(firstQuery));
    uint32_t queryCount; vfl_vk_r_bytes(r, &queryCount, (uint32_t)sizeof(queryCount));
    void *_fn = VFLVkGenLookup("vkResetQueryPool");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetQueryPool: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetQueryPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetQueryPool: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkQueryPool, uint32_t, uint32_t))_fn)(device, queryPool, firstQuery, queryCount); else VFLVkLogMissing("vkResetQueryPool");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkBufferCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkBufferCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pBuffer_id = 0; vfl_vk_r_u64(r, &_pBuffer_id);
    VkBuffer pBuffer = (VkBuffer)0;
    void *_fn = VFLVkGenLookup("vkCreateBuffer");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateBuffer: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateBuffer: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkBufferCreateInfo*, const VkAllocationCallbacks*, VkBuffer*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pBuffer); else VFLVkLogMissing("vkCreateBuffer");
    if ((int)_ret < 0) VFLVkLogError("vkCreateBuffer", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pBuffer_id, (uint64_t)pBuffer);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyBuffer");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyBuffer: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyBuffer: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkBuffer, const VkAllocationCallbacks*))_fn)(device, buffer, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyBuffer");
    if ((int)_ret >= 0) VFLVkMirrorDel(_buffer_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateBufferView(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkBufferViewCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkBufferViewCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pView_id = 0; vfl_vk_r_u64(r, &_pView_id);
    VkBufferView pView = (VkBufferView)0;
    void *_fn = VFLVkGenLookup("vkCreateBufferView");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateBufferView: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateBufferView: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkBufferViewCreateInfo*, const VkAllocationCallbacks*, VkBufferView*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pView); else VFLVkLogMissing("vkCreateBufferView");
    if ((int)_ret < 0) VFLVkLogError("vkCreateBufferView", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pView_id, (uint64_t)pView);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyBufferView(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _bufferView_id; vfl_vk_r_u64(r, &_bufferView_id);
    VkBufferView bufferView = (VkBufferView)VFLVkMirrorGet(_bufferView_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyBufferView");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyBufferView: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _bufferView_id && !bufferView) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyBufferView: handle mirror miss (bufferView=%llu)", (unsigned long long)_bufferView_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkBufferView, const VkAllocationCallbacks*))_fn)(device, bufferView, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyBufferView");
    if ((int)_ret >= 0) VFLVkMirrorDel(_bufferView_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetImageSubresourceLayout(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _image_id; vfl_vk_r_u64(r, &_image_id);
    VkImage image = (VkImage)VFLVkMirrorGet(_image_id);
    uint32_t _pSubresource_present; vfl_vk_r_u32(r, &_pSubresource_present);
    VkImageSubresource pSubresource; memset(&pSubresource, 0, sizeof(pSubresource));
    if (_pSubresource_present) vfl_vk_unpack_VkImageSubresource(r, &pSubresource);
    uint32_t _pLayout_present; vfl_vk_r_u32(r, &_pLayout_present);
    VkSubresourceLayout pLayout; memset(&pLayout, 0, sizeof(pLayout));
    if (_pLayout_present) vfl_vk_unpack_VkSubresourceLayout(r, &pLayout);
    void *_fn = VFLVkGenLookup("vkGetImageSubresourceLayout");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_image_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout: null handle (image)"); _fn = NULL; }
    if (_fn && _image_id && !image) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout: handle mirror miss (image=%llu)", (unsigned long long)_image_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkImage, const VkImageSubresource*, VkSubresourceLayout*))_fn)(device, image, &pSubresource, &pLayout); else VFLVkLogMissing("vkGetImageSubresourceLayout");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkSubresourceLayout(w, &pLayout);
}
static void vfl_vk_disp_vkCreateImageView(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkImageViewCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkImageViewCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pView_id = 0; vfl_vk_r_u64(r, &_pView_id);
    VkImageView pView = (VkImageView)0;
    void *_fn = VFLVkGenLookup("vkCreateImageView");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateImageView: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateImageView: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkImageViewCreateInfo*, const VkAllocationCallbacks*, VkImageView*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pView); else VFLVkLogMissing("vkCreateImageView");
    if ((int)_ret < 0) VFLVkLogError("vkCreateImageView", (int)_ret);
    if ((int)_ret >= 0) VFLVkNoteImageView(_pView_id, (uint64_t)pCreateInfo.image);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pView_id, (uint64_t)pView);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyImageView(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _imageView_id; vfl_vk_r_u64(r, &_imageView_id);
    VkImageView imageView = (VkImageView)VFLVkMirrorGet(_imageView_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyImageView");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyImageView: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _imageView_id && !imageView) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyImageView: handle mirror miss (imageView=%llu)", (unsigned long long)_imageView_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkImageView, const VkAllocationCallbacks*))_fn)(device, imageView, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyImageView");
    if ((int)_ret >= 0) VFLVkMirrorDel(_imageView_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateShaderModule(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkShaderModuleCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkShaderModuleCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pShaderModule_id = 0; vfl_vk_r_u64(r, &_pShaderModule_id);
    VkShaderModule pShaderModule = (VkShaderModule)0;
    void *_fn = VFLVkGenLookup("vkCreateShaderModule");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateShaderModule: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateShaderModule: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkShaderModuleCreateInfo*, const VkAllocationCallbacks*, VkShaderModule*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pShaderModule); else VFLVkLogMissing("vkCreateShaderModule");
    if ((int)_ret < 0) VFLVkLogError("vkCreateShaderModule", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pShaderModule_id, (uint64_t)pShaderModule);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyShaderModule(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _shaderModule_id; vfl_vk_r_u64(r, &_shaderModule_id);
    VkShaderModule shaderModule = (VkShaderModule)VFLVkMirrorGet(_shaderModule_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyShaderModule");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyShaderModule: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _shaderModule_id && !shaderModule) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyShaderModule: handle mirror miss (shaderModule=%llu)", (unsigned long long)_shaderModule_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkShaderModule, const VkAllocationCallbacks*))_fn)(device, shaderModule, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyShaderModule");
    if ((int)_ret >= 0) VFLVkMirrorDel(_shaderModule_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreatePipelineCache(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkPipelineCacheCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkPipelineCacheCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pPipelineCache_id = 0; vfl_vk_r_u64(r, &_pPipelineCache_id);
    VkPipelineCache pPipelineCache = (VkPipelineCache)0;
    void *_fn = VFLVkGenLookup("vkCreatePipelineCache");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePipelineCache: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePipelineCache: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineCacheCreateInfo*, const VkAllocationCallbacks*, VkPipelineCache*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pPipelineCache); else VFLVkLogMissing("vkCreatePipelineCache");
    if ((int)_ret < 0) VFLVkLogError("vkCreatePipelineCache", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pPipelineCache_id, (uint64_t)pPipelineCache);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyPipelineCache(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipelineCache_id; vfl_vk_r_u64(r, &_pipelineCache_id);
    VkPipelineCache pipelineCache = (VkPipelineCache)VFLVkMirrorGet(_pipelineCache_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyPipelineCache");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipelineCache: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _pipelineCache_id && !pipelineCache) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipelineCache: handle mirror miss (pipelineCache=%llu)", (unsigned long long)_pipelineCache_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPipelineCache, const VkAllocationCallbacks*))_fn)(device, pipelineCache, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyPipelineCache");
    if ((int)_ret >= 0) VFLVkMirrorDel(_pipelineCache_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPipelineCacheData(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipelineCache_id; vfl_vk_r_u64(r, &_pipelineCache_id);
    VkPipelineCache pipelineCache = (VkPipelineCache)VFLVkMirrorGet(_pipelineCache_id);
    size_t _pDataSize_v; vfl_vk_r_bytes(r, &_pDataSize_v, (uint32_t)sizeof(_pDataSize_v));
    size_t *pDataSize = &_pDataSize_v;
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetPipelineCacheData");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineCacheData: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineCacheData: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _pipelineCache_id && !pipelineCache) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineCacheData: handle mirror miss (pipelineCache=%llu)", (unsigned long long)_pipelineCache_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkPipelineCache, size_t*, void*))_fn)(device, pipelineCache, pDataSize, pData); else VFLVkLogMissing("vkGetPipelineCacheData");
    if ((int)_ret < 0) VFLVkLogError("vkGetPipelineCacheData", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pDataSize) vfl_vk_w_bytes(w, pDataSize, (uint32_t)sizeof(*pDataSize));
}
static void vfl_vk_disp_vkMergePipelineCaches(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _dstCache_id; vfl_vk_r_u64(r, &_dstCache_id);
    VkPipelineCache dstCache = (VkPipelineCache)VFLVkMirrorGet(_dstCache_id);
    uint32_t srcCacheCount; vfl_vk_r_bytes(r, &srcCacheCount, (uint32_t)sizeof(srcCacheCount));
    uint32_t _pSrcCaches_n; vfl_vk_r_u32(r, &_pSrcCaches_n);
    uint64_t _pSrcCaches_ids[1024]; VkPipelineCache _pSrcCaches_arr[1024];
    if (_pSrcCaches_n > 1024) _pSrcCaches_n = 1024;
    for (uint32_t _i = 0; _i < _pSrcCaches_n; ++_i) { vfl_vk_r_u64(r, &_pSrcCaches_ids[_i]); _pSrcCaches_arr[_i] = (VkPipelineCache)VFLVkMirrorGet(_pSrcCaches_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkMergePipelineCaches");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkMergePipelineCaches: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkMergePipelineCaches: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _dstCache_id && !dstCache) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkMergePipelineCaches: handle mirror miss (dstCache=%llu)", (unsigned long long)_dstCache_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pSrcCaches_n; ++_i) if (_pSrcCaches_ids[_i] && !_pSrcCaches_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkMergePipelineCaches: handle mirror miss (pSrcCaches[%u]=%llu)", _i, (unsigned long long)_pSrcCaches_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkPipelineCache, uint32_t, const VkPipelineCache*))_fn)(device, dstCache, srcCacheCount, _pSrcCaches_arr); else VFLVkLogMissing("vkMergePipelineCaches");
    if ((int)_ret < 0) VFLVkLogError("vkMergePipelineCaches", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreatePipelineBinariesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkPipelineBinaryCreateInfoKHR pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkPipelineBinaryCreateInfoKHR(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint32_t _pBinaries_present; vfl_vk_r_u32(r, &_pBinaries_present);
    VkPipelineBinaryHandlesInfoKHR pBinaries; memset(&pBinaries, 0, sizeof(pBinaries));
    if (_pBinaries_present) vfl_vk_unpack_VkPipelineBinaryHandlesInfoKHR(r, &pBinaries);
    void *_fn = VFLVkGenLookup("vkCreatePipelineBinariesKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePipelineBinariesKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePipelineBinariesKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineBinaryCreateInfoKHR*, const VkAllocationCallbacks*, VkPipelineBinaryHandlesInfoKHR*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pBinaries); else VFLVkLogMissing("vkCreatePipelineBinariesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreatePipelineBinariesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPipelineBinaryHandlesInfoKHR(w, &pBinaries);
}
static void vfl_vk_disp_vkDestroyPipelineBinaryKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipelineBinary_id; vfl_vk_r_u64(r, &_pipelineBinary_id);
    VkPipelineBinaryKHR pipelineBinary = (VkPipelineBinaryKHR)VFLVkMirrorGet(_pipelineBinary_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyPipelineBinaryKHR");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipelineBinaryKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _pipelineBinary_id && !pipelineBinary) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipelineBinaryKHR: handle mirror miss (pipelineBinary=%llu)", (unsigned long long)_pipelineBinary_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPipelineBinaryKHR, const VkAllocationCallbacks*))_fn)(device, pipelineBinary, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyPipelineBinaryKHR");
    if ((int)_ret >= 0) VFLVkMirrorDel(_pipelineBinary_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPipelineKeyKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pPipelineCreateInfo_present; vfl_vk_r_u32(r, &_pPipelineCreateInfo_present);
    VkPipelineCreateInfoKHR pPipelineCreateInfo; memset(&pPipelineCreateInfo, 0, sizeof(pPipelineCreateInfo));
    if (_pPipelineCreateInfo_present) vfl_vk_unpack_VkPipelineCreateInfoKHR(r, &pPipelineCreateInfo);
    uint32_t _pPipelineKey_present; vfl_vk_r_u32(r, &_pPipelineKey_present);
    VkPipelineBinaryKeyKHR pPipelineKey; memset(&pPipelineKey, 0, sizeof(pPipelineKey));
    if (_pPipelineKey_present) vfl_vk_unpack_VkPipelineBinaryKeyKHR(r, &pPipelineKey);
    void *_fn = VFLVkGenLookup("vkGetPipelineKeyKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineKeyKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineKeyKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineCreateInfoKHR*, VkPipelineBinaryKeyKHR*))_fn)(device, &pPipelineCreateInfo, &pPipelineKey); else VFLVkLogMissing("vkGetPipelineKeyKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPipelineKeyKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPipelineBinaryKeyKHR(w, &pPipelineKey);
}
static void vfl_vk_disp_vkGetPipelineBinaryDataKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkPipelineBinaryDataInfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkPipelineBinaryDataInfoKHR(r, &pInfo);
    uint32_t _pPipelineBinaryKey_present; vfl_vk_r_u32(r, &_pPipelineBinaryKey_present);
    VkPipelineBinaryKeyKHR pPipelineBinaryKey; memset(&pPipelineBinaryKey, 0, sizeof(pPipelineBinaryKey));
    if (_pPipelineBinaryKey_present) vfl_vk_unpack_VkPipelineBinaryKeyKHR(r, &pPipelineBinaryKey);
    size_t _pPipelineBinaryDataSize_v; vfl_vk_r_bytes(r, &_pPipelineBinaryDataSize_v, (uint32_t)sizeof(_pPipelineBinaryDataSize_v));
    size_t *pPipelineBinaryDataSize = &_pPipelineBinaryDataSize_v;
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pPipelineBinaryData = NULL;
    void *_fn = VFLVkGenLookup("vkGetPipelineBinaryDataKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineBinaryDataKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineBinaryDataKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineBinaryDataInfoKHR*, VkPipelineBinaryKeyKHR*, size_t*, void*))_fn)(device, &pInfo, &pPipelineBinaryKey, pPipelineBinaryDataSize, pPipelineBinaryData); else VFLVkLogMissing("vkGetPipelineBinaryDataKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPipelineBinaryDataKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPipelineBinaryKeyKHR(w, &pPipelineBinaryKey);
    if (pPipelineBinaryDataSize) vfl_vk_w_bytes(w, pPipelineBinaryDataSize, (uint32_t)sizeof(*pPipelineBinaryDataSize));
}
static void vfl_vk_disp_vkReleaseCapturedPipelineDataKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkReleaseCapturedPipelineDataInfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkReleaseCapturedPipelineDataInfoKHR(r, &pInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkReleaseCapturedPipelineDataKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkReleaseCapturedPipelineDataKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkReleaseCapturedPipelineDataKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkReleaseCapturedPipelineDataInfoKHR*, const VkAllocationCallbacks*))_fn)(device, &pInfo, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkReleaseCapturedPipelineDataKHR");
    if ((int)_ret < 0) VFLVkLogError("vkReleaseCapturedPipelineDataKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateGraphicsPipelines(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipelineCache_id; vfl_vk_r_u64(r, &_pipelineCache_id);
    VkPipelineCache pipelineCache = (VkPipelineCache)VFLVkMirrorGet(_pipelineCache_id);
    uint32_t createInfoCount; vfl_vk_r_bytes(r, &createInfoCount, (uint32_t)sizeof(createInfoCount));
    uint32_t _pCreateInfos_n; vfl_vk_r_u32(r, &_pCreateInfos_n);
    if (_pCreateInfos_n > 4096) _pCreateInfos_n = 0;   /* 容量上限保护 */
    VkGraphicsPipelineCreateInfo *pCreateInfos = NULL;
    if (_pCreateInfos_n) { pCreateInfos = calloc(_pCreateInfos_n, sizeof(VkGraphicsPipelineCreateInfo)); for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) vfl_vk_unpack_VkGraphicsPipelineCreateInfo(r, &pCreateInfos[_i]); }
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint32_t _pPipelines_n; vfl_vk_r_u32(r, &_pPipelines_n);
    uint64_t _pPipelines_ids[1024]; VkPipeline _pPipelines_arr[1024];
    if (_pPipelines_n > 1024) _pPipelines_n = 1024;
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) { vfl_vk_r_u64(r, &_pPipelines_ids[_i]); _pPipelines_arr[_i] = (VkPipeline)VFLVkMirrorGet(_pPipelines_ids[_i]); }
    if (vfl_hook_logf) {
        for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) {
            const VkGraphicsPipelineCreateInfo *_ci = &pCreateInfos[_i];
            vfl_hook_logf("[VFL VK] gp[%u] stages=%u pStages=%p pVI=%p pIA=%p pVS=%p pRS=%p pMS=%p pDS=%p pCB=%p pDyn=%p layout=%p rp=%p pNext=%p",
                _i, _ci->stageCount, (void *)_ci->pStages, (void *)_ci->pVertexInputState,
                (void *)_ci->pInputAssemblyState, (void *)_ci->pViewportState, (void *)_ci->pRasterizationState,
                (void *)_ci->pMultisampleState, (void *)_ci->pDepthStencilState, (void *)_ci->pColorBlendState,
                (void *)_ci->pDynamicState, (void *)_ci->layout, (void *)_ci->renderPass, _ci->pNext);
            for (const void *_pp = _ci->pNext; _pp; ) {
                uint32_t _st; memcpy(&_st, _pp, 4);
                vfl_hook_logf("[VFL VK] gp[%u] pNext sType=%u", _i, _st);
                if (_st == 1000044002u) {
                    const VkPipelineRenderingCreateInfo *_pr = (const VkPipelineRenderingCreateInfo *)_pp;
                    vfl_hook_logf("[VFL VK] gp[%u] renderInfo colorCount=%u pFormats=%p depth=%u stencil=%u",
                        _i, _pr->colorAttachmentCount, (void *)_pr->pColorAttachmentFormats,
                        (unsigned)_pr->depthAttachmentFormat, (unsigned)_pr->stencilAttachmentFormat);
                    for (uint32_t _k = 0; _pr->pColorAttachmentFormats && _k < _pr->colorAttachmentCount; ++_k)
                        vfl_hook_logf("[VFL VK] gp[%u] fmt[%u]=%u", _i, _k, (unsigned)_pr->pColorAttachmentFormats[_k]);
                }
            if (_ci->pColorBlendState)
                vfl_hook_logf("[VFL VK] gp[%u] cb logic=%u attCount=%u pAttach=%p",
                    _i, (unsigned)_ci->pColorBlendState->logicOpEnable, _ci->pColorBlendState->attachmentCount,
                    (void *)_ci->pColorBlendState->pAttachments);
                memcpy(&_pp, (const uint8_t *)_pp + 8, 8); }
            for (uint32_t _j = 0; _ci->pStages && _j < _ci->stageCount; ++_j)
                vfl_hook_logf("[VFL VK] gp[%u] stage[%u] mod=%p pName=%p spec=%p",
                    _i, _j, (void *)_ci->pStages[_j].module, (void *)_ci->pStages[_j].pName,
                    (void *)_ci->pStages[_j].pSpecializationInfo);
        }
        vfl_hook_logf("[VFL VK] gp read off=%u len=%u", r->off, r->len);
    }
    for (uint32_t _pi = 0; _pi < _pCreateInfos_n; ++_pi) {
        VkPipelineDynamicStateCreateInfo *_ds = (VkPipelineDynamicStateCreateInfo *)pCreateInfos[_pi].pDynamicState;
        if (!_ds || !_ds->pDynamicStates) continue;
        uint32_t _w = 0;
        for (uint32_t _k = 0; _k < _ds->dynamicStateCount; ++_k) {
            if ((uint32_t)_ds->pDynamicStates[_k] == 1000267005u) continue;
            ((VkDynamicState *)_ds->pDynamicStates)[_w++] = _ds->pDynamicStates[_k];
        }
        if (_w != _ds->dynamicStateCount && vfl_hook_logf)
            vfl_hook_logf("[VFL VK] gp[%u] strip VERTEX_INPUT_BINDING_STRIDE (%u -> %u)", _pi, _ds->dynamicStateCount, _w);
        _ds->dynamicStateCount = _w;
    }
    void *_fn = VFLVkGenLookup("vkCreateGraphicsPipelines");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateGraphicsPipelines: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateGraphicsPipelines: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _pipelineCache_id && !pipelineCache) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateGraphicsPipelines: handle mirror miss (pipelineCache=%llu)", (unsigned long long)_pipelineCache_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkPipelineCache, uint32_t, const VkGraphicsPipelineCreateInfo*, const VkAllocationCallbacks*, VkPipeline*))_fn)(device, pipelineCache, createInfoCount, pCreateInfos, (_pAllocator_present ? &pAllocator : NULL), _pPipelines_arr); else VFLVkLogMissing("vkCreateGraphicsPipelines");
    if ((int)_ret < 0) VFLVkLogError("vkCreateGraphicsPipelines", (int)_ret);
    if ((int)_ret >= 0) for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) VFLVkMirrorPut(_pPipelines_ids[_i], (uint64_t)_pPipelines_arr[_i]);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkCreateComputePipelines(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipelineCache_id; vfl_vk_r_u64(r, &_pipelineCache_id);
    VkPipelineCache pipelineCache = (VkPipelineCache)VFLVkMirrorGet(_pipelineCache_id);
    uint32_t createInfoCount; vfl_vk_r_bytes(r, &createInfoCount, (uint32_t)sizeof(createInfoCount));
    uint32_t _pCreateInfos_n; vfl_vk_r_u32(r, &_pCreateInfos_n);
    if (_pCreateInfos_n > 4096) _pCreateInfos_n = 0;   /* 容量上限保护 */
    VkComputePipelineCreateInfo *pCreateInfos = NULL;
    if (_pCreateInfos_n) { pCreateInfos = calloc(_pCreateInfos_n, sizeof(VkComputePipelineCreateInfo)); for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) vfl_vk_unpack_VkComputePipelineCreateInfo(r, &pCreateInfos[_i]); }
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint32_t _pPipelines_n; vfl_vk_r_u32(r, &_pPipelines_n);
    uint64_t _pPipelines_ids[1024]; VkPipeline _pPipelines_arr[1024];
    if (_pPipelines_n > 1024) _pPipelines_n = 1024;
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) { vfl_vk_r_u64(r, &_pPipelines_ids[_i]); _pPipelines_arr[_i] = (VkPipeline)VFLVkMirrorGet(_pPipelines_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCreateComputePipelines");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateComputePipelines: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateComputePipelines: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _pipelineCache_id && !pipelineCache) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateComputePipelines: handle mirror miss (pipelineCache=%llu)", (unsigned long long)_pipelineCache_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkPipelineCache, uint32_t, const VkComputePipelineCreateInfo*, const VkAllocationCallbacks*, VkPipeline*))_fn)(device, pipelineCache, createInfoCount, pCreateInfos, (_pAllocator_present ? &pAllocator : NULL), _pPipelines_arr); else VFLVkLogMissing("vkCreateComputePipelines");
    if ((int)_ret < 0) VFLVkLogError("vkCreateComputePipelines", (int)_ret);
    if ((int)_ret >= 0) for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) VFLVkMirrorPut(_pPipelines_ids[_i], (uint64_t)_pPipelines_arr[_i]);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyPipeline(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipeline_id; vfl_vk_r_u64(r, &_pipeline_id);
    VkPipeline pipeline = (VkPipeline)VFLVkMirrorGet(_pipeline_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyPipeline");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipeline: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _pipeline_id && !pipeline) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipeline: handle mirror miss (pipeline=%llu)", (unsigned long long)_pipeline_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPipeline, const VkAllocationCallbacks*))_fn)(device, pipeline, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyPipeline");
    if ((int)_ret >= 0) VFLVkMirrorDel(_pipeline_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreatePipelineLayout(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkPipelineLayoutCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkPipelineLayoutCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pPipelineLayout_id = 0; vfl_vk_r_u64(r, &_pPipelineLayout_id);
    VkPipelineLayout pPipelineLayout = (VkPipelineLayout)0;
    void *_fn = VFLVkGenLookup("vkCreatePipelineLayout");
    if (_fn && pCreateInfo.pSetLayouts) for (uint32_t _i = 0; _i < (uint32_t)(pCreateInfo.setLayoutCount); ++_i) if (!pCreateInfo.pSetLayouts[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePipelineLayout: null handle in VkPipelineLayoutCreateInfo.pSetLayouts[%u]", _i); _fn = NULL; break; }
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePipelineLayout: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePipelineLayout: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineLayoutCreateInfo*, const VkAllocationCallbacks*, VkPipelineLayout*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pPipelineLayout); else VFLVkLogMissing("vkCreatePipelineLayout");
    if ((int)_ret < 0) VFLVkLogError("vkCreatePipelineLayout", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pPipelineLayout_id, (uint64_t)pPipelineLayout);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyPipelineLayout(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipelineLayout_id; vfl_vk_r_u64(r, &_pipelineLayout_id);
    VkPipelineLayout pipelineLayout = (VkPipelineLayout)VFLVkMirrorGet(_pipelineLayout_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyPipelineLayout");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipelineLayout: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _pipelineLayout_id && !pipelineLayout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPipelineLayout: handle mirror miss (pipelineLayout=%llu)", (unsigned long long)_pipelineLayout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPipelineLayout, const VkAllocationCallbacks*))_fn)(device, pipelineLayout, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyPipelineLayout");
    if ((int)_ret >= 0) VFLVkMirrorDel(_pipelineLayout_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateSampler(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkSamplerCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkSamplerCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pSampler_id = 0; vfl_vk_r_u64(r, &_pSampler_id);
    VkSampler pSampler = (VkSampler)0;
    void *_fn = VFLVkGenLookup("vkCreateSampler");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSampler: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSampler: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSamplerCreateInfo*, const VkAllocationCallbacks*, VkSampler*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pSampler); else VFLVkLogMissing("vkCreateSampler");
    if ((int)_ret < 0) VFLVkLogError("vkCreateSampler", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pSampler_id, (uint64_t)pSampler);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroySampler(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _sampler_id; vfl_vk_r_u64(r, &_sampler_id);
    VkSampler sampler = (VkSampler)VFLVkMirrorGet(_sampler_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroySampler");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroySampler: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _sampler_id && !sampler) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroySampler: handle mirror miss (sampler=%llu)", (unsigned long long)_sampler_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkSampler, const VkAllocationCallbacks*))_fn)(device, sampler, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroySampler");
    if ((int)_ret >= 0) VFLVkMirrorDel(_sampler_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateDescriptorSetLayout(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkDescriptorSetLayoutCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkDescriptorSetLayoutCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pSetLayout_id = 0; vfl_vk_r_u64(r, &_pSetLayout_id);
    VkDescriptorSetLayout pSetLayout = (VkDescriptorSetLayout)0;
    void *_fn = VFLVkGenLookup("vkCreateDescriptorSetLayout");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDescriptorSetLayout: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDescriptorSetLayout: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorSetLayoutCreateInfo*, const VkAllocationCallbacks*, VkDescriptorSetLayout*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pSetLayout); else VFLVkLogMissing("vkCreateDescriptorSetLayout");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDescriptorSetLayout", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pSetLayout_id, (uint64_t)pSetLayout);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyDescriptorSetLayout(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorSetLayout_id; vfl_vk_r_u64(r, &_descriptorSetLayout_id);
    VkDescriptorSetLayout descriptorSetLayout = (VkDescriptorSetLayout)VFLVkMirrorGet(_descriptorSetLayout_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyDescriptorSetLayout");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDescriptorSetLayout: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _descriptorSetLayout_id && !descriptorSetLayout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDescriptorSetLayout: handle mirror miss (descriptorSetLayout=%llu)", (unsigned long long)_descriptorSetLayout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorSetLayout, const VkAllocationCallbacks*))_fn)(device, descriptorSetLayout, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyDescriptorSetLayout");
    if ((int)_ret >= 0) VFLVkMirrorDel(_descriptorSetLayout_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateDescriptorPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkDescriptorPoolCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkDescriptorPoolCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pDescriptorPool_id = 0; vfl_vk_r_u64(r, &_pDescriptorPool_id);
    VkDescriptorPool pDescriptorPool = (VkDescriptorPool)0;
    void *_fn = VFLVkGenLookup("vkCreateDescriptorPool");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDescriptorPool: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDescriptorPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorPoolCreateInfo*, const VkAllocationCallbacks*, VkDescriptorPool*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pDescriptorPool); else VFLVkLogMissing("vkCreateDescriptorPool");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDescriptorPool", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pDescriptorPool_id, (uint64_t)pDescriptorPool);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyDescriptorPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorPool_id; vfl_vk_r_u64(r, &_descriptorPool_id);
    VkDescriptorPool descriptorPool = (VkDescriptorPool)VFLVkMirrorGet(_descriptorPool_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyDescriptorPool");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDescriptorPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _descriptorPool_id && !descriptorPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDescriptorPool: handle mirror miss (descriptorPool=%llu)", (unsigned long long)_descriptorPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorPool, const VkAllocationCallbacks*))_fn)(device, descriptorPool, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyDescriptorPool");
    if ((int)_ret >= 0) VFLVkMirrorDel(_descriptorPool_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkResetDescriptorPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorPool_id; vfl_vk_r_u64(r, &_descriptorPool_id);
    VkDescriptorPool descriptorPool = (VkDescriptorPool)VFLVkMirrorGet(_descriptorPool_id);
    VkDescriptorPoolResetFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkResetDescriptorPool");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetDescriptorPool: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetDescriptorPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _descriptorPool_id && !descriptorPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetDescriptorPool: handle mirror miss (descriptorPool=%llu)", (unsigned long long)_descriptorPool_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDescriptorPool, VkDescriptorPoolResetFlags))_fn)(device, descriptorPool, flags); else VFLVkLogMissing("vkResetDescriptorPool");
    if ((int)_ret < 0) VFLVkLogError("vkResetDescriptorPool", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkAllocateDescriptorSets(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pAllocateInfo_present; vfl_vk_r_u32(r, &_pAllocateInfo_present);
    VkDescriptorSetAllocateInfo pAllocateInfo; memset(&pAllocateInfo, 0, sizeof(pAllocateInfo));
    if (_pAllocateInfo_present) vfl_vk_unpack_VkDescriptorSetAllocateInfo(r, &pAllocateInfo);
    uint32_t _pDescriptorSets_n; vfl_vk_r_u32(r, &_pDescriptorSets_n);
    uint64_t _pDescriptorSets_ids[1024]; VkDescriptorSet _pDescriptorSets_arr[1024];
    if (_pDescriptorSets_n > 1024) _pDescriptorSets_n = 1024;
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) { vfl_vk_r_u64(r, &_pDescriptorSets_ids[_i]); _pDescriptorSets_arr[_i] = (VkDescriptorSet)VFLVkMirrorGet(_pDescriptorSets_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkAllocateDescriptorSets");
    if (_fn && pAllocateInfo.pSetLayouts) for (uint32_t _i = 0; _i < (uint32_t)(pAllocateInfo.descriptorSetCount); ++_i) if (!pAllocateInfo.pSetLayouts[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkAllocateDescriptorSets: null handle in VkDescriptorSetAllocateInfo.pSetLayouts[%u]", _i); _fn = NULL; break; }
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkAllocateDescriptorSets: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkAllocateDescriptorSets: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorSetAllocateInfo*, VkDescriptorSet*))_fn)(device, &pAllocateInfo, _pDescriptorSets_arr); else VFLVkLogMissing("vkAllocateDescriptorSets");
    if ((int)_ret < 0) VFLVkLogError("vkAllocateDescriptorSets", (int)_ret);
    if ((int)_ret >= 0) for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) VFLVkMirrorPut(_pDescriptorSets_ids[_i], (uint64_t)_pDescriptorSets_arr[_i]);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkFreeDescriptorSets(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorPool_id; vfl_vk_r_u64(r, &_descriptorPool_id);
    VkDescriptorPool descriptorPool = (VkDescriptorPool)VFLVkMirrorGet(_descriptorPool_id);
    uint32_t descriptorSetCount; vfl_vk_r_bytes(r, &descriptorSetCount, (uint32_t)sizeof(descriptorSetCount));
    uint32_t _pDescriptorSets_n; vfl_vk_r_u32(r, &_pDescriptorSets_n);
    uint64_t _pDescriptorSets_ids[1024]; VkDescriptorSet _pDescriptorSets_arr[1024];
    if (_pDescriptorSets_n > 1024) _pDescriptorSets_n = 1024;
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) { vfl_vk_r_u64(r, &_pDescriptorSets_ids[_i]); _pDescriptorSets_arr[_i] = (VkDescriptorSet)VFLVkMirrorGet(_pDescriptorSets_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkFreeDescriptorSets");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkFreeDescriptorSets: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkFreeDescriptorSets: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _descriptorPool_id && !descriptorPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkFreeDescriptorSets: handle mirror miss (descriptorPool=%llu)", (unsigned long long)_descriptorPool_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pDescriptorSets_n; ++_i) if (_pDescriptorSets_ids[_i] && !_pDescriptorSets_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkFreeDescriptorSets: handle mirror miss (pDescriptorSets[%u]=%llu)", _i, (unsigned long long)_pDescriptorSets_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDescriptorPool, uint32_t, const VkDescriptorSet*))_fn)(device, descriptorPool, descriptorSetCount, _pDescriptorSets_arr); else VFLVkLogMissing("vkFreeDescriptorSets");
    if ((int)_ret < 0) VFLVkLogError("vkFreeDescriptorSets", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorDel(_descriptorPool_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkUpdateDescriptorSets(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t descriptorWriteCount; vfl_vk_r_bytes(r, &descriptorWriteCount, (uint32_t)sizeof(descriptorWriteCount));
    uint32_t _pDescriptorWrites_n; vfl_vk_r_u32(r, &_pDescriptorWrites_n);
    if (_pDescriptorWrites_n > 4096) _pDescriptorWrites_n = 0;   /* 容量上限保护 */
    VkWriteDescriptorSet *pDescriptorWrites = NULL;
    if (_pDescriptorWrites_n) { pDescriptorWrites = calloc(_pDescriptorWrites_n, sizeof(VkWriteDescriptorSet)); for (uint32_t _i = 0; _i < _pDescriptorWrites_n; ++_i) vfl_vk_unpack_VkWriteDescriptorSet(r, &pDescriptorWrites[_i]); }
    uint32_t descriptorCopyCount; vfl_vk_r_bytes(r, &descriptorCopyCount, (uint32_t)sizeof(descriptorCopyCount));
    uint32_t _pDescriptorCopies_n; vfl_vk_r_u32(r, &_pDescriptorCopies_n);
    if (_pDescriptorCopies_n > 4096) _pDescriptorCopies_n = 0;   /* 容量上限保护 */
    VkCopyDescriptorSet *pDescriptorCopies = NULL;
    if (_pDescriptorCopies_n) { pDescriptorCopies = calloc(_pDescriptorCopies_n, sizeof(VkCopyDescriptorSet)); for (uint32_t _i = 0; _i < _pDescriptorCopies_n; ++_i) vfl_vk_unpack_VkCopyDescriptorSet(r, &pDescriptorCopies[_i]); }
    void *_fn = VFLVkGenLookup("vkUpdateDescriptorSets");
    if (_fn && pDescriptorWrites->pTexelBufferView) for (uint32_t _i = 0; _i < (uint32_t)(pDescriptorWrites->descriptorCount); ++_i) if (!pDescriptorWrites->pTexelBufferView[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSets: null handle in VkWriteDescriptorSet.pTexelBufferView[%u]", _i); _fn = NULL; break; }
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSets: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSets: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, uint32_t, const VkWriteDescriptorSet*, uint32_t, const VkCopyDescriptorSet*))_fn)(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies); else VFLVkLogMissing("vkUpdateDescriptorSets");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateFramebuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkFramebufferCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkFramebufferCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pFramebuffer_id = 0; vfl_vk_r_u64(r, &_pFramebuffer_id);
    VkFramebuffer pFramebuffer = (VkFramebuffer)0;
    void *_fn = VFLVkGenLookup("vkCreateFramebuffer");
    if (_fn && pCreateInfo.pAttachments) for (uint32_t _i = 0; _i < (uint32_t)(pCreateInfo.attachmentCount); ++_i) if (!pCreateInfo.pAttachments[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateFramebuffer: null handle in VkFramebufferCreateInfo.pAttachments[%u]", _i); _fn = NULL; break; }
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateFramebuffer: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateFramebuffer: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkFramebufferCreateInfo*, const VkAllocationCallbacks*, VkFramebuffer*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pFramebuffer); else VFLVkLogMissing("vkCreateFramebuffer");
    if ((int)_ret < 0) VFLVkLogError("vkCreateFramebuffer", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pFramebuffer_id, (uint64_t)pFramebuffer);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyFramebuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _framebuffer_id; vfl_vk_r_u64(r, &_framebuffer_id);
    VkFramebuffer framebuffer = (VkFramebuffer)VFLVkMirrorGet(_framebuffer_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyFramebuffer");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyFramebuffer: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _framebuffer_id && !framebuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyFramebuffer: handle mirror miss (framebuffer=%llu)", (unsigned long long)_framebuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkFramebuffer, const VkAllocationCallbacks*))_fn)(device, framebuffer, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyFramebuffer");
    if ((int)_ret >= 0) VFLVkMirrorDel(_framebuffer_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateRenderPass(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkRenderPassCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkRenderPassCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pRenderPass_id = 0; vfl_vk_r_u64(r, &_pRenderPass_id);
    VkRenderPass pRenderPass = (VkRenderPass)0;
    void *_fn = VFLVkGenLookup("vkCreateRenderPass");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateRenderPass: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateRenderPass: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkRenderPassCreateInfo*, const VkAllocationCallbacks*, VkRenderPass*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pRenderPass); else VFLVkLogMissing("vkCreateRenderPass");
    if ((int)_ret < 0) VFLVkLogError("vkCreateRenderPass", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pRenderPass_id, (uint64_t)pRenderPass);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyRenderPass(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _renderPass_id; vfl_vk_r_u64(r, &_renderPass_id);
    VkRenderPass renderPass = (VkRenderPass)VFLVkMirrorGet(_renderPass_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyRenderPass");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyRenderPass: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _renderPass_id && !renderPass) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyRenderPass: handle mirror miss (renderPass=%llu)", (unsigned long long)_renderPass_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkRenderPass, const VkAllocationCallbacks*))_fn)(device, renderPass, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyRenderPass");
    if ((int)_ret >= 0) VFLVkMirrorDel(_renderPass_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetRenderAreaGranularity(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _renderPass_id; vfl_vk_r_u64(r, &_renderPass_id);
    VkRenderPass renderPass = (VkRenderPass)VFLVkMirrorGet(_renderPass_id);
    uint32_t _pGranularity_present; vfl_vk_r_u32(r, &_pGranularity_present);
    VkExtent2D pGranularity; memset(&pGranularity, 0, sizeof(pGranularity));
    if (_pGranularity_present) vfl_vk_unpack_VkExtent2D(r, &pGranularity);
    void *_fn = VFLVkGenLookup("vkGetRenderAreaGranularity");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetRenderAreaGranularity: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetRenderAreaGranularity: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _renderPass_id && !renderPass) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetRenderAreaGranularity: handle mirror miss (renderPass=%llu)", (unsigned long long)_renderPass_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkRenderPass, VkExtent2D*))_fn)(device, renderPass, &pGranularity); else VFLVkLogMissing("vkGetRenderAreaGranularity");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkExtent2D(w, &pGranularity);
}
static void vfl_vk_disp_vkGetRenderingAreaGranularity(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pRenderingAreaInfo_present; vfl_vk_r_u32(r, &_pRenderingAreaInfo_present);
    VkRenderingAreaInfo pRenderingAreaInfo; memset(&pRenderingAreaInfo, 0, sizeof(pRenderingAreaInfo));
    if (_pRenderingAreaInfo_present) vfl_vk_unpack_VkRenderingAreaInfo(r, &pRenderingAreaInfo);
    uint32_t _pGranularity_present; vfl_vk_r_u32(r, &_pGranularity_present);
    VkExtent2D pGranularity; memset(&pGranularity, 0, sizeof(pGranularity));
    if (_pGranularity_present) vfl_vk_unpack_VkExtent2D(r, &pGranularity);
    void *_fn = VFLVkGenLookup("vkGetRenderingAreaGranularity");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetRenderingAreaGranularity: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetRenderingAreaGranularity: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkRenderingAreaInfo*, VkExtent2D*))_fn)(device, &pRenderingAreaInfo, &pGranularity); else VFLVkLogMissing("vkGetRenderingAreaGranularity");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkExtent2D(w, &pGranularity);
}
static void vfl_vk_disp_vkCreateCommandPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkCommandPoolCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkCommandPoolCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pCommandPool_id = 0; vfl_vk_r_u64(r, &_pCommandPool_id);
    VkCommandPool pCommandPool = (VkCommandPool)0;
    void *_fn = VFLVkGenLookup("vkCreateCommandPool");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateCommandPool: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateCommandPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkCommandPoolCreateInfo*, const VkAllocationCallbacks*, VkCommandPool*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pCommandPool); else VFLVkLogMissing("vkCreateCommandPool");
    if ((int)_ret < 0) VFLVkLogError("vkCreateCommandPool", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pCommandPool_id, (uint64_t)pCommandPool);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkResetCommandPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _commandPool_id; vfl_vk_r_u64(r, &_commandPool_id);
    VkCommandPool commandPool = (VkCommandPool)VFLVkMirrorGet(_commandPool_id);
    VkCommandPoolResetFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkResetCommandPool");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetCommandPool: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetCommandPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _commandPool_id && !commandPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetCommandPool: handle mirror miss (commandPool=%llu)", (unsigned long long)_commandPool_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkCommandPool, VkCommandPoolResetFlags))_fn)(device, commandPool, flags); else VFLVkLogMissing("vkResetCommandPool");
    if ((int)_ret < 0) VFLVkLogError("vkResetCommandPool", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkResetCommandBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkCommandBufferResetFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkResetCommandBuffer");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetCommandBuffer: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkResetCommandBuffer: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkCommandBuffer, VkCommandBufferResetFlags))_fn)(commandBuffer, flags); else VFLVkLogMissing("vkResetCommandBuffer");
    if ((int)_ret < 0) VFLVkLogError("vkResetCommandBuffer", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindPipeline(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPipelineBindPoint pipelineBindPoint; vfl_vk_r_bytes(r, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    uint64_t _pipeline_id; vfl_vk_r_u64(r, &_pipeline_id);
    VkPipeline pipeline = (VkPipeline)VFLVkMirrorGet(_pipeline_id);
    void *_fn = VFLVkGenLookup("vkCmdBindPipeline");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindPipeline: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindPipeline: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _pipeline_id && !pipeline) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindPipeline: handle mirror miss (pipeline=%llu)", (unsigned long long)_pipeline_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineBindPoint, VkPipeline))_fn)(commandBuffer, pipelineBindPoint, pipeline); else VFLVkLogMissing("vkCmdBindPipeline");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetAttachmentFeedbackLoopEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkImageAspectFlags aspectMask; vfl_vk_r_bytes(r, &aspectMask, (uint32_t)sizeof(aspectMask));
    void *_fn = VFLVkGenLookup("vkCmdSetAttachmentFeedbackLoopEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetAttachmentFeedbackLoopEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetAttachmentFeedbackLoopEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImageAspectFlags))_fn)(commandBuffer, aspectMask); else VFLVkLogMissing("vkCmdSetAttachmentFeedbackLoopEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetViewport(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstViewport; vfl_vk_r_bytes(r, &firstViewport, (uint32_t)sizeof(firstViewport));
    uint32_t viewportCount; vfl_vk_r_bytes(r, &viewportCount, (uint32_t)sizeof(viewportCount));
    uint32_t _pViewports_n; vfl_vk_r_u32(r, &_pViewports_n);
    if (_pViewports_n > 4096) _pViewports_n = 0;   /* 容量上限保护 */
    VkViewport *pViewports = NULL;
    if (_pViewports_n) { pViewports = calloc(_pViewports_n, sizeof(VkViewport)); for (uint32_t _i = 0; _i < _pViewports_n; ++_i) vfl_vk_unpack_VkViewport(r, &pViewports[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetViewport");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewport: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewport: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkViewport*))_fn)(commandBuffer, firstViewport, viewportCount, pViewports); else VFLVkLogMissing("vkCmdSetViewport");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetScissor(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstScissor; vfl_vk_r_bytes(r, &firstScissor, (uint32_t)sizeof(firstScissor));
    uint32_t scissorCount; vfl_vk_r_bytes(r, &scissorCount, (uint32_t)sizeof(scissorCount));
    uint32_t _pScissors_n; vfl_vk_r_u32(r, &_pScissors_n);
    if (_pScissors_n > 4096) _pScissors_n = 0;   /* 容量上限保护 */
    VkRect2D *pScissors = NULL;
    if (_pScissors_n) { pScissors = calloc(_pScissors_n, sizeof(VkRect2D)); for (uint32_t _i = 0; _i < _pScissors_n; ++_i) vfl_vk_unpack_VkRect2D(r, &pScissors[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetScissor");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetScissor: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetScissor: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkRect2D*))_fn)(commandBuffer, firstScissor, scissorCount, pScissors); else VFLVkLogMissing("vkCmdSetScissor");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetLineWidth(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    float lineWidth; vfl_vk_r_bytes(r, &lineWidth, (uint32_t)sizeof(lineWidth));
    void *_fn = VFLVkGenLookup("vkCmdSetLineWidth");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineWidth: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineWidth: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, float))_fn)(commandBuffer, lineWidth); else VFLVkLogMissing("vkCmdSetLineWidth");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthBias(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    float depthBiasConstantFactor; vfl_vk_r_bytes(r, &depthBiasConstantFactor, (uint32_t)sizeof(depthBiasConstantFactor));
    float depthBiasClamp; vfl_vk_r_bytes(r, &depthBiasClamp, (uint32_t)sizeof(depthBiasClamp));
    float depthBiasSlopeFactor; vfl_vk_r_bytes(r, &depthBiasSlopeFactor, (uint32_t)sizeof(depthBiasSlopeFactor));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthBias");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBias: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBias: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, float, float, float))_fn)(commandBuffer, depthBiasConstantFactor, depthBiasClamp, depthBiasSlopeFactor); else VFLVkLogMissing("vkCmdSetDepthBias");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetBlendConstants(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    float _blendConstants_v; vfl_vk_r_bytes(r, &_blendConstants_v, (uint32_t)sizeof(_blendConstants_v));
    float *blendConstants = &_blendConstants_v;
    void *_fn = VFLVkGenLookup("vkCmdSetBlendConstants");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetBlendConstants: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetBlendConstants: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const float*))_fn)(commandBuffer, blendConstants); else VFLVkLogMissing("vkCmdSetBlendConstants");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthBounds(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    float minDepthBounds; vfl_vk_r_bytes(r, &minDepthBounds, (uint32_t)sizeof(minDepthBounds));
    float maxDepthBounds; vfl_vk_r_bytes(r, &maxDepthBounds, (uint32_t)sizeof(maxDepthBounds));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthBounds");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBounds: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBounds: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, float, float))_fn)(commandBuffer, minDepthBounds, maxDepthBounds); else VFLVkLogMissing("vkCmdSetDepthBounds");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetStencilCompareMask(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkStencilFaceFlags faceMask; vfl_vk_r_bytes(r, &faceMask, (uint32_t)sizeof(faceMask));
    uint32_t compareMask; vfl_vk_r_bytes(r, &compareMask, (uint32_t)sizeof(compareMask));
    void *_fn = VFLVkGenLookup("vkCmdSetStencilCompareMask");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilCompareMask: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilCompareMask: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkStencilFaceFlags, uint32_t))_fn)(commandBuffer, faceMask, compareMask); else VFLVkLogMissing("vkCmdSetStencilCompareMask");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetStencilWriteMask(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkStencilFaceFlags faceMask; vfl_vk_r_bytes(r, &faceMask, (uint32_t)sizeof(faceMask));
    uint32_t writeMask; vfl_vk_r_bytes(r, &writeMask, (uint32_t)sizeof(writeMask));
    void *_fn = VFLVkGenLookup("vkCmdSetStencilWriteMask");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilWriteMask: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilWriteMask: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkStencilFaceFlags, uint32_t))_fn)(commandBuffer, faceMask, writeMask); else VFLVkLogMissing("vkCmdSetStencilWriteMask");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetStencilReference(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkStencilFaceFlags faceMask; vfl_vk_r_bytes(r, &faceMask, (uint32_t)sizeof(faceMask));
    uint32_t reference; vfl_vk_r_bytes(r, &reference, (uint32_t)sizeof(reference));
    void *_fn = VFLVkGenLookup("vkCmdSetStencilReference");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilReference: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilReference: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkStencilFaceFlags, uint32_t))_fn)(commandBuffer, faceMask, reference); else VFLVkLogMissing("vkCmdSetStencilReference");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindDescriptorSets(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPipelineBindPoint pipelineBindPoint; vfl_vk_r_bytes(r, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkPipelineLayout layout = (VkPipelineLayout)VFLVkMirrorGet(_layout_id);
    uint32_t firstSet; vfl_vk_r_bytes(r, &firstSet, (uint32_t)sizeof(firstSet));
    uint32_t descriptorSetCount; vfl_vk_r_bytes(r, &descriptorSetCount, (uint32_t)sizeof(descriptorSetCount));
    uint32_t _pDescriptorSets_n; vfl_vk_r_u32(r, &_pDescriptorSets_n);
    uint64_t _pDescriptorSets_ids[1024]; VkDescriptorSet _pDescriptorSets_arr[1024];
    if (_pDescriptorSets_n > 1024) _pDescriptorSets_n = 1024;
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) { vfl_vk_r_u64(r, &_pDescriptorSets_ids[_i]); _pDescriptorSets_arr[_i] = (VkDescriptorSet)VFLVkMirrorGet(_pDescriptorSets_ids[_i]); }
    uint32_t dynamicOffsetCount; vfl_vk_r_bytes(r, &dynamicOffsetCount, (uint32_t)sizeof(dynamicOffsetCount));
    uint32_t _pDynamicOffsets_n; vfl_vk_r_u32(r, &_pDynamicOffsets_n);
    uint32_t *pDynamicOffsets = NULL;
    if (_pDynamicOffsets_n) { pDynamicOffsets = malloc(_pDynamicOffsets_n * sizeof(uint32_t)); vfl_vk_r_bytes(r, pDynamicOffsets, _pDynamicOffsets_n * (uint32_t)sizeof(uint32_t)); }
    void *_fn = VFLVkGenLookup("vkCmdBindDescriptorSets");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorSets: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorSets: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorSets: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pDescriptorSets_n; ++_i) if (_pDescriptorSets_ids[_i] && !_pDescriptorSets_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorSets: handle mirror miss (pDescriptorSets[%u]=%llu)", _i, (unsigned long long)_pDescriptorSets_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineBindPoint, VkPipelineLayout, uint32_t, uint32_t, const VkDescriptorSet*, uint32_t, const uint32_t*))_fn)(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, _pDescriptorSets_arr, dynamicOffsetCount, pDynamicOffsets); else VFLVkLogMissing("vkCmdBindDescriptorSets");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindIndexBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    VkIndexType indexType; vfl_vk_r_bytes(r, &indexType, (uint32_t)sizeof(indexType));
    void *_fn = VFLVkGenLookup("vkCmdBindIndexBuffer");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, VkIndexType))_fn)(commandBuffer, buffer, offset, indexType); else VFLVkLogMissing("vkCmdBindIndexBuffer");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindVertexBuffers(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstBinding; vfl_vk_r_bytes(r, &firstBinding, (uint32_t)sizeof(firstBinding));
    uint32_t bindingCount; vfl_vk_r_bytes(r, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBuffers_n; vfl_vk_r_u32(r, &_pBuffers_n);
    uint64_t _pBuffers_ids[1024]; VkBuffer _pBuffers_arr[1024];
    if (_pBuffers_n > 1024) _pBuffers_n = 1024;
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pBuffers_ids[_i]); _pBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pBuffers_ids[_i]); }
    uint32_t _pOffsets_n; vfl_vk_r_u32(r, &_pOffsets_n);
    VkDeviceSize *pOffsets = NULL;
    if (_pOffsets_n) { pOffsets = malloc(_pOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pOffsets, _pOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdBindVertexBuffers");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pBuffers_n; ++_i) if (_pBuffers_ids[_i] && !_pBuffers_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers: handle mirror miss (pBuffers[%u]=%llu)", _i, (unsigned long long)_pBuffers_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBuffer*, const VkDeviceSize*))_fn)(commandBuffer, firstBinding, bindingCount, _pBuffers_arr, pOffsets); else VFLVkLogMissing("vkCmdBindVertexBuffers");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDraw(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t vertexCount; vfl_vk_r_bytes(r, &vertexCount, (uint32_t)sizeof(vertexCount));
    uint32_t instanceCount; vfl_vk_r_bytes(r, &instanceCount, (uint32_t)sizeof(instanceCount));
    uint32_t firstVertex; vfl_vk_r_bytes(r, &firstVertex, (uint32_t)sizeof(firstVertex));
    uint32_t firstInstance; vfl_vk_r_bytes(r, &firstInstance, (uint32_t)sizeof(firstInstance));
    void *_fn = VFLVkGenLookup("vkCmdDraw");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDraw: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDraw: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, uint32_t, uint32_t))_fn)(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance); else VFLVkLogMissing("vkCmdDraw");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndexed(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t indexCount; vfl_vk_r_bytes(r, &indexCount, (uint32_t)sizeof(indexCount));
    uint32_t instanceCount; vfl_vk_r_bytes(r, &instanceCount, (uint32_t)sizeof(instanceCount));
    uint32_t firstIndex; vfl_vk_r_bytes(r, &firstIndex, (uint32_t)sizeof(firstIndex));
    int32_t vertexOffset; vfl_vk_r_bytes(r, &vertexOffset, (uint32_t)sizeof(vertexOffset));
    uint32_t firstInstance; vfl_vk_r_bytes(r, &firstInstance, (uint32_t)sizeof(firstInstance));
    void *_fn = VFLVkGenLookup("vkCmdDrawIndexed");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexed: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexed: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, uint32_t, int32_t, uint32_t))_fn)(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance); else VFLVkLogMissing("vkCmdDrawIndexed");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawMultiEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t drawCount; vfl_vk_r_bytes(r, &drawCount, (uint32_t)sizeof(drawCount));
    uint32_t _pVertexInfo_n; vfl_vk_r_u32(r, &_pVertexInfo_n);
    if (_pVertexInfo_n > 4096) _pVertexInfo_n = 0;   /* 容量上限保护 */
    VkMultiDrawInfoEXT *pVertexInfo = NULL;
    if (_pVertexInfo_n) { pVertexInfo = calloc(_pVertexInfo_n, sizeof(VkMultiDrawInfoEXT)); for (uint32_t _i = 0; _i < _pVertexInfo_n; ++_i) vfl_vk_unpack_VkMultiDrawInfoEXT(r, &pVertexInfo[_i]); }
    uint32_t instanceCount; vfl_vk_r_bytes(r, &instanceCount, (uint32_t)sizeof(instanceCount));
    uint32_t firstInstance; vfl_vk_r_bytes(r, &firstInstance, (uint32_t)sizeof(firstInstance));
    uint32_t stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    void *_fn = VFLVkGenLookup("vkCmdDrawMultiEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMultiEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMultiEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkMultiDrawInfoEXT*, uint32_t, uint32_t, uint32_t))_fn)(commandBuffer, drawCount, pVertexInfo, instanceCount, firstInstance, stride); else VFLVkLogMissing("vkCmdDrawMultiEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawMultiIndexedEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t drawCount; vfl_vk_r_bytes(r, &drawCount, (uint32_t)sizeof(drawCount));
    uint32_t _pIndexInfo_n; vfl_vk_r_u32(r, &_pIndexInfo_n);
    if (_pIndexInfo_n > 4096) _pIndexInfo_n = 0;   /* 容量上限保护 */
    VkMultiDrawIndexedInfoEXT *pIndexInfo = NULL;
    if (_pIndexInfo_n) { pIndexInfo = calloc(_pIndexInfo_n, sizeof(VkMultiDrawIndexedInfoEXT)); for (uint32_t _i = 0; _i < _pIndexInfo_n; ++_i) vfl_vk_unpack_VkMultiDrawIndexedInfoEXT(r, &pIndexInfo[_i]); }
    uint32_t instanceCount; vfl_vk_r_bytes(r, &instanceCount, (uint32_t)sizeof(instanceCount));
    uint32_t firstInstance; vfl_vk_r_bytes(r, &firstInstance, (uint32_t)sizeof(firstInstance));
    uint32_t stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    int32_t _pVertexOffset_v; vfl_vk_r_bytes(r, &_pVertexOffset_v, (uint32_t)sizeof(_pVertexOffset_v));
    int32_t *pVertexOffset = &_pVertexOffset_v;
    void *_fn = VFLVkGenLookup("vkCmdDrawMultiIndexedEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMultiIndexedEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMultiIndexedEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkMultiDrawIndexedInfoEXT*, uint32_t, uint32_t, uint32_t, const int32_t*))_fn)(commandBuffer, drawCount, pIndexInfo, instanceCount, firstInstance, stride, pVertexOffset); else VFLVkLogMissing("vkCmdDrawMultiIndexedEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndirect(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    uint32_t drawCount; vfl_vk_r_bytes(r, &drawCount, (uint32_t)sizeof(drawCount));
    uint32_t stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    void *_fn = VFLVkGenLookup("vkCmdDrawIndirect");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirect: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirect: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirect: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirect: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, uint32_t, uint32_t))_fn)(commandBuffer, buffer, offset, drawCount, stride); else VFLVkLogMissing("vkCmdDrawIndirect");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndexedIndirect(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    uint32_t drawCount; vfl_vk_r_bytes(r, &drawCount, (uint32_t)sizeof(drawCount));
    uint32_t stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    void *_fn = VFLVkGenLookup("vkCmdDrawIndexedIndirect");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirect: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirect: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirect: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirect: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, uint32_t, uint32_t))_fn)(commandBuffer, buffer, offset, drawCount, stride); else VFLVkLogMissing("vkCmdDrawIndexedIndirect");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDispatch(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t groupCountX; vfl_vk_r_bytes(r, &groupCountX, (uint32_t)sizeof(groupCountX));
    uint32_t groupCountY; vfl_vk_r_bytes(r, &groupCountY, (uint32_t)sizeof(groupCountY));
    uint32_t groupCountZ; vfl_vk_r_bytes(r, &groupCountZ, (uint32_t)sizeof(groupCountZ));
    void *_fn = VFLVkGenLookup("vkCmdDispatch");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatch: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatch: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, uint32_t))_fn)(commandBuffer, groupCountX, groupCountY, groupCountZ); else VFLVkLogMissing("vkCmdDispatch");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDispatchIndirect(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    void *_fn = VFLVkGenLookup("vkCmdDispatchIndirect");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchIndirect: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchIndirect: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchIndirect: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchIndirect: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize))_fn)(commandBuffer, buffer, offset); else VFLVkLogMissing("vkCmdDispatchIndirect");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _srcBuffer_id; vfl_vk_r_u64(r, &_srcBuffer_id);
    VkBuffer srcBuffer = (VkBuffer)VFLVkMirrorGet(_srcBuffer_id);
    uint64_t _dstBuffer_id; vfl_vk_r_u64(r, &_dstBuffer_id);
    VkBuffer dstBuffer = (VkBuffer)VFLVkMirrorGet(_dstBuffer_id);
    uint32_t regionCount; vfl_vk_r_bytes(r, &regionCount, (uint32_t)sizeof(regionCount));
    uint32_t _pRegions_n; vfl_vk_r_u32(r, &_pRegions_n);
    if (_pRegions_n > 4096) _pRegions_n = 0;   /* 容量上限保护 */
    VkBufferCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkBufferCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkBufferCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyBuffer");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBuffer: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBuffer: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _srcBuffer_id && !srcBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBuffer: handle mirror miss (srcBuffer=%llu)", (unsigned long long)_srcBuffer_id); _fn = NULL; }
    if (_fn && _dstBuffer_id && !dstBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBuffer: handle mirror miss (dstBuffer=%llu)", (unsigned long long)_dstBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkBuffer, uint32_t, const VkBufferCopy*))_fn)(commandBuffer, srcBuffer, dstBuffer, regionCount, pRegions); else VFLVkLogMissing("vkCmdCopyBuffer");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyImage(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _srcImage_id; vfl_vk_r_u64(r, &_srcImage_id);
    VkImage srcImage = (VkImage)VFLVkMirrorGet(_srcImage_id);
    VkImageLayout srcImageLayout; vfl_vk_r_bytes(r, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    uint64_t _dstImage_id; vfl_vk_r_u64(r, &_dstImage_id);
    VkImage dstImage = (VkImage)VFLVkMirrorGet(_dstImage_id);
    VkImageLayout dstImageLayout; vfl_vk_r_bytes(r, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    uint32_t regionCount; vfl_vk_r_bytes(r, &regionCount, (uint32_t)sizeof(regionCount));
    uint32_t _pRegions_n; vfl_vk_r_u32(r, &_pRegions_n);
    if (_pRegions_n > 4096) _pRegions_n = 0;   /* 容量上限保护 */
    VkImageCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkImageCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkImageCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyImage");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImage: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImage: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _srcImage_id && !srcImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImage: handle mirror miss (srcImage=%llu)", (unsigned long long)_srcImage_id); _fn = NULL; }
    if (_fn && _dstImage_id && !dstImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImage: handle mirror miss (dstImage=%llu)", (unsigned long long)_dstImage_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImage, VkImageLayout, VkImage, VkImageLayout, uint32_t, const VkImageCopy*))_fn)(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions); else VFLVkLogMissing("vkCmdCopyImage");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBlitImage(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _srcImage_id; vfl_vk_r_u64(r, &_srcImage_id);
    VkImage srcImage = (VkImage)VFLVkMirrorGet(_srcImage_id);
    VkImageLayout srcImageLayout; vfl_vk_r_bytes(r, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    uint64_t _dstImage_id; vfl_vk_r_u64(r, &_dstImage_id);
    VkImage dstImage = (VkImage)VFLVkMirrorGet(_dstImage_id);
    VkImageLayout dstImageLayout; vfl_vk_r_bytes(r, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    uint32_t regionCount; vfl_vk_r_bytes(r, &regionCount, (uint32_t)sizeof(regionCount));
    uint32_t _pRegions_n; vfl_vk_r_u32(r, &_pRegions_n);
    if (_pRegions_n > 4096) _pRegions_n = 0;   /* 容量上限保护 */
    VkImageBlit *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkImageBlit)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkImageBlit(r, &pRegions[_i]); }
    VkFilter filter; vfl_vk_r_bytes(r, &filter, (uint32_t)sizeof(filter));
    void *_fn = VFLVkGenLookup("vkCmdBlitImage");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBlitImage: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBlitImage: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _srcImage_id && !srcImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBlitImage: handle mirror miss (srcImage=%llu)", (unsigned long long)_srcImage_id); _fn = NULL; }
    if (_fn && _dstImage_id && !dstImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBlitImage: handle mirror miss (dstImage=%llu)", (unsigned long long)_dstImage_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImage, VkImageLayout, VkImage, VkImageLayout, uint32_t, const VkImageBlit*, VkFilter))_fn)(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions, filter); else VFLVkLogMissing("vkCmdBlitImage");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyBufferToImage(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _srcBuffer_id; vfl_vk_r_u64(r, &_srcBuffer_id);
    VkBuffer srcBuffer = (VkBuffer)VFLVkMirrorGet(_srcBuffer_id);
    uint64_t _dstImage_id; vfl_vk_r_u64(r, &_dstImage_id);
    VkImage dstImage = (VkImage)VFLVkMirrorGet(_dstImage_id);
    VkImageLayout dstImageLayout; vfl_vk_r_bytes(r, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    uint32_t regionCount; vfl_vk_r_bytes(r, &regionCount, (uint32_t)sizeof(regionCount));
    uint32_t _pRegions_n; vfl_vk_r_u32(r, &_pRegions_n);
    if (_pRegions_n > 4096) _pRegions_n = 0;   /* 容量上限保护 */
    VkBufferImageCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkBufferImageCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkBufferImageCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyBufferToImage");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBufferToImage: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBufferToImage: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _srcBuffer_id && !srcBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBufferToImage: handle mirror miss (srcBuffer=%llu)", (unsigned long long)_srcBuffer_id); _fn = NULL; }
    if (_fn && _dstImage_id && !dstImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBufferToImage: handle mirror miss (dstImage=%llu)", (unsigned long long)_dstImage_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkImage, VkImageLayout, uint32_t, const VkBufferImageCopy*))_fn)(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions); else VFLVkLogMissing("vkCmdCopyBufferToImage");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyImageToBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _srcImage_id; vfl_vk_r_u64(r, &_srcImage_id);
    VkImage srcImage = (VkImage)VFLVkMirrorGet(_srcImage_id);
    VkImageLayout srcImageLayout; vfl_vk_r_bytes(r, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    uint64_t _dstBuffer_id; vfl_vk_r_u64(r, &_dstBuffer_id);
    VkBuffer dstBuffer = (VkBuffer)VFLVkMirrorGet(_dstBuffer_id);
    uint32_t regionCount; vfl_vk_r_bytes(r, &regionCount, (uint32_t)sizeof(regionCount));
    uint32_t _pRegions_n; vfl_vk_r_u32(r, &_pRegions_n);
    if (_pRegions_n > 4096) _pRegions_n = 0;   /* 容量上限保护 */
    VkBufferImageCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkBufferImageCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkBufferImageCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyImageToBuffer");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToBuffer: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToBuffer: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _srcImage_id && !srcImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToBuffer: handle mirror miss (srcImage=%llu)", (unsigned long long)_srcImage_id); _fn = NULL; }
    if (_fn && _dstBuffer_id && !dstBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToBuffer: handle mirror miss (dstBuffer=%llu)", (unsigned long long)_dstBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImage, VkImageLayout, VkBuffer, uint32_t, const VkBufferImageCopy*))_fn)(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions); else VFLVkLogMissing("vkCmdCopyImageToBuffer");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyMemoryIndirectKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyMemoryIndirectInfo_present; vfl_vk_r_u32(r, &_pCopyMemoryIndirectInfo_present);
    VkCopyMemoryIndirectInfoKHR pCopyMemoryIndirectInfo; memset(&pCopyMemoryIndirectInfo, 0, sizeof(pCopyMemoryIndirectInfo));
    if (_pCopyMemoryIndirectInfo_present) vfl_vk_unpack_VkCopyMemoryIndirectInfoKHR(r, &pCopyMemoryIndirectInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyMemoryIndirectKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryIndirectKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryIndirectKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyMemoryIndirectInfoKHR*))_fn)(commandBuffer, &pCopyMemoryIndirectInfo); else VFLVkLogMissing("vkCmdCopyMemoryIndirectKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyMemoryToImageIndirectKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyMemoryToImageIndirectInfo_present; vfl_vk_r_u32(r, &_pCopyMemoryToImageIndirectInfo_present);
    VkCopyMemoryToImageIndirectInfoKHR pCopyMemoryToImageIndirectInfo; memset(&pCopyMemoryToImageIndirectInfo, 0, sizeof(pCopyMemoryToImageIndirectInfo));
    if (_pCopyMemoryToImageIndirectInfo_present) vfl_vk_unpack_VkCopyMemoryToImageIndirectInfoKHR(r, &pCopyMemoryToImageIndirectInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyMemoryToImageIndirectKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryToImageIndirectKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryToImageIndirectKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyMemoryToImageIndirectInfoKHR*))_fn)(commandBuffer, &pCopyMemoryToImageIndirectInfo); else VFLVkLogMissing("vkCmdCopyMemoryToImageIndirectKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdUpdateBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _dstBuffer_id; vfl_vk_r_u64(r, &_dstBuffer_id);
    VkBuffer dstBuffer = (VkBuffer)VFLVkMirrorGet(_dstBuffer_id);
    VkDeviceSize dstOffset; vfl_vk_r_bytes(r, &dstOffset, (uint32_t)sizeof(dstOffset));
    VkDeviceSize dataSize; vfl_vk_r_bytes(r, &dataSize, (uint32_t)sizeof(dataSize));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkCmdUpdateBuffer");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdUpdateBuffer: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdUpdateBuffer: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _dstBuffer_id && !dstBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdUpdateBuffer: handle mirror miss (dstBuffer=%llu)", (unsigned long long)_dstBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, VkDeviceSize, const void*))_fn)(commandBuffer, dstBuffer, dstOffset, dataSize, pData); else VFLVkLogMissing("vkCmdUpdateBuffer");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdFillBuffer(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _dstBuffer_id; vfl_vk_r_u64(r, &_dstBuffer_id);
    VkBuffer dstBuffer = (VkBuffer)VFLVkMirrorGet(_dstBuffer_id);
    VkDeviceSize dstOffset; vfl_vk_r_bytes(r, &dstOffset, (uint32_t)sizeof(dstOffset));
    VkDeviceSize size; vfl_vk_r_bytes(r, &size, (uint32_t)sizeof(size));
    uint32_t data; vfl_vk_r_bytes(r, &data, (uint32_t)sizeof(data));
    void *_fn = VFLVkGenLookup("vkCmdFillBuffer");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdFillBuffer: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdFillBuffer: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _dstBuffer_id && !dstBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdFillBuffer: handle mirror miss (dstBuffer=%llu)", (unsigned long long)_dstBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, VkDeviceSize, uint32_t))_fn)(commandBuffer, dstBuffer, dstOffset, size, data); else VFLVkLogMissing("vkCmdFillBuffer");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdClearDepthStencilImage(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _image_id; vfl_vk_r_u64(r, &_image_id);
    VkImage image = (VkImage)VFLVkMirrorGet(_image_id);
    VkImageLayout imageLayout; vfl_vk_r_bytes(r, &imageLayout, (uint32_t)sizeof(imageLayout));
    uint32_t _pDepthStencil_present; vfl_vk_r_u32(r, &_pDepthStencil_present);
    VkClearDepthStencilValue pDepthStencil; memset(&pDepthStencil, 0, sizeof(pDepthStencil));
    if (_pDepthStencil_present) vfl_vk_unpack_VkClearDepthStencilValue(r, &pDepthStencil);
    uint32_t rangeCount; vfl_vk_r_bytes(r, &rangeCount, (uint32_t)sizeof(rangeCount));
    uint32_t _pRanges_n; vfl_vk_r_u32(r, &_pRanges_n);
    if (_pRanges_n > 4096) _pRanges_n = 0;   /* 容量上限保护 */
    VkImageSubresourceRange *pRanges = NULL;
    if (_pRanges_n) { pRanges = calloc(_pRanges_n, sizeof(VkImageSubresourceRange)); for (uint32_t _i = 0; _i < _pRanges_n; ++_i) vfl_vk_unpack_VkImageSubresourceRange(r, &pRanges[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdClearDepthStencilImage");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdClearDepthStencilImage: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdClearDepthStencilImage: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_image_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdClearDepthStencilImage: null handle (image)"); _fn = NULL; }
    if (_fn && _image_id && !image) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdClearDepthStencilImage: handle mirror miss (image=%llu)", (unsigned long long)_image_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImage, VkImageLayout, const VkClearDepthStencilValue*, uint32_t, const VkImageSubresourceRange*))_fn)(commandBuffer, image, imageLayout, &pDepthStencil, rangeCount, pRanges); else VFLVkLogMissing("vkCmdClearDepthStencilImage");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdClearAttachments(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t attachmentCount; vfl_vk_r_bytes(r, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    uint32_t _pAttachments_n; vfl_vk_r_u32(r, &_pAttachments_n);
    if (_pAttachments_n > 4096) _pAttachments_n = 0;   /* 容量上限保护 */
    VkClearAttachment *pAttachments = NULL;
    if (_pAttachments_n) { pAttachments = calloc(_pAttachments_n, sizeof(VkClearAttachment)); for (uint32_t _i = 0; _i < _pAttachments_n; ++_i) vfl_vk_unpack_VkClearAttachment(r, &pAttachments[_i]); }
    uint32_t rectCount; vfl_vk_r_bytes(r, &rectCount, (uint32_t)sizeof(rectCount));
    uint32_t _pRects_n; vfl_vk_r_u32(r, &_pRects_n);
    if (_pRects_n > 4096) _pRects_n = 0;   /* 容量上限保护 */
    VkClearRect *pRects = NULL;
    if (_pRects_n) { pRects = calloc(_pRects_n, sizeof(VkClearRect)); for (uint32_t _i = 0; _i < _pRects_n; ++_i) vfl_vk_unpack_VkClearRect(r, &pRects[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdClearAttachments");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdClearAttachments: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdClearAttachments: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkClearAttachment*, uint32_t, const VkClearRect*))_fn)(commandBuffer, attachmentCount, pAttachments, rectCount, pRects); else VFLVkLogMissing("vkCmdClearAttachments");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdResolveImage(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _srcImage_id; vfl_vk_r_u64(r, &_srcImage_id);
    VkImage srcImage = (VkImage)VFLVkMirrorGet(_srcImage_id);
    VkImageLayout srcImageLayout; vfl_vk_r_bytes(r, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    uint64_t _dstImage_id; vfl_vk_r_u64(r, &_dstImage_id);
    VkImage dstImage = (VkImage)VFLVkMirrorGet(_dstImage_id);
    VkImageLayout dstImageLayout; vfl_vk_r_bytes(r, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    uint32_t regionCount; vfl_vk_r_bytes(r, &regionCount, (uint32_t)sizeof(regionCount));
    uint32_t _pRegions_n; vfl_vk_r_u32(r, &_pRegions_n);
    if (_pRegions_n > 4096) _pRegions_n = 0;   /* 容量上限保护 */
    VkImageResolve *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkImageResolve)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkImageResolve(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdResolveImage");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResolveImage: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResolveImage: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _srcImage_id && !srcImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResolveImage: handle mirror miss (srcImage=%llu)", (unsigned long long)_srcImage_id); _fn = NULL; }
    if (_fn && _dstImage_id && !dstImage) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResolveImage: handle mirror miss (dstImage=%llu)", (unsigned long long)_dstImage_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImage, VkImageLayout, VkImage, VkImageLayout, uint32_t, const VkImageResolve*))_fn)(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions); else VFLVkLogMissing("vkCmdResolveImage");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetEvent(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    VkPipelineStageFlags stageMask; vfl_vk_r_bytes(r, &stageMask, (uint32_t)sizeof(stageMask));
    void *_fn = VFLVkGenLookup("vkCmdSetEvent");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetEvent: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetEvent: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetEvent: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkEvent, VkPipelineStageFlags))_fn)(commandBuffer, event, stageMask); else VFLVkLogMissing("vkCmdSetEvent");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdResetEvent(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    VkPipelineStageFlags stageMask; vfl_vk_r_bytes(r, &stageMask, (uint32_t)sizeof(stageMask));
    void *_fn = VFLVkGenLookup("vkCmdResetEvent");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetEvent: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetEvent: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetEvent: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkEvent, VkPipelineStageFlags))_fn)(commandBuffer, event, stageMask); else VFLVkLogMissing("vkCmdResetEvent");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdWaitEvents(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t eventCount; vfl_vk_r_bytes(r, &eventCount, (uint32_t)sizeof(eventCount));
    uint32_t _pEvents_n; vfl_vk_r_u32(r, &_pEvents_n);
    uint64_t _pEvents_ids[1024]; VkEvent _pEvents_arr[1024];
    if (_pEvents_n > 1024) _pEvents_n = 1024;
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) { vfl_vk_r_u64(r, &_pEvents_ids[_i]); _pEvents_arr[_i] = (VkEvent)VFLVkMirrorGet(_pEvents_ids[_i]); }
    VkPipelineStageFlags srcStageMask; vfl_vk_r_bytes(r, &srcStageMask, (uint32_t)sizeof(srcStageMask));
    VkPipelineStageFlags dstStageMask; vfl_vk_r_bytes(r, &dstStageMask, (uint32_t)sizeof(dstStageMask));
    uint32_t memoryBarrierCount; vfl_vk_r_bytes(r, &memoryBarrierCount, (uint32_t)sizeof(memoryBarrierCount));
    uint32_t _pMemoryBarriers_n; vfl_vk_r_u32(r, &_pMemoryBarriers_n);
    if (_pMemoryBarriers_n > 4096) _pMemoryBarriers_n = 0;   /* 容量上限保护 */
    VkMemoryBarrier *pMemoryBarriers = NULL;
    if (_pMemoryBarriers_n) { pMemoryBarriers = calloc(_pMemoryBarriers_n, sizeof(VkMemoryBarrier)); for (uint32_t _i = 0; _i < _pMemoryBarriers_n; ++_i) vfl_vk_unpack_VkMemoryBarrier(r, &pMemoryBarriers[_i]); }
    uint32_t bufferMemoryBarrierCount; vfl_vk_r_bytes(r, &bufferMemoryBarrierCount, (uint32_t)sizeof(bufferMemoryBarrierCount));
    uint32_t _pBufferMemoryBarriers_n; vfl_vk_r_u32(r, &_pBufferMemoryBarriers_n);
    if (_pBufferMemoryBarriers_n > 4096) _pBufferMemoryBarriers_n = 0;   /* 容量上限保护 */
    VkBufferMemoryBarrier *pBufferMemoryBarriers = NULL;
    if (_pBufferMemoryBarriers_n) { pBufferMemoryBarriers = calloc(_pBufferMemoryBarriers_n, sizeof(VkBufferMemoryBarrier)); for (uint32_t _i = 0; _i < _pBufferMemoryBarriers_n; ++_i) vfl_vk_unpack_VkBufferMemoryBarrier(r, &pBufferMemoryBarriers[_i]); }
    uint32_t imageMemoryBarrierCount; vfl_vk_r_bytes(r, &imageMemoryBarrierCount, (uint32_t)sizeof(imageMemoryBarrierCount));
    uint32_t _pImageMemoryBarriers_n; vfl_vk_r_u32(r, &_pImageMemoryBarriers_n);
    if (_pImageMemoryBarriers_n > 4096) _pImageMemoryBarriers_n = 0;   /* 容量上限保护 */
    VkImageMemoryBarrier *pImageMemoryBarriers = NULL;
    if (_pImageMemoryBarriers_n) { pImageMemoryBarriers = calloc(_pImageMemoryBarriers_n, sizeof(VkImageMemoryBarrier)); for (uint32_t _i = 0; _i < _pImageMemoryBarriers_n; ++_i) vfl_vk_unpack_VkImageMemoryBarrier(r, &pImageMemoryBarriers[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdWaitEvents");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWaitEvents: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWaitEvents: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pEvents_n; ++_i) if (_pEvents_ids[_i] && !_pEvents_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWaitEvents: handle mirror miss (pEvents[%u]=%llu)", _i, (unsigned long long)_pEvents_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkEvent*, VkPipelineStageFlags, VkPipelineStageFlags, uint32_t, const VkMemoryBarrier*, uint32_t, const VkBufferMemoryBarrier*, uint32_t, const VkImageMemoryBarrier*))_fn)(commandBuffer, eventCount, _pEvents_arr, srcStageMask, dstStageMask, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers); else VFLVkLogMissing("vkCmdWaitEvents");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginQuery(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t query; vfl_vk_r_bytes(r, &query, (uint32_t)sizeof(query));
    VkQueryControlFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkCmdBeginQuery");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginQuery: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginQuery: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginQuery: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkQueryPool, uint32_t, VkQueryControlFlags))_fn)(commandBuffer, queryPool, query, flags); else VFLVkLogMissing("vkCmdBeginQuery");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndQuery(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t query; vfl_vk_r_bytes(r, &query, (uint32_t)sizeof(query));
    void *_fn = VFLVkGenLookup("vkCmdEndQuery");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndQuery: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndQuery: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndQuery: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkQueryPool, uint32_t))_fn)(commandBuffer, queryPool, query); else VFLVkLogMissing("vkCmdEndQuery");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginConditionalRenderingEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pConditionalRenderingBegin_present; vfl_vk_r_u32(r, &_pConditionalRenderingBegin_present);
    VkConditionalRenderingBeginInfoEXT pConditionalRenderingBegin; memset(&pConditionalRenderingBegin, 0, sizeof(pConditionalRenderingBegin));
    if (_pConditionalRenderingBegin_present) vfl_vk_unpack_VkConditionalRenderingBeginInfoEXT(r, &pConditionalRenderingBegin);
    void *_fn = VFLVkGenLookup("vkCmdBeginConditionalRenderingEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginConditionalRenderingEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginConditionalRenderingEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkConditionalRenderingBeginInfoEXT*))_fn)(commandBuffer, &pConditionalRenderingBegin); else VFLVkLogMissing("vkCmdBeginConditionalRenderingEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndConditionalRenderingEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    void *_fn = VFLVkGenLookup("vkCmdEndConditionalRenderingEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndConditionalRenderingEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndConditionalRenderingEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer))_fn)(commandBuffer); else VFLVkLogMissing("vkCmdEndConditionalRenderingEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdResetQueryPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t firstQuery; vfl_vk_r_bytes(r, &firstQuery, (uint32_t)sizeof(firstQuery));
    uint32_t queryCount; vfl_vk_r_bytes(r, &queryCount, (uint32_t)sizeof(queryCount));
    void *_fn = VFLVkGenLookup("vkCmdResetQueryPool");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetQueryPool: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetQueryPool: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetQueryPool: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkQueryPool, uint32_t, uint32_t))_fn)(commandBuffer, queryPool, firstQuery, queryCount); else VFLVkLogMissing("vkCmdResetQueryPool");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdWriteTimestamp(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPipelineStageFlagBits pipelineStage; vfl_vk_r_bytes(r, &pipelineStage, (uint32_t)sizeof(pipelineStage));
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t query; vfl_vk_r_bytes(r, &query, (uint32_t)sizeof(query));
    void *_fn = VFLVkGenLookup("vkCmdWriteTimestamp");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteTimestamp: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteTimestamp: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteTimestamp: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineStageFlagBits, VkQueryPool, uint32_t))_fn)(commandBuffer, pipelineStage, queryPool, query); else VFLVkLogMissing("vkCmdWriteTimestamp");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyQueryPoolResults(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t firstQuery; vfl_vk_r_bytes(r, &firstQuery, (uint32_t)sizeof(firstQuery));
    uint32_t queryCount; vfl_vk_r_bytes(r, &queryCount, (uint32_t)sizeof(queryCount));
    uint64_t _dstBuffer_id; vfl_vk_r_u64(r, &_dstBuffer_id);
    VkBuffer dstBuffer = (VkBuffer)VFLVkMirrorGet(_dstBuffer_id);
    VkDeviceSize dstOffset; vfl_vk_r_bytes(r, &dstOffset, (uint32_t)sizeof(dstOffset));
    VkDeviceSize stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    VkQueryResultFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkCmdCopyQueryPoolResults");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyQueryPoolResults: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyQueryPoolResults: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyQueryPoolResults: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    if (_fn && _dstBuffer_id && !dstBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyQueryPoolResults: handle mirror miss (dstBuffer=%llu)", (unsigned long long)_dstBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkQueryPool, uint32_t, uint32_t, VkBuffer, VkDeviceSize, VkDeviceSize, VkQueryResultFlags))_fn)(commandBuffer, queryPool, firstQuery, queryCount, dstBuffer, dstOffset, stride, flags); else VFLVkLogMissing("vkCmdCopyQueryPoolResults");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdPushConstants(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkPipelineLayout layout = (VkPipelineLayout)VFLVkMirrorGet(_layout_id);
    VkShaderStageFlags stageFlags; vfl_vk_r_bytes(r, &stageFlags, (uint32_t)sizeof(stageFlags));
    uint32_t offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    uint32_t size; vfl_vk_r_bytes(r, &size, (uint32_t)sizeof(size));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pValues = NULL;
    void *_fn = VFLVkGenLookup("vkCmdPushConstants");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushConstants: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushConstants: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushConstants: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineLayout, VkShaderStageFlags, uint32_t, uint32_t, const void*))_fn)(commandBuffer, layout, stageFlags, offset, size, pValues); else VFLVkLogMissing("vkCmdPushConstants");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginRenderPass(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pRenderPassBegin_present; vfl_vk_r_u32(r, &_pRenderPassBegin_present);
    VkRenderPassBeginInfo pRenderPassBegin; memset(&pRenderPassBegin, 0, sizeof(pRenderPassBegin));
    if (_pRenderPassBegin_present) vfl_vk_unpack_VkRenderPassBeginInfo(r, &pRenderPassBegin);
    VkSubpassContents contents; vfl_vk_r_bytes(r, &contents, (uint32_t)sizeof(contents));
    void *_fn = VFLVkGenLookup("vkCmdBeginRenderPass");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginRenderPass: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginRenderPass: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderPassBeginInfo*, VkSubpassContents))_fn)(commandBuffer, &pRenderPassBegin, contents); else VFLVkLogMissing("vkCmdBeginRenderPass");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdNextSubpass(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkSubpassContents contents; vfl_vk_r_bytes(r, &contents, (uint32_t)sizeof(contents));
    void *_fn = VFLVkGenLookup("vkCmdNextSubpass");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdNextSubpass: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdNextSubpass: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkSubpassContents))_fn)(commandBuffer, contents); else VFLVkLogMissing("vkCmdNextSubpass");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndRenderPass(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    void *_fn = VFLVkGenLookup("vkCmdEndRenderPass");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRenderPass: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRenderPass: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer))_fn)(commandBuffer); else VFLVkLogMissing("vkCmdEndRenderPass");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdExecuteCommands(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t commandBufferCount; vfl_vk_r_bytes(r, &commandBufferCount, (uint32_t)sizeof(commandBufferCount));
    uint32_t _pCommandBuffers_n; vfl_vk_r_u32(r, &_pCommandBuffers_n);
    uint64_t _pCommandBuffers_ids[1024]; VkCommandBuffer _pCommandBuffers_arr[1024];
    if (_pCommandBuffers_n > 1024) _pCommandBuffers_n = 1024;
    for (uint32_t _i = 0; _i < _pCommandBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pCommandBuffers_ids[_i]); _pCommandBuffers_arr[_i] = (VkCommandBuffer)VFLVkMirrorGet(_pCommandBuffers_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdExecuteCommands");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdExecuteCommands: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdExecuteCommands: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pCommandBuffers_n; ++_i) if (_pCommandBuffers_ids[_i] && !_pCommandBuffers_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdExecuteCommands: handle mirror miss (pCommandBuffers[%u]=%llu)", _i, (unsigned long long)_pCommandBuffers_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkCommandBuffer*))_fn)(commandBuffer, commandBufferCount, _pCommandBuffers_arr); else VFLVkLogMissing("vkCmdExecuteCommands");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceDisplayPropertiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkDisplayPropertiesKHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkDisplayPropertiesKHR));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceDisplayPropertiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceDisplayPropertiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkDisplayPropertiesKHR*))_fn)(physicalDevice, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceDisplayPropertiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceDisplayPropertiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkDisplayPropertiesKHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceDisplayPlanePropertiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkDisplayPlanePropertiesKHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkDisplayPlanePropertiesKHR));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceDisplayPlanePropertiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceDisplayPlanePropertiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkDisplayPlanePropertiesKHR*))_fn)(physicalDevice, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceDisplayPlanePropertiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceDisplayPlanePropertiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkDisplayPlanePropertiesKHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkGetDisplayPlaneSupportedDisplaysKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t planeIndex; vfl_vk_r_bytes(r, &planeIndex, (uint32_t)sizeof(planeIndex));
    uint32_t _pDisplayCount_v; vfl_vk_r_bytes(r, &_pDisplayCount_v, (uint32_t)sizeof(_pDisplayCount_v));
    uint32_t *pDisplayCount = &_pDisplayCount_v;
    uint32_t _pDisplays_n; vfl_vk_r_u32(r, &_pDisplays_n);
    uint64_t _pDisplays_ids[1024]; VkDisplayKHR _pDisplays_arr[1024];
    if (_pDisplays_n > 1024) _pDisplays_n = 1024;
    for (uint32_t _i = 0; _i < _pDisplays_n; ++_i) { vfl_vk_r_u64(r, &_pDisplays_ids[_i]); _pDisplays_arr[_i] = (VkDisplayKHR)VFLVkMirrorGet(_pDisplays_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkGetDisplayPlaneSupportedDisplaysKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayPlaneSupportedDisplaysKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t, uint32_t*, VkDisplayKHR*))_fn)(physicalDevice, planeIndex, pDisplayCount, _pDisplays_arr); else VFLVkLogMissing("vkGetDisplayPlaneSupportedDisplaysKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDisplayPlaneSupportedDisplaysKHR", (int)_ret);
    if ((int)_ret >= 0) for (uint32_t _i = 0; _i < _pDisplays_n; ++_i) VFLVkMirrorPut(_pDisplays_ids[_i], (uint64_t)_pDisplays_arr[_i]);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pDisplayCount) vfl_vk_w_bytes(w, pDisplayCount, (uint32_t)sizeof(*pDisplayCount));
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkGetDisplayModePropertiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint64_t _display_id; vfl_vk_r_u64(r, &_display_id);
    VkDisplayKHR display = (VkDisplayKHR)VFLVkMirrorGet(_display_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkDisplayModePropertiesKHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkDisplayModePropertiesKHR));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetDisplayModePropertiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayModePropertiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    if (_fn && _display_id && !display) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayModePropertiesKHR: handle mirror miss (display=%llu)", (unsigned long long)_display_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, VkDisplayKHR, uint32_t*, VkDisplayModePropertiesKHR*))_fn)(physicalDevice, display, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetDisplayModePropertiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDisplayModePropertiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkDisplayModePropertiesKHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkCreateDisplayModeKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint64_t _display_id; vfl_vk_r_u64(r, &_display_id);
    VkDisplayKHR display = (VkDisplayKHR)VFLVkMirrorGet(_display_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkDisplayModeCreateInfoKHR pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkDisplayModeCreateInfoKHR(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pMode_id = 0; vfl_vk_r_u64(r, &_pMode_id);
    VkDisplayModeKHR pMode = (VkDisplayModeKHR)0;
    void *_fn = VFLVkGenLookup("vkCreateDisplayModeKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDisplayModeKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    if (_fn && _display_id && !display) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDisplayModeKHR: handle mirror miss (display=%llu)", (unsigned long long)_display_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, VkDisplayKHR, const VkDisplayModeCreateInfoKHR*, const VkAllocationCallbacks*, VkDisplayModeKHR*))_fn)(physicalDevice, display, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pMode); else VFLVkLogMissing("vkCreateDisplayModeKHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDisplayModeKHR", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pMode_id, (uint64_t)pMode);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkGetDisplayPlaneCapabilitiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint64_t _mode_id; vfl_vk_r_u64(r, &_mode_id);
    VkDisplayModeKHR mode = (VkDisplayModeKHR)VFLVkMirrorGet(_mode_id);
    uint32_t planeIndex; vfl_vk_r_bytes(r, &planeIndex, (uint32_t)sizeof(planeIndex));
    uint32_t _pCapabilities_present; vfl_vk_r_u32(r, &_pCapabilities_present);
    VkDisplayPlaneCapabilitiesKHR pCapabilities; memset(&pCapabilities, 0, sizeof(pCapabilities));
    if (_pCapabilities_present) vfl_vk_unpack_VkDisplayPlaneCapabilitiesKHR(r, &pCapabilities);
    void *_fn = VFLVkGenLookup("vkGetDisplayPlaneCapabilitiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayPlaneCapabilitiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    if (_fn && _mode_id && !mode) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayPlaneCapabilitiesKHR: handle mirror miss (mode=%llu)", (unsigned long long)_mode_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, VkDisplayModeKHR, uint32_t, VkDisplayPlaneCapabilitiesKHR*))_fn)(physicalDevice, mode, planeIndex, &pCapabilities); else VFLVkLogMissing("vkGetDisplayPlaneCapabilitiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDisplayPlaneCapabilitiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkDisplayPlaneCapabilitiesKHR(w, &pCapabilities);
}
static void vfl_vk_disp_vkCreateDisplayPlaneSurfaceKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _instance_id; vfl_vk_r_u64(r, &_instance_id);
    VkInstance instance = (VkInstance)VFLVkMirrorGet(_instance_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkDisplaySurfaceCreateInfoKHR pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkDisplaySurfaceCreateInfoKHR(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pSurface_id = 0; vfl_vk_r_u64(r, &_pSurface_id);
    VkSurfaceKHR pSurface = (VkSurfaceKHR)0;
    void *_fn = VFLVkGenLookup("vkCreateDisplayPlaneSurfaceKHR");
    if (_fn && _instance_id && !instance) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDisplayPlaneSurfaceKHR: handle mirror miss (instance=%llu)", (unsigned long long)_instance_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkInstance, const VkDisplaySurfaceCreateInfoKHR*, const VkAllocationCallbacks*, VkSurfaceKHR*))_fn)(instance, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pSurface); else VFLVkLogMissing("vkCreateDisplayPlaneSurfaceKHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDisplayPlaneSurfaceKHR", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pSurface_id, (uint64_t)pSurface);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkCreateSharedSwapchainsKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t swapchainCount; vfl_vk_r_bytes(r, &swapchainCount, (uint32_t)sizeof(swapchainCount));
    uint32_t _pCreateInfos_n; vfl_vk_r_u32(r, &_pCreateInfos_n);
    if (_pCreateInfos_n > 4096) _pCreateInfos_n = 0;   /* 容量上限保护 */
    VkSwapchainCreateInfoKHR *pCreateInfos = NULL;
    if (_pCreateInfos_n) { pCreateInfos = calloc(_pCreateInfos_n, sizeof(VkSwapchainCreateInfoKHR)); for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) vfl_vk_unpack_VkSwapchainCreateInfoKHR(r, &pCreateInfos[_i]); }
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint32_t _pSwapchains_n; vfl_vk_r_u32(r, &_pSwapchains_n);
    uint64_t _pSwapchains_ids[1024]; VkSwapchainKHR _pSwapchains_arr[1024];
    if (_pSwapchains_n > 1024) _pSwapchains_n = 1024;
    for (uint32_t _i = 0; _i < _pSwapchains_n; ++_i) { vfl_vk_r_u64(r, &_pSwapchains_ids[_i]); _pSwapchains_arr[_i] = (VkSwapchainKHR)VFLVkMirrorGet(_pSwapchains_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCreateSharedSwapchainsKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSharedSwapchainsKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSharedSwapchainsKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkSwapchainCreateInfoKHR*, const VkAllocationCallbacks*, VkSwapchainKHR*))_fn)(device, swapchainCount, pCreateInfos, (_pAllocator_present ? &pAllocator : NULL), _pSwapchains_arr); else VFLVkLogMissing("vkCreateSharedSwapchainsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreateSharedSwapchainsKHR", (int)_ret);
    if ((int)_ret >= 0) for (uint32_t _i = 0; _i < _pSwapchains_n; ++_i) VFLVkMirrorPut(_pSwapchains_ids[_i], (uint64_t)_pSwapchains_arr[_i]);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkGetPhysicalDeviceWin32PresentationSupportKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t queueFamilyIndex; vfl_vk_r_bytes(r, &queueFamilyIndex, (uint32_t)sizeof(queueFamilyIndex));
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceWin32PresentationSupportKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceWin32PresentationSupportKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkBool32 _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkBool32(*)(VkPhysicalDevice, uint32_t))_fn)(physicalDevice, queueFamilyIndex); else VFLVkLogMissing("vkGetPhysicalDeviceWin32PresentationSupportKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceFeatures2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pFeatures_present; vfl_vk_r_u32(r, &_pFeatures_present);
    VkPhysicalDeviceFeatures2 pFeatures; memset(&pFeatures, 0, sizeof(pFeatures));
    if (_pFeatures_present) vfl_vk_unpack_VkPhysicalDeviceFeatures2(r, &pFeatures);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceFeatures2");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceFeatures2: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkPhysicalDeviceFeatures2*))_fn)(physicalDevice, &pFeatures); else VFLVkLogMissing("vkGetPhysicalDeviceFeatures2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPhysicalDeviceFeatures2(w, &pFeatures);
}
static void vfl_vk_disp_vkGetPhysicalDeviceProperties2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pProperties_present; vfl_vk_r_u32(r, &_pProperties_present);
    VkPhysicalDeviceProperties2 pProperties; memset(&pProperties, 0, sizeof(pProperties));
    if (_pProperties_present) vfl_vk_unpack_VkPhysicalDeviceProperties2(r, &pProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceProperties2");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceProperties2: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    void *_saved_pnext = pProperties.pNext;
    if (_fn) ((void(*)(VkPhysicalDevice, VkPhysicalDeviceProperties2*))_fn)(physicalDevice, &pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceProperties2");
    pProperties.pNext = _saved_pnext;
    VFLVkPatchDrmProps(pProperties.pNext);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPhysicalDeviceProperties2(w, &pProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceFormatProperties2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    VkFormat format; vfl_vk_r_bytes(r, &format, (uint32_t)sizeof(format));
    uint32_t _pFormatProperties_present; vfl_vk_r_u32(r, &_pFormatProperties_present);
    VkFormatProperties2 pFormatProperties; memset(&pFormatProperties, 0, sizeof(pFormatProperties));
    if (_pFormatProperties_present) vfl_vk_unpack_VkFormatProperties2(r, &pFormatProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceFormatProperties2");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceFormatProperties2: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkFormat, VkFormatProperties2*))_fn)(physicalDevice, format, &pFormatProperties); else VFLVkLogMissing("vkGetPhysicalDeviceFormatProperties2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkFormatProperties2(w, &pFormatProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceImageFormatProperties2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pImageFormatInfo_present; vfl_vk_r_u32(r, &_pImageFormatInfo_present);
    VkPhysicalDeviceImageFormatInfo2 pImageFormatInfo; memset(&pImageFormatInfo, 0, sizeof(pImageFormatInfo));
    if (_pImageFormatInfo_present) vfl_vk_unpack_VkPhysicalDeviceImageFormatInfo2(r, &pImageFormatInfo);
    uint32_t _pImageFormatProperties_present; vfl_vk_r_u32(r, &_pImageFormatProperties_present);
    VkImageFormatProperties2 pImageFormatProperties; memset(&pImageFormatProperties, 0, sizeof(pImageFormatProperties));
    if (_pImageFormatProperties_present) vfl_vk_unpack_VkImageFormatProperties2(r, &pImageFormatProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceImageFormatProperties2");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceImageFormatProperties2: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, const VkPhysicalDeviceImageFormatInfo2*, VkImageFormatProperties2*))_fn)(physicalDevice, &pImageFormatInfo, &pImageFormatProperties); else VFLVkLogMissing("vkGetPhysicalDeviceImageFormatProperties2");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceImageFormatProperties2", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkImageFormatProperties2(w, &pImageFormatProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceQueueFamilyProperties2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pQueueFamilyPropertyCount_v; vfl_vk_r_bytes(r, &_pQueueFamilyPropertyCount_v, (uint32_t)sizeof(_pQueueFamilyPropertyCount_v));
    uint32_t *pQueueFamilyPropertyCount = &_pQueueFamilyPropertyCount_v;
    uint32_t _pQueueFamilyProperties_n; vfl_vk_r_u32(r, &_pQueueFamilyProperties_n);
    if (_pQueueFamilyProperties_n > 4096) _pQueueFamilyProperties_n = 0;   /* 容量上限保护 */
    VkQueueFamilyProperties2 *pQueueFamilyProperties = NULL;
    if (_pQueueFamilyProperties_n) pQueueFamilyProperties = calloc(_pQueueFamilyProperties_n, sizeof(VkQueueFamilyProperties2));
    if (!pQueueFamilyProperties && pQueueFamilyPropertyCount) *pQueueFamilyPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceQueueFamilyProperties2");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceQueueFamilyProperties2: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, uint32_t*, VkQueueFamilyProperties2*))_fn)(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); else VFLVkLogMissing("vkGetPhysicalDeviceQueueFamilyProperties2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pQueueFamilyPropertyCount) vfl_vk_w_bytes(w, pQueueFamilyPropertyCount, (uint32_t)sizeof(*pQueueFamilyPropertyCount));
    { uint32_t _n = (uint32_t)((*pQueueFamilyPropertyCount)); if (_n > _pQueueFamilyProperties_n) _n = _pQueueFamilyProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkQueueFamilyProperties2(w, &pQueueFamilyProperties[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceMemoryProperties2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pMemoryProperties_present; vfl_vk_r_u32(r, &_pMemoryProperties_present);
    VkPhysicalDeviceMemoryProperties2 pMemoryProperties; memset(&pMemoryProperties, 0, sizeof(pMemoryProperties));
    if (_pMemoryProperties_present) vfl_vk_unpack_VkPhysicalDeviceMemoryProperties2(r, &pMemoryProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceMemoryProperties2");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceMemoryProperties2: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties2*))_fn)(physicalDevice, &pMemoryProperties); else VFLVkLogMissing("vkGetPhysicalDeviceMemoryProperties2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkPhysicalDeviceMemoryProperties2(w, &pMemoryProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceSparseImageFormatProperties2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pFormatInfo_present; vfl_vk_r_u32(r, &_pFormatInfo_present);
    VkPhysicalDeviceSparseImageFormatInfo2 pFormatInfo; memset(&pFormatInfo, 0, sizeof(pFormatInfo));
    if (_pFormatInfo_present) vfl_vk_unpack_VkPhysicalDeviceSparseImageFormatInfo2(r, &pFormatInfo);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkSparseImageFormatProperties2 *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkSparseImageFormatProperties2));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceSparseImageFormatProperties2");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceSparseImageFormatProperties2: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, const VkPhysicalDeviceSparseImageFormatInfo2*, uint32_t*, VkSparseImageFormatProperties2*))_fn)(physicalDevice, &pFormatInfo, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceSparseImageFormatProperties2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageFormatProperties2(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkCmdPushDescriptorSet(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPipelineBindPoint pipelineBindPoint; vfl_vk_r_bytes(r, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkPipelineLayout layout = (VkPipelineLayout)VFLVkMirrorGet(_layout_id);
    uint32_t set; vfl_vk_r_bytes(r, &set, (uint32_t)sizeof(set));
    uint32_t descriptorWriteCount; vfl_vk_r_bytes(r, &descriptorWriteCount, (uint32_t)sizeof(descriptorWriteCount));
    uint32_t _pDescriptorWrites_n; vfl_vk_r_u32(r, &_pDescriptorWrites_n);
    if (_pDescriptorWrites_n > 4096) _pDescriptorWrites_n = 0;   /* 容量上限保护 */
    VkWriteDescriptorSet *pDescriptorWrites = NULL;
    if (_pDescriptorWrites_n) { pDescriptorWrites = calloc(_pDescriptorWrites_n, sizeof(VkWriteDescriptorSet)); for (uint32_t _i = 0; _i < _pDescriptorWrites_n; ++_i) vfl_vk_unpack_VkWriteDescriptorSet(r, &pDescriptorWrites[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdPushDescriptorSet");
    if (_fn && pDescriptorWrites->pTexelBufferView) for (uint32_t _i = 0; _i < (uint32_t)(pDescriptorWrites->descriptorCount); ++_i) if (!pDescriptorWrites->pTexelBufferView[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSet: null handle in VkWriteDescriptorSet.pTexelBufferView[%u]", _i); _fn = NULL; break; }
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSet: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSet: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSet: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineBindPoint, VkPipelineLayout, uint32_t, uint32_t, const VkWriteDescriptorSet*))_fn)(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites); else VFLVkLogMissing("vkCmdPushDescriptorSet");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkTrimCommandPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _commandPool_id; vfl_vk_r_u64(r, &_commandPool_id);
    VkCommandPool commandPool = (VkCommandPool)VFLVkMirrorGet(_commandPool_id);
    VkCommandPoolTrimFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkTrimCommandPool");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkTrimCommandPool: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkTrimCommandPool: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _commandPool_id && !commandPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkTrimCommandPool: handle mirror miss (commandPool=%llu)", (unsigned long long)_commandPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkCommandPool, VkCommandPoolTrimFlags))_fn)(device, commandPool, flags); else VFLVkLogMissing("vkTrimCommandPool");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceExternalSemaphoreProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pExternalSemaphoreInfo_present; vfl_vk_r_u32(r, &_pExternalSemaphoreInfo_present);
    VkPhysicalDeviceExternalSemaphoreInfo pExternalSemaphoreInfo; memset(&pExternalSemaphoreInfo, 0, sizeof(pExternalSemaphoreInfo));
    if (_pExternalSemaphoreInfo_present) vfl_vk_unpack_VkPhysicalDeviceExternalSemaphoreInfo(r, &pExternalSemaphoreInfo);
    uint32_t _pExternalSemaphoreProperties_present; vfl_vk_r_u32(r, &_pExternalSemaphoreProperties_present);
    VkExternalSemaphoreProperties pExternalSemaphoreProperties; memset(&pExternalSemaphoreProperties, 0, sizeof(pExternalSemaphoreProperties));
    if (_pExternalSemaphoreProperties_present) vfl_vk_unpack_VkExternalSemaphoreProperties(r, &pExternalSemaphoreProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceExternalSemaphoreProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceExternalSemaphoreProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, const VkPhysicalDeviceExternalSemaphoreInfo*, VkExternalSemaphoreProperties*))_fn)(physicalDevice, &pExternalSemaphoreInfo, &pExternalSemaphoreProperties); else VFLVkLogMissing("vkGetPhysicalDeviceExternalSemaphoreProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkExternalSemaphoreProperties(w, &pExternalSemaphoreProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceExternalFenceProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pExternalFenceInfo_present; vfl_vk_r_u32(r, &_pExternalFenceInfo_present);
    VkPhysicalDeviceExternalFenceInfo pExternalFenceInfo; memset(&pExternalFenceInfo, 0, sizeof(pExternalFenceInfo));
    if (_pExternalFenceInfo_present) vfl_vk_unpack_VkPhysicalDeviceExternalFenceInfo(r, &pExternalFenceInfo);
    uint32_t _pExternalFenceProperties_present; vfl_vk_r_u32(r, &_pExternalFenceProperties_present);
    VkExternalFenceProperties pExternalFenceProperties; memset(&pExternalFenceProperties, 0, sizeof(pExternalFenceProperties));
    if (_pExternalFenceProperties_present) vfl_vk_unpack_VkExternalFenceProperties(r, &pExternalFenceProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceExternalFenceProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceExternalFenceProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, const VkPhysicalDeviceExternalFenceInfo*, VkExternalFenceProperties*))_fn)(physicalDevice, &pExternalFenceInfo, &pExternalFenceProperties); else VFLVkLogMissing("vkGetPhysicalDeviceExternalFenceProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkExternalFenceProperties(w, &pExternalFenceProperties);
}
static void vfl_vk_disp_vkGetFenceFdKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pGetFdInfo_present; vfl_vk_r_u32(r, &_pGetFdInfo_present);
    VkFenceGetFdInfoKHR pGetFdInfo; memset(&pGetFdInfo, 0, sizeof(pGetFdInfo));
    if (_pGetFdInfo_present) vfl_vk_unpack_VkFenceGetFdInfoKHR(r, &pGetFdInfo);
    int _pFd_v; vfl_vk_r_bytes(r, &_pFd_v, (uint32_t)sizeof(_pFd_v));
    int *pFd = &_pFd_v;
    void *_fn = VFLVkGenLookup("vkGetFenceFdKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetFenceFdKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetFenceFdKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkFenceGetFdInfoKHR*, int*))_fn)(device, &pGetFdInfo, pFd); else VFLVkLogMissing("vkGetFenceFdKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetFenceFdKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pFd) vfl_vk_w_bytes(w, pFd, (uint32_t)sizeof(*pFd));
}
static void vfl_vk_disp_vkImportFenceFdKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pImportFenceFdInfo_present; vfl_vk_r_u32(r, &_pImportFenceFdInfo_present);
    VkImportFenceFdInfoKHR pImportFenceFdInfo; memset(&pImportFenceFdInfo, 0, sizeof(pImportFenceFdInfo));
    if (_pImportFenceFdInfo_present) vfl_vk_unpack_VkImportFenceFdInfoKHR(r, &pImportFenceFdInfo);
    void *_fn = VFLVkGenLookup("vkImportFenceFdKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkImportFenceFdKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkImportFenceFdKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkImportFenceFdInfoKHR*))_fn)(device, &pImportFenceFdInfo); else VFLVkLogMissing("vkImportFenceFdKHR");
    if ((int)_ret < 0) VFLVkLogError("vkImportFenceFdKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkEnumeratePhysicalDeviceGroups(VflVkReader *r, VflVkWriter *w) {
    uint64_t _instance_id; vfl_vk_r_u64(r, &_instance_id);
    VkInstance instance = (VkInstance)VFLVkMirrorGet(_instance_id);
    uint32_t _pPhysicalDeviceGroupCount_v; vfl_vk_r_bytes(r, &_pPhysicalDeviceGroupCount_v, (uint32_t)sizeof(_pPhysicalDeviceGroupCount_v));
    uint32_t *pPhysicalDeviceGroupCount = &_pPhysicalDeviceGroupCount_v;
    uint32_t _pPhysicalDeviceGroupProperties_n; vfl_vk_r_u32(r, &_pPhysicalDeviceGroupProperties_n);
    if (_pPhysicalDeviceGroupProperties_n > 4096) _pPhysicalDeviceGroupProperties_n = 0;   /* 容量上限保护 */
    VkPhysicalDeviceGroupProperties *pPhysicalDeviceGroupProperties = NULL;
    if (_pPhysicalDeviceGroupProperties_n) pPhysicalDeviceGroupProperties = calloc(_pPhysicalDeviceGroupProperties_n, sizeof(VkPhysicalDeviceGroupProperties));
    if (!pPhysicalDeviceGroupProperties && pPhysicalDeviceGroupCount) *pPhysicalDeviceGroupCount = 0;
    void *_fn = VFLVkGenLookup("vkEnumeratePhysicalDeviceGroups");
    if (_fn && _instance_id && !instance) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkEnumeratePhysicalDeviceGroups: handle mirror miss (instance=%llu)", (unsigned long long)_instance_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkInstance, uint32_t*, VkPhysicalDeviceGroupProperties*))_fn)(instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties); else VFLVkLogMissing("vkEnumeratePhysicalDeviceGroups");
    if ((int)_ret < 0) VFLVkLogError("vkEnumeratePhysicalDeviceGroups", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPhysicalDeviceGroupCount) vfl_vk_w_bytes(w, pPhysicalDeviceGroupCount, (uint32_t)sizeof(*pPhysicalDeviceGroupCount));
    { uint32_t _n = (uint32_t)((*pPhysicalDeviceGroupCount)); if (_n > _pPhysicalDeviceGroupProperties_n) _n = _pPhysicalDeviceGroupProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPhysicalDeviceGroupProperties(w, &pPhysicalDeviceGroupProperties[_i]); }
}
static void vfl_vk_disp_vkGetDeviceGroupPeerMemoryFeatures(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t heapIndex; vfl_vk_r_bytes(r, &heapIndex, (uint32_t)sizeof(heapIndex));
    uint32_t localDeviceIndex; vfl_vk_r_bytes(r, &localDeviceIndex, (uint32_t)sizeof(localDeviceIndex));
    uint32_t remoteDeviceIndex; vfl_vk_r_bytes(r, &remoteDeviceIndex, (uint32_t)sizeof(remoteDeviceIndex));
    VkPeerMemoryFeatureFlags _pPeerMemoryFeatures_v; vfl_vk_r_bytes(r, &_pPeerMemoryFeatures_v, (uint32_t)sizeof(_pPeerMemoryFeatures_v));
    VkPeerMemoryFeatureFlags *pPeerMemoryFeatures = &_pPeerMemoryFeatures_v;
    void *_fn = VFLVkGenLookup("vkGetDeviceGroupPeerMemoryFeatures");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceGroupPeerMemoryFeatures: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceGroupPeerMemoryFeatures: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, uint32_t, uint32_t, uint32_t, VkPeerMemoryFeatureFlags*))_fn)(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures); else VFLVkLogMissing("vkGetDeviceGroupPeerMemoryFeatures");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPeerMemoryFeatures) vfl_vk_w_bytes(w, pPeerMemoryFeatures, (uint32_t)sizeof(*pPeerMemoryFeatures));
}
static void vfl_vk_disp_vkBindBufferMemory2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t bindInfoCount; vfl_vk_r_bytes(r, &bindInfoCount, (uint32_t)sizeof(bindInfoCount));
    uint32_t _pBindInfos_n; vfl_vk_r_u32(r, &_pBindInfos_n);
    if (_pBindInfos_n > 4096) _pBindInfos_n = 0;   /* 容量上限保护 */
    VkBindBufferMemoryInfo *pBindInfos = NULL;
    if (_pBindInfos_n) { pBindInfos = calloc(_pBindInfos_n, sizeof(VkBindBufferMemoryInfo)); for (uint32_t _i = 0; _i < _pBindInfos_n; ++_i) vfl_vk_unpack_VkBindBufferMemoryInfo(r, &pBindInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkBindBufferMemory2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindBufferMemory2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkBindBufferMemoryInfo*))_fn)(device, bindInfoCount, pBindInfos); else VFLVkLogMissing("vkBindBufferMemory2");
    if ((int)_ret < 0) VFLVkLogError("vkBindBufferMemory2", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkBindImageMemory2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t bindInfoCount; vfl_vk_r_bytes(r, &bindInfoCount, (uint32_t)sizeof(bindInfoCount));
    uint32_t _pBindInfos_n; vfl_vk_r_u32(r, &_pBindInfos_n);
    if (_pBindInfos_n > 4096) _pBindInfos_n = 0;   /* 容量上限保护 */
    VkBindImageMemoryInfo *pBindInfos = NULL;
    if (_pBindInfos_n) { pBindInfos = calloc(_pBindInfos_n, sizeof(VkBindImageMemoryInfo)); for (uint32_t _i = 0; _i < _pBindInfos_n; ++_i) vfl_vk_unpack_VkBindImageMemoryInfo(r, &pBindInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkBindImageMemory2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindImageMemory2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindImageMemory2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkBindImageMemoryInfo*))_fn)(device, bindInfoCount, pBindInfos); else VFLVkLogMissing("vkBindImageMemory2");
    if ((int)_ret < 0) VFLVkLogError("vkBindImageMemory2", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDeviceMask(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t deviceMask; vfl_vk_r_bytes(r, &deviceMask, (uint32_t)sizeof(deviceMask));
    void *_fn = VFLVkGenLookup("vkCmdSetDeviceMask");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDeviceMask: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDeviceMask: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t))_fn)(commandBuffer, deviceMask); else VFLVkLogMissing("vkCmdSetDeviceMask");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeviceGroupPresentCapabilitiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pDeviceGroupPresentCapabilities_present; vfl_vk_r_u32(r, &_pDeviceGroupPresentCapabilities_present);
    VkDeviceGroupPresentCapabilitiesKHR pDeviceGroupPresentCapabilities; memset(&pDeviceGroupPresentCapabilities, 0, sizeof(pDeviceGroupPresentCapabilities));
    if (_pDeviceGroupPresentCapabilities_present) vfl_vk_unpack_VkDeviceGroupPresentCapabilitiesKHR(r, &pDeviceGroupPresentCapabilities);
    void *_fn = VFLVkGenLookup("vkGetDeviceGroupPresentCapabilitiesKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceGroupPresentCapabilitiesKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceGroupPresentCapabilitiesKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDeviceGroupPresentCapabilitiesKHR*))_fn)(device, &pDeviceGroupPresentCapabilities); else VFLVkLogMissing("vkGetDeviceGroupPresentCapabilitiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDeviceGroupPresentCapabilitiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkDeviceGroupPresentCapabilitiesKHR(w, &pDeviceGroupPresentCapabilities);
}
static void vfl_vk_disp_vkGetDeviceGroupSurfacePresentModesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _surface_id; vfl_vk_r_u64(r, &_surface_id);
    VkSurfaceKHR surface = (VkSurfaceKHR)VFLVkMirrorGet(_surface_id);
    VkDeviceGroupPresentModeFlagsKHR _pModes_v; vfl_vk_r_bytes(r, &_pModes_v, (uint32_t)sizeof(_pModes_v));
    VkDeviceGroupPresentModeFlagsKHR *pModes = &_pModes_v;
    void *_fn = VFLVkGenLookup("vkGetDeviceGroupSurfacePresentModesKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceGroupSurfacePresentModesKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceGroupSurfacePresentModesKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _surface_id && !surface) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceGroupSurfacePresentModesKHR: handle mirror miss (surface=%llu)", (unsigned long long)_surface_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkSurfaceKHR, VkDeviceGroupPresentModeFlagsKHR*))_fn)(device, surface, pModes); else VFLVkLogMissing("vkGetDeviceGroupSurfacePresentModesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDeviceGroupSurfacePresentModesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pModes) vfl_vk_w_bytes(w, pModes, (uint32_t)sizeof(*pModes));
}
static void vfl_vk_disp_vkAcquireNextImage2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pAcquireInfo_present; vfl_vk_r_u32(r, &_pAcquireInfo_present);
    VkAcquireNextImageInfoKHR pAcquireInfo; memset(&pAcquireInfo, 0, sizeof(pAcquireInfo));
    if (_pAcquireInfo_present) vfl_vk_unpack_VkAcquireNextImageInfoKHR(r, &pAcquireInfo);
    uint32_t _pImageIndex_v; vfl_vk_r_bytes(r, &_pImageIndex_v, (uint32_t)sizeof(_pImageIndex_v));
    uint32_t *pImageIndex = &_pImageIndex_v;
    void *_fn = VFLVkGenLookup("vkAcquireNextImage2KHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkAcquireNextImage2KHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkAcquireNextImage2KHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkAcquireNextImageInfoKHR*, uint32_t*))_fn)(device, &pAcquireInfo, pImageIndex); else VFLVkLogMissing("vkAcquireNextImage2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkAcquireNextImage2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pImageIndex) vfl_vk_w_bytes(w, pImageIndex, (uint32_t)sizeof(*pImageIndex));
}
static void vfl_vk_disp_vkCmdDispatchBase(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t baseGroupX; vfl_vk_r_bytes(r, &baseGroupX, (uint32_t)sizeof(baseGroupX));
    uint32_t baseGroupY; vfl_vk_r_bytes(r, &baseGroupY, (uint32_t)sizeof(baseGroupY));
    uint32_t baseGroupZ; vfl_vk_r_bytes(r, &baseGroupZ, (uint32_t)sizeof(baseGroupZ));
    uint32_t groupCountX; vfl_vk_r_bytes(r, &groupCountX, (uint32_t)sizeof(groupCountX));
    uint32_t groupCountY; vfl_vk_r_bytes(r, &groupCountY, (uint32_t)sizeof(groupCountY));
    uint32_t groupCountZ; vfl_vk_r_bytes(r, &groupCountZ, (uint32_t)sizeof(groupCountZ));
    void *_fn = VFLVkGenLookup("vkCmdDispatchBase");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchBase: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchBase: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))_fn)(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ); else VFLVkLogMissing("vkCmdDispatchBase");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDevicePresentRectanglesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint64_t _surface_id; vfl_vk_r_u64(r, &_surface_id);
    VkSurfaceKHR surface = (VkSurfaceKHR)VFLVkMirrorGet(_surface_id);
    uint32_t _pRectCount_v; vfl_vk_r_bytes(r, &_pRectCount_v, (uint32_t)sizeof(_pRectCount_v));
    uint32_t *pRectCount = &_pRectCount_v;
    uint32_t _pRects_n; vfl_vk_r_u32(r, &_pRects_n);
    if (_pRects_n > 4096) _pRects_n = 0;   /* 容量上限保护 */
    VkRect2D *pRects = NULL;
    if (_pRects_n) pRects = calloc(_pRects_n, sizeof(VkRect2D));
    if (!pRects && pRectCount) *pRectCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDevicePresentRectanglesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDevicePresentRectanglesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    if (_fn && _surface_id && !surface) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDevicePresentRectanglesKHR: handle mirror miss (surface=%llu)", (unsigned long long)_surface_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, VkSurfaceKHR, uint32_t*, VkRect2D*))_fn)(physicalDevice, surface, pRectCount, pRects); else VFLVkLogMissing("vkGetPhysicalDevicePresentRectanglesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDevicePresentRectanglesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pRectCount) vfl_vk_w_bytes(w, pRectCount, (uint32_t)sizeof(*pRectCount));
    { uint32_t _n = (uint32_t)((*pRectCount)); if (_n > _pRects_n) _n = _pRects_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkRect2D(w, &pRects[_i]); }
}
static void vfl_vk_disp_vkCreateDescriptorUpdateTemplate(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkDescriptorUpdateTemplateCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkDescriptorUpdateTemplateCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pDescriptorUpdateTemplate_id = 0; vfl_vk_r_u64(r, &_pDescriptorUpdateTemplate_id);
    VkDescriptorUpdateTemplate pDescriptorUpdateTemplate = (VkDescriptorUpdateTemplate)0;
    void *_fn = VFLVkGenLookup("vkCreateDescriptorUpdateTemplate");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDescriptorUpdateTemplate: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDescriptorUpdateTemplate: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorUpdateTemplateCreateInfo*, const VkAllocationCallbacks*, VkDescriptorUpdateTemplate*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pDescriptorUpdateTemplate); else VFLVkLogMissing("vkCreateDescriptorUpdateTemplate");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDescriptorUpdateTemplate", (int)_ret);
    if ((int)_ret >= 0) VFLVkRecordDescriptorTemplate(_pDescriptorUpdateTemplate_id, &pCreateInfo);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pDescriptorUpdateTemplate_id, (uint64_t)pDescriptorUpdateTemplate);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyDescriptorUpdateTemplate(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorUpdateTemplate_id; vfl_vk_r_u64(r, &_descriptorUpdateTemplate_id);
    VkDescriptorUpdateTemplate descriptorUpdateTemplate = (VkDescriptorUpdateTemplate)VFLVkMirrorGet(_descriptorUpdateTemplate_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyDescriptorUpdateTemplate");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDescriptorUpdateTemplate: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _descriptorUpdateTemplate_id && !descriptorUpdateTemplate) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDescriptorUpdateTemplate: handle mirror miss (descriptorUpdateTemplate=%llu)", (unsigned long long)_descriptorUpdateTemplate_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorUpdateTemplate, const VkAllocationCallbacks*))_fn)(device, descriptorUpdateTemplate, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyDescriptorUpdateTemplate");
    if ((int)_ret >= 0) VFLVkMirrorDel(_descriptorUpdateTemplate_id);
    VFLVkForgetDescriptorTemplate((uint64_t)descriptorUpdateTemplate);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkUpdateDescriptorSetWithTemplate(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorSet_id; vfl_vk_r_u64(r, &_descriptorSet_id);
    VkDescriptorSet descriptorSet = (VkDescriptorSet)VFLVkMirrorGet(_descriptorSet_id);
    uint64_t _descriptorUpdateTemplate_id; vfl_vk_r_u64(r, &_descriptorUpdateTemplate_id);
    VkDescriptorUpdateTemplate descriptorUpdateTemplate = (VkDescriptorUpdateTemplate)VFLVkMirrorGet(_descriptorUpdateTemplate_id);
    uint32_t _pData_n; vfl_vk_r_u32(r, &_pData_n);
    uint8_t *_pData_blob = NULL;
    if (_pData_n && _pData_n < 4u * 1024u * 1024u) { _pData_blob = malloc(_pData_n); vfl_vk_r_bytes(r, _pData_blob, _pData_n); }
    void *pData = VFLVkBuildDescriptorData(_descriptorUpdateTemplate_id, _pData_blob, _pData_n);
    void *_fn = VFLVkGenLookup("vkUpdateDescriptorSetWithTemplate");
    if (!pData) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] %s: pData build failed (tmpl=%llu n=%u)", "vkUpdateDescriptorSetWithTemplate", (unsigned long long)_descriptorUpdateTemplate_id, _pData_n); _fn = NULL; }
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSetWithTemplate: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSetWithTemplate: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_descriptorSet_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSetWithTemplate: null handle (descriptorSet)"); _fn = NULL; }
    if (_fn && _descriptorSet_id && !descriptorSet) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSetWithTemplate: handle mirror miss (descriptorSet=%llu)", (unsigned long long)_descriptorSet_id); _fn = NULL; }
    if (_fn && !_descriptorUpdateTemplate_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSetWithTemplate: null handle (descriptorUpdateTemplate)"); _fn = NULL; }
    if (_fn && _descriptorUpdateTemplate_id && !descriptorUpdateTemplate) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateDescriptorSetWithTemplate: handle mirror miss (descriptorUpdateTemplate=%llu)", (unsigned long long)_descriptorUpdateTemplate_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorSet, VkDescriptorUpdateTemplate, const void*))_fn)(device, descriptorSet, descriptorUpdateTemplate, pData); else VFLVkLogMissing("vkUpdateDescriptorSetWithTemplate");
    free(pData); if (_pData_blob) free(_pData_blob);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdPushDescriptorSetWithTemplate(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _descriptorUpdateTemplate_id; vfl_vk_r_u64(r, &_descriptorUpdateTemplate_id);
    VkDescriptorUpdateTemplate descriptorUpdateTemplate = (VkDescriptorUpdateTemplate)VFLVkMirrorGet(_descriptorUpdateTemplate_id);
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkPipelineLayout layout = (VkPipelineLayout)VFLVkMirrorGet(_layout_id);
    uint32_t set; vfl_vk_r_bytes(r, &set, (uint32_t)sizeof(set));
    uint32_t _pData_n; vfl_vk_r_u32(r, &_pData_n);
    uint8_t *_pData_blob = NULL;
    if (_pData_n && _pData_n < 4u * 1024u * 1024u) { _pData_blob = malloc(_pData_n); vfl_vk_r_bytes(r, _pData_blob, _pData_n); }
    void *pData = VFLVkBuildDescriptorData(_descriptorUpdateTemplate_id, _pData_blob, _pData_n);
    void *_fn = VFLVkGenLookup("vkCmdPushDescriptorSetWithTemplate");
    if (!pData) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] %s: pData build failed (tmpl=%llu n=%u)", "vkCmdPushDescriptorSetWithTemplate", (unsigned long long)_descriptorUpdateTemplate_id, _pData_n); _fn = NULL; }
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSetWithTemplate: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSetWithTemplate: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_descriptorUpdateTemplate_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSetWithTemplate: null handle (descriptorUpdateTemplate)"); _fn = NULL; }
    if (_fn && _descriptorUpdateTemplate_id && !descriptorUpdateTemplate) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSetWithTemplate: handle mirror miss (descriptorUpdateTemplate=%llu)", (unsigned long long)_descriptorUpdateTemplate_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSetWithTemplate: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkDescriptorUpdateTemplate, VkPipelineLayout, uint32_t, const void*))_fn)(commandBuffer, descriptorUpdateTemplate, layout, set, pData); else VFLVkLogMissing("vkCmdPushDescriptorSetWithTemplate");
    free(pData); if (_pData_blob) free(_pData_blob);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetSwapchainStatusKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _swapchain_id; vfl_vk_r_u64(r, &_swapchain_id);
    VkSwapchainKHR swapchain = (VkSwapchainKHR)VFLVkMirrorGet(_swapchain_id);
    void *_fn = VFLVkGenLookup("vkGetSwapchainStatusKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSwapchainStatusKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSwapchainStatusKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _swapchain_id && !swapchain) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSwapchainStatusKHR: handle mirror miss (swapchain=%llu)", (unsigned long long)_swapchain_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkSwapchainKHR))_fn)(device, swapchain); else VFLVkLogMissing("vkGetSwapchainStatusKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetSwapchainStatusKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetSampleLocationsEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pSampleLocationsInfo_present; vfl_vk_r_u32(r, &_pSampleLocationsInfo_present);
    VkSampleLocationsInfoEXT pSampleLocationsInfo; memset(&pSampleLocationsInfo, 0, sizeof(pSampleLocationsInfo));
    if (_pSampleLocationsInfo_present) vfl_vk_unpack_VkSampleLocationsInfoEXT(r, &pSampleLocationsInfo);
    void *_fn = VFLVkGenLookup("vkCmdSetSampleLocationsEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetSampleLocationsEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetSampleLocationsEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkSampleLocationsInfoEXT*))_fn)(commandBuffer, &pSampleLocationsInfo); else VFLVkLogMissing("vkCmdSetSampleLocationsEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceMultisamplePropertiesEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    VkSampleCountFlagBits samples; vfl_vk_r_bytes(r, &samples, (uint32_t)sizeof(samples));
    uint32_t _pMultisampleProperties_present; vfl_vk_r_u32(r, &_pMultisampleProperties_present);
    VkMultisamplePropertiesEXT pMultisampleProperties; memset(&pMultisampleProperties, 0, sizeof(pMultisampleProperties));
    if (_pMultisampleProperties_present) vfl_vk_unpack_VkMultisamplePropertiesEXT(r, &pMultisampleProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceMultisamplePropertiesEXT");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceMultisamplePropertiesEXT: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, VkSampleCountFlagBits, VkMultisamplePropertiesEXT*))_fn)(physicalDevice, samples, &pMultisampleProperties); else VFLVkLogMissing("vkGetPhysicalDeviceMultisamplePropertiesEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkMultisamplePropertiesEXT(w, &pMultisampleProperties);
}
static void vfl_vk_disp_vkGetPhysicalDeviceSurfaceCapabilities2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pSurfaceInfo_present; vfl_vk_r_u32(r, &_pSurfaceInfo_present);
    VkPhysicalDeviceSurfaceInfo2KHR pSurfaceInfo; memset(&pSurfaceInfo, 0, sizeof(pSurfaceInfo));
    if (_pSurfaceInfo_present) vfl_vk_unpack_VkPhysicalDeviceSurfaceInfo2KHR(r, &pSurfaceInfo);
    uint32_t _pSurfaceCapabilities_present; vfl_vk_r_u32(r, &_pSurfaceCapabilities_present);
    VkSurfaceCapabilities2KHR pSurfaceCapabilities; memset(&pSurfaceCapabilities, 0, sizeof(pSurfaceCapabilities));
    if (_pSurfaceCapabilities_present) vfl_vk_unpack_VkSurfaceCapabilities2KHR(r, &pSurfaceCapabilities);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceSurfaceCapabilities2KHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceSurfaceCapabilities2KHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR*, VkSurfaceCapabilities2KHR*))_fn)(physicalDevice, &pSurfaceInfo, &pSurfaceCapabilities); else VFLVkLogMissing("vkGetPhysicalDeviceSurfaceCapabilities2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceSurfaceCapabilities2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkSurfaceCapabilities2KHR(w, &pSurfaceCapabilities);
}
static void vfl_vk_disp_vkGetPhysicalDeviceSurfaceFormats2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pSurfaceInfo_present; vfl_vk_r_u32(r, &_pSurfaceInfo_present);
    VkPhysicalDeviceSurfaceInfo2KHR pSurfaceInfo; memset(&pSurfaceInfo, 0, sizeof(pSurfaceInfo));
    if (_pSurfaceInfo_present) vfl_vk_unpack_VkPhysicalDeviceSurfaceInfo2KHR(r, &pSurfaceInfo);
    uint32_t _pSurfaceFormatCount_v; vfl_vk_r_bytes(r, &_pSurfaceFormatCount_v, (uint32_t)sizeof(_pSurfaceFormatCount_v));
    uint32_t *pSurfaceFormatCount = &_pSurfaceFormatCount_v;
    uint32_t _pSurfaceFormats_n; vfl_vk_r_u32(r, &_pSurfaceFormats_n);
    if (_pSurfaceFormats_n > 4096) _pSurfaceFormats_n = 0;   /* 容量上限保护 */
    VkSurfaceFormat2KHR *pSurfaceFormats = NULL;
    if (_pSurfaceFormats_n) pSurfaceFormats = calloc(_pSurfaceFormats_n, sizeof(VkSurfaceFormat2KHR));
    if (!pSurfaceFormats && pSurfaceFormatCount) *pSurfaceFormatCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceSurfaceFormats2KHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceSurfaceFormats2KHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR*, uint32_t*, VkSurfaceFormat2KHR*))_fn)(physicalDevice, &pSurfaceInfo, pSurfaceFormatCount, pSurfaceFormats); else VFLVkLogMissing("vkGetPhysicalDeviceSurfaceFormats2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceSurfaceFormats2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pSurfaceFormatCount) vfl_vk_w_bytes(w, pSurfaceFormatCount, (uint32_t)sizeof(*pSurfaceFormatCount));
    { uint32_t _n = (uint32_t)((*pSurfaceFormatCount)); if (_n > _pSurfaceFormats_n) _n = _pSurfaceFormats_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSurfaceFormat2KHR(w, &pSurfaceFormats[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceDisplayProperties2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkDisplayProperties2KHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkDisplayProperties2KHR));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceDisplayProperties2KHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceDisplayProperties2KHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkDisplayProperties2KHR*))_fn)(physicalDevice, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceDisplayProperties2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceDisplayProperties2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkDisplayProperties2KHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceDisplayPlaneProperties2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkDisplayPlaneProperties2KHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkDisplayPlaneProperties2KHR));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceDisplayPlaneProperties2KHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceDisplayPlaneProperties2KHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkDisplayPlaneProperties2KHR*))_fn)(physicalDevice, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceDisplayPlaneProperties2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceDisplayPlaneProperties2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkDisplayPlaneProperties2KHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkGetDisplayModeProperties2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint64_t _display_id; vfl_vk_r_u64(r, &_display_id);
    VkDisplayKHR display = (VkDisplayKHR)VFLVkMirrorGet(_display_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkDisplayModeProperties2KHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkDisplayModeProperties2KHR));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetDisplayModeProperties2KHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayModeProperties2KHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    if (_fn && _display_id && !display) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayModeProperties2KHR: handle mirror miss (display=%llu)", (unsigned long long)_display_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, VkDisplayKHR, uint32_t*, VkDisplayModeProperties2KHR*))_fn)(physicalDevice, display, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetDisplayModeProperties2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDisplayModeProperties2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkDisplayModeProperties2KHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkGetDisplayPlaneCapabilities2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pDisplayPlaneInfo_present; vfl_vk_r_u32(r, &_pDisplayPlaneInfo_present);
    VkDisplayPlaneInfo2KHR pDisplayPlaneInfo; memset(&pDisplayPlaneInfo, 0, sizeof(pDisplayPlaneInfo));
    if (_pDisplayPlaneInfo_present) vfl_vk_unpack_VkDisplayPlaneInfo2KHR(r, &pDisplayPlaneInfo);
    uint32_t _pCapabilities_present; vfl_vk_r_u32(r, &_pCapabilities_present);
    VkDisplayPlaneCapabilities2KHR pCapabilities; memset(&pCapabilities, 0, sizeof(pCapabilities));
    if (_pCapabilities_present) vfl_vk_unpack_VkDisplayPlaneCapabilities2KHR(r, &pCapabilities);
    void *_fn = VFLVkGenLookup("vkGetDisplayPlaneCapabilities2KHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDisplayPlaneCapabilities2KHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, const VkDisplayPlaneInfo2KHR*, VkDisplayPlaneCapabilities2KHR*))_fn)(physicalDevice, &pDisplayPlaneInfo, &pCapabilities); else VFLVkLogMissing("vkGetDisplayPlaneCapabilities2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDisplayPlaneCapabilities2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkDisplayPlaneCapabilities2KHR(w, &pCapabilities);
}
static void vfl_vk_disp_vkGetBufferMemoryRequirements2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkBufferMemoryRequirementsInfo2 pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkBufferMemoryRequirementsInfo2(r, &pInfo);
    uint32_t _pMemoryRequirements_present; vfl_vk_r_u32(r, &_pMemoryRequirements_present);
    VkMemoryRequirements2 pMemoryRequirements; memset(&pMemoryRequirements, 0, sizeof(pMemoryRequirements));
    if (_pMemoryRequirements_present) vfl_vk_unpack_VkMemoryRequirements2(r, &pMemoryRequirements);
    void *_fn = VFLVkGenLookup("vkGetBufferMemoryRequirements2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferMemoryRequirements2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferMemoryRequirements2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkBufferMemoryRequirementsInfo2*, VkMemoryRequirements2*))_fn)(device, &pInfo, &pMemoryRequirements); else VFLVkLogMissing("vkGetBufferMemoryRequirements2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkMemoryRequirements2(w, &pMemoryRequirements);
}
static void vfl_vk_disp_vkGetImageMemoryRequirements2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkImageMemoryRequirementsInfo2 pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkImageMemoryRequirementsInfo2(r, &pInfo);
    uint32_t _pMemoryRequirements_present; vfl_vk_r_u32(r, &_pMemoryRequirements_present);
    VkMemoryRequirements2 pMemoryRequirements; memset(&pMemoryRequirements, 0, sizeof(pMemoryRequirements));
    if (_pMemoryRequirements_present) vfl_vk_unpack_VkMemoryRequirements2(r, &pMemoryRequirements);
    void *_fn = VFLVkGenLookup("vkGetImageMemoryRequirements2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageMemoryRequirements2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageMemoryRequirements2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkImageMemoryRequirementsInfo2*, VkMemoryRequirements2*))_fn)(device, &pInfo, &pMemoryRequirements); else VFLVkLogMissing("vkGetImageMemoryRequirements2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkMemoryRequirements2(w, &pMemoryRequirements);
}
static void vfl_vk_disp_vkGetImageSparseMemoryRequirements2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkImageSparseMemoryRequirementsInfo2 pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkImageSparseMemoryRequirementsInfo2(r, &pInfo);
    uint32_t _pSparseMemoryRequirementCount_v; vfl_vk_r_bytes(r, &_pSparseMemoryRequirementCount_v, (uint32_t)sizeof(_pSparseMemoryRequirementCount_v));
    uint32_t *pSparseMemoryRequirementCount = &_pSparseMemoryRequirementCount_v;
    uint32_t _pSparseMemoryRequirements_n; vfl_vk_r_u32(r, &_pSparseMemoryRequirements_n);
    if (_pSparseMemoryRequirements_n > 4096) _pSparseMemoryRequirements_n = 0;   /* 容量上限保护 */
    VkSparseImageMemoryRequirements2 *pSparseMemoryRequirements = NULL;
    if (_pSparseMemoryRequirements_n) pSparseMemoryRequirements = calloc(_pSparseMemoryRequirements_n, sizeof(VkSparseImageMemoryRequirements2));
    if (!pSparseMemoryRequirements && pSparseMemoryRequirementCount) *pSparseMemoryRequirementCount = 0;
    void *_fn = VFLVkGenLookup("vkGetImageSparseMemoryRequirements2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSparseMemoryRequirements2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSparseMemoryRequirements2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkImageSparseMemoryRequirementsInfo2*, uint32_t*, VkSparseImageMemoryRequirements2*))_fn)(device, &pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); else VFLVkLogMissing("vkGetImageSparseMemoryRequirements2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_w_bytes(w, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); if (_n > _pSparseMemoryRequirements_n) _n = _pSparseMemoryRequirements_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageMemoryRequirements2(w, &pSparseMemoryRequirements[_i]); }
}
static void vfl_vk_disp_vkGetDeviceBufferMemoryRequirements(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDeviceBufferMemoryRequirements pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDeviceBufferMemoryRequirements(r, &pInfo);
    uint32_t _pMemoryRequirements_present; vfl_vk_r_u32(r, &_pMemoryRequirements_present);
    VkMemoryRequirements2 pMemoryRequirements; memset(&pMemoryRequirements, 0, sizeof(pMemoryRequirements));
    if (_pMemoryRequirements_present) vfl_vk_unpack_VkMemoryRequirements2(r, &pMemoryRequirements);
    void *_fn = VFLVkGenLookup("vkGetDeviceBufferMemoryRequirements");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceBufferMemoryRequirements: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceBufferMemoryRequirements: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDeviceBufferMemoryRequirements*, VkMemoryRequirements2*))_fn)(device, &pInfo, &pMemoryRequirements); else VFLVkLogMissing("vkGetDeviceBufferMemoryRequirements");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkMemoryRequirements2(w, &pMemoryRequirements);
}
static void vfl_vk_disp_vkGetDeviceImageMemoryRequirements(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDeviceImageMemoryRequirements pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDeviceImageMemoryRequirements(r, &pInfo);
    uint32_t _pMemoryRequirements_present; vfl_vk_r_u32(r, &_pMemoryRequirements_present);
    VkMemoryRequirements2 pMemoryRequirements; memset(&pMemoryRequirements, 0, sizeof(pMemoryRequirements));
    if (_pMemoryRequirements_present) vfl_vk_unpack_VkMemoryRequirements2(r, &pMemoryRequirements);
    void *_fn = VFLVkGenLookup("vkGetDeviceImageMemoryRequirements");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceImageMemoryRequirements: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceImageMemoryRequirements: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDeviceImageMemoryRequirements*, VkMemoryRequirements2*))_fn)(device, &pInfo, &pMemoryRequirements); else VFLVkLogMissing("vkGetDeviceImageMemoryRequirements");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkMemoryRequirements2(w, &pMemoryRequirements);
}
static void vfl_vk_disp_vkGetDeviceImageSparseMemoryRequirements(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDeviceImageMemoryRequirements pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDeviceImageMemoryRequirements(r, &pInfo);
    uint32_t _pSparseMemoryRequirementCount_v; vfl_vk_r_bytes(r, &_pSparseMemoryRequirementCount_v, (uint32_t)sizeof(_pSparseMemoryRequirementCount_v));
    uint32_t *pSparseMemoryRequirementCount = &_pSparseMemoryRequirementCount_v;
    uint32_t _pSparseMemoryRequirements_n; vfl_vk_r_u32(r, &_pSparseMemoryRequirements_n);
    if (_pSparseMemoryRequirements_n > 4096) _pSparseMemoryRequirements_n = 0;   /* 容量上限保护 */
    VkSparseImageMemoryRequirements2 *pSparseMemoryRequirements = NULL;
    if (_pSparseMemoryRequirements_n) pSparseMemoryRequirements = calloc(_pSparseMemoryRequirements_n, sizeof(VkSparseImageMemoryRequirements2));
    if (!pSparseMemoryRequirements && pSparseMemoryRequirementCount) *pSparseMemoryRequirementCount = 0;
    void *_fn = VFLVkGenLookup("vkGetDeviceImageSparseMemoryRequirements");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceImageSparseMemoryRequirements: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceImageSparseMemoryRequirements: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDeviceImageMemoryRequirements*, uint32_t*, VkSparseImageMemoryRequirements2*))_fn)(device, &pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); else VFLVkLogMissing("vkGetDeviceImageSparseMemoryRequirements");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_w_bytes(w, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); if (_n > _pSparseMemoryRequirements_n) _n = _pSparseMemoryRequirements_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageMemoryRequirements2(w, &pSparseMemoryRequirements[_i]); }
}
static void vfl_vk_disp_vkCreateSamplerYcbcrConversion(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkSamplerYcbcrConversionCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkSamplerYcbcrConversionCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pYcbcrConversion_id = 0; vfl_vk_r_u64(r, &_pYcbcrConversion_id);
    VkSamplerYcbcrConversion pYcbcrConversion = (VkSamplerYcbcrConversion)0;
    void *_fn = VFLVkGenLookup("vkCreateSamplerYcbcrConversion");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSamplerYcbcrConversion: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateSamplerYcbcrConversion: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSamplerYcbcrConversionCreateInfo*, const VkAllocationCallbacks*, VkSamplerYcbcrConversion*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pYcbcrConversion); else VFLVkLogMissing("vkCreateSamplerYcbcrConversion");
    if ((int)_ret < 0) VFLVkLogError("vkCreateSamplerYcbcrConversion", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pYcbcrConversion_id, (uint64_t)pYcbcrConversion);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroySamplerYcbcrConversion(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _ycbcrConversion_id; vfl_vk_r_u64(r, &_ycbcrConversion_id);
    VkSamplerYcbcrConversion ycbcrConversion = (VkSamplerYcbcrConversion)VFLVkMirrorGet(_ycbcrConversion_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroySamplerYcbcrConversion");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroySamplerYcbcrConversion: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _ycbcrConversion_id && !ycbcrConversion) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroySamplerYcbcrConversion: handle mirror miss (ycbcrConversion=%llu)", (unsigned long long)_ycbcrConversion_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkSamplerYcbcrConversion, const VkAllocationCallbacks*))_fn)(device, ycbcrConversion, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroySamplerYcbcrConversion");
    if ((int)_ret >= 0) VFLVkMirrorDel(_ycbcrConversion_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeviceQueue2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pQueueInfo_present; vfl_vk_r_u32(r, &_pQueueInfo_present);
    VkDeviceQueueInfo2 pQueueInfo; memset(&pQueueInfo, 0, sizeof(pQueueInfo));
    if (_pQueueInfo_present) vfl_vk_unpack_VkDeviceQueueInfo2(r, &pQueueInfo);
    uint64_t _pQueue_id = 0; vfl_vk_r_u64(r, &_pQueue_id);
    VkQueue pQueue = (VkQueue)0;
    void *_fn = VFLVkGenLookup("vkGetDeviceQueue");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceQueue2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceQueue2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, uint32_t, uint32_t, VkQueue*))_fn)(device, pQueueInfo.queueFamilyIndex, pQueueInfo.queueIndex, &pQueue); else VFLVkLogMissing("vkGetDeviceQueue2");
    VFLVkMirrorPut(_pQueue_id, (uint64_t)pQueue);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkGetDescriptorSetLayoutSupport(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkDescriptorSetLayoutCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkDescriptorSetLayoutCreateInfo(r, &pCreateInfo);
    uint32_t _pSupport_present; vfl_vk_r_u32(r, &_pSupport_present);
    VkDescriptorSetLayoutSupport pSupport; memset(&pSupport, 0, sizeof(pSupport));
    if (_pSupport_present) vfl_vk_unpack_VkDescriptorSetLayoutSupport(r, &pSupport);
    void *_fn = VFLVkGenLookup("vkGetDescriptorSetLayoutSupport");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutSupport: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutSupport: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDescriptorSetLayoutCreateInfo*, VkDescriptorSetLayoutSupport*))_fn)(device, &pCreateInfo, &pSupport); else VFLVkLogMissing("vkGetDescriptorSetLayoutSupport");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkDescriptorSetLayoutSupport(w, &pSupport);
}
static void vfl_vk_disp_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pTimeDomainCount_v; vfl_vk_r_bytes(r, &_pTimeDomainCount_v, (uint32_t)sizeof(_pTimeDomainCount_v));
    uint32_t *pTimeDomainCount = &_pTimeDomainCount_v;
    uint32_t _pTimeDomains_n; vfl_vk_r_u32(r, &_pTimeDomains_n);
    VkTimeDomainKHR *pTimeDomains = NULL;
    if (_pTimeDomains_n) { pTimeDomains = malloc(_pTimeDomains_n * sizeof(VkTimeDomainKHR)); vfl_vk_r_bytes(r, pTimeDomains, _pTimeDomains_n * (uint32_t)sizeof(VkTimeDomainKHR)); }
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceCalibrateableTimeDomainsKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceCalibrateableTimeDomainsKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkTimeDomainKHR*))_fn)(physicalDevice, pTimeDomainCount, pTimeDomains); else VFLVkLogMissing("vkGetPhysicalDeviceCalibrateableTimeDomainsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceCalibrateableTimeDomainsKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pTimeDomainCount) vfl_vk_w_bytes(w, pTimeDomainCount, (uint32_t)sizeof(*pTimeDomainCount));
    if (pTimeDomains) vfl_vk_w_bytes(w, pTimeDomains, (uint32_t)sizeof(*pTimeDomains));
}
static void vfl_vk_disp_vkGetCalibratedTimestampsKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t timestampCount; vfl_vk_r_bytes(r, &timestampCount, (uint32_t)sizeof(timestampCount));
    uint32_t _pTimestampInfos_n; vfl_vk_r_u32(r, &_pTimestampInfos_n);
    if (_pTimestampInfos_n > 4096) _pTimestampInfos_n = 0;   /* 容量上限保护 */
    VkCalibratedTimestampInfoKHR *pTimestampInfos = NULL;
    if (_pTimestampInfos_n) { pTimestampInfos = calloc(_pTimestampInfos_n, sizeof(VkCalibratedTimestampInfoKHR)); for (uint32_t _i = 0; _i < _pTimestampInfos_n; ++_i) vfl_vk_unpack_VkCalibratedTimestampInfoKHR(r, &pTimestampInfos[_i]); }
    uint32_t _pTimestamps_n; vfl_vk_r_u32(r, &_pTimestamps_n);
    uint64_t *pTimestamps = NULL;
    if (_pTimestamps_n) { pTimestamps = malloc(_pTimestamps_n * sizeof(uint64_t)); vfl_vk_r_bytes(r, pTimestamps, _pTimestamps_n * (uint32_t)sizeof(uint64_t)); }
    uint64_t _pMaxDeviation_v; vfl_vk_r_bytes(r, &_pMaxDeviation_v, (uint32_t)sizeof(_pMaxDeviation_v));
    uint64_t *pMaxDeviation = &_pMaxDeviation_v;
    void *_fn = VFLVkGenLookup("vkGetCalibratedTimestampsKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetCalibratedTimestampsKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetCalibratedTimestampsKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkCalibratedTimestampInfoKHR*, uint64_t*, uint64_t*))_fn)(device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation); else VFLVkLogMissing("vkGetCalibratedTimestampsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetCalibratedTimestampsKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pTimestamps) vfl_vk_w_bytes(w, pTimestamps, (uint32_t)sizeof(*pTimestamps));
    if (pMaxDeviation) vfl_vk_w_bytes(w, pMaxDeviation, (uint32_t)sizeof(*pMaxDeviation));
}
static void vfl_vk_disp_vkGetMemoryHostPointerPropertiesEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    VkExternalMemoryHandleTypeFlagBits handleType; vfl_vk_r_bytes(r, &handleType, (uint32_t)sizeof(handleType));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pHostPointer = NULL;
    uint32_t _pMemoryHostPointerProperties_present; vfl_vk_r_u32(r, &_pMemoryHostPointerProperties_present);
    VkMemoryHostPointerPropertiesEXT pMemoryHostPointerProperties; memset(&pMemoryHostPointerProperties, 0, sizeof(pMemoryHostPointerProperties));
    if (_pMemoryHostPointerProperties_present) vfl_vk_unpack_VkMemoryHostPointerPropertiesEXT(r, &pMemoryHostPointerProperties);
    void *_fn = VFLVkGenLookup("vkGetMemoryHostPointerPropertiesEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetMemoryHostPointerPropertiesEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetMemoryHostPointerPropertiesEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkExternalMemoryHandleTypeFlagBits, const void*, VkMemoryHostPointerPropertiesEXT*))_fn)(device, handleType, pHostPointer, &pMemoryHostPointerProperties); else VFLVkLogMissing("vkGetMemoryHostPointerPropertiesEXT");
    if ((int)_ret < 0) VFLVkLogError("vkGetMemoryHostPointerPropertiesEXT", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkMemoryHostPointerPropertiesEXT(w, &pMemoryHostPointerProperties);
}
static void vfl_vk_disp_vkCreateRenderPass2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkRenderPassCreateInfo2 pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkRenderPassCreateInfo2(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pRenderPass_id = 0; vfl_vk_r_u64(r, &_pRenderPass_id);
    VkRenderPass pRenderPass = (VkRenderPass)0;
    void *_fn = VFLVkGenLookup("vkCreateRenderPass2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateRenderPass2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateRenderPass2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkRenderPassCreateInfo2*, const VkAllocationCallbacks*, VkRenderPass*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pRenderPass); else VFLVkLogMissing("vkCreateRenderPass2");
    if ((int)_ret < 0) VFLVkLogError("vkCreateRenderPass2", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pRenderPass_id, (uint64_t)pRenderPass);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkCmdBeginRenderPass2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pRenderPassBegin_present; vfl_vk_r_u32(r, &_pRenderPassBegin_present);
    VkRenderPassBeginInfo pRenderPassBegin; memset(&pRenderPassBegin, 0, sizeof(pRenderPassBegin));
    if (_pRenderPassBegin_present) vfl_vk_unpack_VkRenderPassBeginInfo(r, &pRenderPassBegin);
    uint32_t _pSubpassBeginInfo_present; vfl_vk_r_u32(r, &_pSubpassBeginInfo_present);
    VkSubpassBeginInfo pSubpassBeginInfo; memset(&pSubpassBeginInfo, 0, sizeof(pSubpassBeginInfo));
    if (_pSubpassBeginInfo_present) vfl_vk_unpack_VkSubpassBeginInfo(r, &pSubpassBeginInfo);
    void *_fn = VFLVkGenLookup("vkCmdBeginRenderPass2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginRenderPass2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginRenderPass2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderPassBeginInfo*, const VkSubpassBeginInfo*))_fn)(commandBuffer, &pRenderPassBegin, &pSubpassBeginInfo); else VFLVkLogMissing("vkCmdBeginRenderPass2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdNextSubpass2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pSubpassBeginInfo_present; vfl_vk_r_u32(r, &_pSubpassBeginInfo_present);
    VkSubpassBeginInfo pSubpassBeginInfo; memset(&pSubpassBeginInfo, 0, sizeof(pSubpassBeginInfo));
    if (_pSubpassBeginInfo_present) vfl_vk_unpack_VkSubpassBeginInfo(r, &pSubpassBeginInfo);
    uint32_t _pSubpassEndInfo_present; vfl_vk_r_u32(r, &_pSubpassEndInfo_present);
    VkSubpassEndInfo pSubpassEndInfo; memset(&pSubpassEndInfo, 0, sizeof(pSubpassEndInfo));
    if (_pSubpassEndInfo_present) vfl_vk_unpack_VkSubpassEndInfo(r, &pSubpassEndInfo);
    void *_fn = VFLVkGenLookup("vkCmdNextSubpass2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdNextSubpass2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdNextSubpass2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkSubpassBeginInfo*, const VkSubpassEndInfo*))_fn)(commandBuffer, &pSubpassBeginInfo, &pSubpassEndInfo); else VFLVkLogMissing("vkCmdNextSubpass2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndRenderPass2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pSubpassEndInfo_present; vfl_vk_r_u32(r, &_pSubpassEndInfo_present);
    VkSubpassEndInfo pSubpassEndInfo; memset(&pSubpassEndInfo, 0, sizeof(pSubpassEndInfo));
    if (_pSubpassEndInfo_present) vfl_vk_unpack_VkSubpassEndInfo(r, &pSubpassEndInfo);
    void *_fn = VFLVkGenLookup("vkCmdEndRenderPass2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRenderPass2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRenderPass2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkSubpassEndInfo*))_fn)(commandBuffer, &pSubpassEndInfo); else VFLVkLogMissing("vkCmdEndRenderPass2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetSemaphoreCounterValue(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _semaphore_id; vfl_vk_r_u64(r, &_semaphore_id);
    VkSemaphore semaphore = (VkSemaphore)VFLVkMirrorGet(_semaphore_id);
    uint64_t _pValue_v; vfl_vk_r_bytes(r, &_pValue_v, (uint32_t)sizeof(_pValue_v));
    uint64_t *pValue = &_pValue_v;
    void *_fn = VFLVkGenLookup("vkGetSemaphoreCounterValue");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSemaphoreCounterValue: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSemaphoreCounterValue: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _semaphore_id && !semaphore) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSemaphoreCounterValue: handle mirror miss (semaphore=%llu)", (unsigned long long)_semaphore_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkSemaphore, uint64_t*))_fn)(device, semaphore, pValue); else VFLVkLogMissing("vkGetSemaphoreCounterValue");
    if ((int)_ret < 0) VFLVkLogError("vkGetSemaphoreCounterValue", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pValue) vfl_vk_w_bytes(w, pValue, (uint32_t)sizeof(*pValue));
}
static void vfl_vk_disp_vkWaitSemaphores(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pWaitInfo_present; vfl_vk_r_u32(r, &_pWaitInfo_present);
    VkSemaphoreWaitInfo pWaitInfo; memset(&pWaitInfo, 0, sizeof(pWaitInfo));
    if (_pWaitInfo_present) vfl_vk_unpack_VkSemaphoreWaitInfo(r, &pWaitInfo);
    uint64_t timeout; vfl_vk_r_bytes(r, &timeout, (uint32_t)sizeof(timeout));
    void *_fn = VFLVkGenLookup("vkWaitSemaphores");
    if (_fn && pWaitInfo.pSemaphores) for (uint32_t _i = 0; _i < (uint32_t)(pWaitInfo.semaphoreCount); ++_i) if (!pWaitInfo.pSemaphores[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitSemaphores: null handle in VkSemaphoreWaitInfo.pSemaphores[%u]", _i); _fn = NULL; break; }
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitSemaphores: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitSemaphores: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSemaphoreWaitInfo*, uint64_t))_fn)(device, &pWaitInfo, timeout); else VFLVkLogMissing("vkWaitSemaphores");
    if ((int)_ret < 0) VFLVkLogError("vkWaitSemaphores", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkSignalSemaphore(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pSignalInfo_present; vfl_vk_r_u32(r, &_pSignalInfo_present);
    VkSemaphoreSignalInfo pSignalInfo; memset(&pSignalInfo, 0, sizeof(pSignalInfo));
    if (_pSignalInfo_present) vfl_vk_unpack_VkSemaphoreSignalInfo(r, &pSignalInfo);
    void *_fn = VFLVkGenLookup("vkSignalSemaphore");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSignalSemaphore: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSignalSemaphore: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSemaphoreSignalInfo*))_fn)(device, &pSignalInfo); else VFLVkLogMissing("vkSignalSemaphore");
    if ((int)_ret < 0) VFLVkLogError("vkSignalSemaphore", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndirectCount(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    uint64_t _countBuffer_id; vfl_vk_r_u64(r, &_countBuffer_id);
    VkBuffer countBuffer = (VkBuffer)VFLVkMirrorGet(_countBuffer_id);
    VkDeviceSize countBufferOffset; vfl_vk_r_bytes(r, &countBufferOffset, (uint32_t)sizeof(countBufferOffset));
    uint32_t maxDrawCount; vfl_vk_r_bytes(r, &maxDrawCount, (uint32_t)sizeof(maxDrawCount));
    uint32_t stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    void *_fn = VFLVkGenLookup("vkCmdDrawIndirectCount");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectCount: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectCount: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectCount: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectCount: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    if (_fn && _countBuffer_id && !countBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectCount: handle mirror miss (countBuffer=%llu)", (unsigned long long)_countBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, VkBuffer, VkDeviceSize, uint32_t, uint32_t))_fn)(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); else VFLVkLogMissing("vkCmdDrawIndirectCount");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndexedIndirectCount(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    uint64_t _countBuffer_id; vfl_vk_r_u64(r, &_countBuffer_id);
    VkBuffer countBuffer = (VkBuffer)VFLVkMirrorGet(_countBuffer_id);
    VkDeviceSize countBufferOffset; vfl_vk_r_bytes(r, &countBufferOffset, (uint32_t)sizeof(countBufferOffset));
    uint32_t maxDrawCount; vfl_vk_r_bytes(r, &maxDrawCount, (uint32_t)sizeof(maxDrawCount));
    uint32_t stride; vfl_vk_r_bytes(r, &stride, (uint32_t)sizeof(stride));
    void *_fn = VFLVkGenLookup("vkCmdDrawIndexedIndirectCount");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirectCount: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirectCount: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirectCount: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirectCount: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    if (_fn && _countBuffer_id && !countBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirectCount: handle mirror miss (countBuffer=%llu)", (unsigned long long)_countBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, VkBuffer, VkDeviceSize, uint32_t, uint32_t))_fn)(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); else VFLVkLogMissing("vkCmdDrawIndexedIndirectCount");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindTransformFeedbackBuffersEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstBinding; vfl_vk_r_bytes(r, &firstBinding, (uint32_t)sizeof(firstBinding));
    uint32_t bindingCount; vfl_vk_r_bytes(r, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBuffers_n; vfl_vk_r_u32(r, &_pBuffers_n);
    uint64_t _pBuffers_ids[1024]; VkBuffer _pBuffers_arr[1024];
    if (_pBuffers_n > 1024) _pBuffers_n = 1024;
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pBuffers_ids[_i]); _pBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pBuffers_ids[_i]); }
    uint32_t _pOffsets_n; vfl_vk_r_u32(r, &_pOffsets_n);
    VkDeviceSize *pOffsets = NULL;
    if (_pOffsets_n) { pOffsets = malloc(_pOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pOffsets, _pOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    uint32_t _pSizes_n; vfl_vk_r_u32(r, &_pSizes_n);
    VkDeviceSize *pSizes = NULL;
    if (_pSizes_n) { pSizes = malloc(_pSizes_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pSizes, _pSizes_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdBindTransformFeedbackBuffersEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindTransformFeedbackBuffersEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindTransformFeedbackBuffersEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pBuffers_n; ++_i) if (_pBuffers_ids[_i] && !_pBuffers_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindTransformFeedbackBuffersEXT: handle mirror miss (pBuffers[%u]=%llu)", _i, (unsigned long long)_pBuffers_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBuffer*, const VkDeviceSize*, const VkDeviceSize*))_fn)(commandBuffer, firstBinding, bindingCount, _pBuffers_arr, pOffsets, pSizes); else VFLVkLogMissing("vkCmdBindTransformFeedbackBuffersEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginTransformFeedbackEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstCounterBuffer; vfl_vk_r_bytes(r, &firstCounterBuffer, (uint32_t)sizeof(firstCounterBuffer));
    uint32_t counterBufferCount; vfl_vk_r_bytes(r, &counterBufferCount, (uint32_t)sizeof(counterBufferCount));
    uint32_t _pCounterBuffers_n; vfl_vk_r_u32(r, &_pCounterBuffers_n);
    uint64_t _pCounterBuffers_ids[1024]; VkBuffer _pCounterBuffers_arr[1024];
    if (_pCounterBuffers_n > 1024) _pCounterBuffers_n = 1024;
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pCounterBuffers_ids[_i]); _pCounterBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pCounterBuffers_ids[_i]); }
    uint32_t _pCounterBufferOffsets_n; vfl_vk_r_u32(r, &_pCounterBufferOffsets_n);
    VkDeviceSize *pCounterBufferOffsets = NULL;
    if (_pCounterBufferOffsets_n) { pCounterBufferOffsets = malloc(_pCounterBufferOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pCounterBufferOffsets, _pCounterBufferOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdBeginTransformFeedbackEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginTransformFeedbackEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginTransformFeedbackEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pCounterBuffers_n; ++_i) if (_pCounterBuffers_ids[_i] && !_pCounterBuffers_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginTransformFeedbackEXT: handle mirror miss (pCounterBuffers[%u]=%llu)", _i, (unsigned long long)_pCounterBuffers_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBuffer*, const VkDeviceSize*))_fn)(commandBuffer, firstCounterBuffer, counterBufferCount, _pCounterBuffers_arr, pCounterBufferOffsets); else VFLVkLogMissing("vkCmdBeginTransformFeedbackEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndTransformFeedbackEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstCounterBuffer; vfl_vk_r_bytes(r, &firstCounterBuffer, (uint32_t)sizeof(firstCounterBuffer));
    uint32_t counterBufferCount; vfl_vk_r_bytes(r, &counterBufferCount, (uint32_t)sizeof(counterBufferCount));
    uint32_t _pCounterBuffers_n; vfl_vk_r_u32(r, &_pCounterBuffers_n);
    uint64_t _pCounterBuffers_ids[1024]; VkBuffer _pCounterBuffers_arr[1024];
    if (_pCounterBuffers_n > 1024) _pCounterBuffers_n = 1024;
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pCounterBuffers_ids[_i]); _pCounterBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pCounterBuffers_ids[_i]); }
    uint32_t _pCounterBufferOffsets_n; vfl_vk_r_u32(r, &_pCounterBufferOffsets_n);
    VkDeviceSize *pCounterBufferOffsets = NULL;
    if (_pCounterBufferOffsets_n) { pCounterBufferOffsets = malloc(_pCounterBufferOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pCounterBufferOffsets, _pCounterBufferOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdEndTransformFeedbackEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndTransformFeedbackEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndTransformFeedbackEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pCounterBuffers_n; ++_i) if (_pCounterBuffers_ids[_i] && !_pCounterBuffers_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndTransformFeedbackEXT: handle mirror miss (pCounterBuffers[%u]=%llu)", _i, (unsigned long long)_pCounterBuffers_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBuffer*, const VkDeviceSize*))_fn)(commandBuffer, firstCounterBuffer, counterBufferCount, _pCounterBuffers_arr, pCounterBufferOffsets); else VFLVkLogMissing("vkCmdEndTransformFeedbackEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginQueryIndexedEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t query; vfl_vk_r_bytes(r, &query, (uint32_t)sizeof(query));
    VkQueryControlFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    uint32_t index; vfl_vk_r_bytes(r, &index, (uint32_t)sizeof(index));
    void *_fn = VFLVkGenLookup("vkCmdBeginQueryIndexedEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginQueryIndexedEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginQueryIndexedEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginQueryIndexedEXT: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkQueryPool, uint32_t, VkQueryControlFlags, uint32_t))_fn)(commandBuffer, queryPool, query, flags, index); else VFLVkLogMissing("vkCmdBeginQueryIndexedEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndQueryIndexedEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t query; vfl_vk_r_bytes(r, &query, (uint32_t)sizeof(query));
    uint32_t index; vfl_vk_r_bytes(r, &index, (uint32_t)sizeof(index));
    void *_fn = VFLVkGenLookup("vkCmdEndQueryIndexedEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndQueryIndexedEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndQueryIndexedEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndQueryIndexedEXT: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkQueryPool, uint32_t, uint32_t))_fn)(commandBuffer, queryPool, query, index); else VFLVkLogMissing("vkCmdEndQueryIndexedEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndirectByteCountEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t instanceCount; vfl_vk_r_bytes(r, &instanceCount, (uint32_t)sizeof(instanceCount));
    uint32_t firstInstance; vfl_vk_r_bytes(r, &firstInstance, (uint32_t)sizeof(firstInstance));
    uint64_t _counterBuffer_id; vfl_vk_r_u64(r, &_counterBuffer_id);
    VkBuffer counterBuffer = (VkBuffer)VFLVkMirrorGet(_counterBuffer_id);
    VkDeviceSize counterBufferOffset; vfl_vk_r_bytes(r, &counterBufferOffset, (uint32_t)sizeof(counterBufferOffset));
    uint32_t counterOffset; vfl_vk_r_bytes(r, &counterOffset, (uint32_t)sizeof(counterOffset));
    uint32_t vertexStride; vfl_vk_r_bytes(r, &vertexStride, (uint32_t)sizeof(vertexStride));
    void *_fn = VFLVkGenLookup("vkCmdDrawIndirectByteCountEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectByteCountEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectByteCountEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _counterBuffer_id && !counterBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectByteCountEXT: handle mirror miss (counterBuffer=%llu)", (unsigned long long)_counterBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, VkBuffer, VkDeviceSize, uint32_t, uint32_t))_fn)(commandBuffer, instanceCount, firstInstance, counterBuffer, counterBufferOffset, counterOffset, vertexStride); else VFLVkLogMissing("vkCmdDrawIndirectByteCountEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t queueFamilyIndex; vfl_vk_r_bytes(r, &queueFamilyIndex, (uint32_t)sizeof(queueFamilyIndex));
    uint32_t _pCounterCount_v; vfl_vk_r_bytes(r, &_pCounterCount_v, (uint32_t)sizeof(_pCounterCount_v));
    uint32_t *pCounterCount = &_pCounterCount_v;
    uint32_t _pCounters_n; vfl_vk_r_u32(r, &_pCounters_n);
    if (_pCounters_n > 4096) _pCounters_n = 0;   /* 容量上限保护 */
    VkPerformanceCounterKHR *pCounters = NULL;
    if (_pCounters_n) pCounters = calloc(_pCounters_n, sizeof(VkPerformanceCounterKHR));
    if (!pCounters && pCounterCount) *pCounterCount = 0;
    uint32_t _pCounterDescriptions_n; vfl_vk_r_u32(r, &_pCounterDescriptions_n);
    if (_pCounterDescriptions_n > 4096) _pCounterDescriptions_n = 0;   /* 容量上限保护 */
    VkPerformanceCounterDescriptionKHR *pCounterDescriptions = NULL;
    if (_pCounterDescriptions_n) pCounterDescriptions = calloc(_pCounterDescriptions_n, sizeof(VkPerformanceCounterDescriptionKHR));
    if (!pCounterDescriptions && pCounterCount) *pCounterCount = 0;
    void *_fn = VFLVkGenLookup("vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t, uint32_t*, VkPerformanceCounterKHR*, VkPerformanceCounterDescriptionKHR*))_fn)(physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions); else VFLVkLogMissing("vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR");
    if ((int)_ret < 0) VFLVkLogError("vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pCounterCount) vfl_vk_w_bytes(w, pCounterCount, (uint32_t)sizeof(*pCounterCount));
    { uint32_t _n = (uint32_t)((*pCounterCount)); if (_n > _pCounters_n) _n = _pCounters_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPerformanceCounterKHR(w, &pCounters[_i]); }
    { uint32_t _n = (uint32_t)((*pCounterCount)); if (_n > _pCounterDescriptions_n) _n = _pCounterDescriptions_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPerformanceCounterDescriptionKHR(w, &pCounterDescriptions[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPerformanceQueryCreateInfo_present; vfl_vk_r_u32(r, &_pPerformanceQueryCreateInfo_present);
    VkQueryPoolPerformanceCreateInfoKHR pPerformanceQueryCreateInfo; memset(&pPerformanceQueryCreateInfo, 0, sizeof(pPerformanceQueryCreateInfo));
    if (_pPerformanceQueryCreateInfo_present) vfl_vk_unpack_VkQueryPoolPerformanceCreateInfoKHR(r, &pPerformanceQueryCreateInfo);
    uint32_t _pNumPasses_v; vfl_vk_r_bytes(r, &_pNumPasses_v, (uint32_t)sizeof(_pNumPasses_v));
    uint32_t *pNumPasses = &_pNumPasses_v;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, const VkQueryPoolPerformanceCreateInfoKHR*, uint32_t*))_fn)(physicalDevice, &pPerformanceQueryCreateInfo, pNumPasses); else VFLVkLogMissing("vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pNumPasses) vfl_vk_w_bytes(w, pNumPasses, (uint32_t)sizeof(*pNumPasses));
}
static void vfl_vk_disp_vkAcquireProfilingLockKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkAcquireProfilingLockInfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkAcquireProfilingLockInfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkAcquireProfilingLockKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkAcquireProfilingLockKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkAcquireProfilingLockKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkAcquireProfilingLockInfoKHR*))_fn)(device, &pInfo); else VFLVkLogMissing("vkAcquireProfilingLockKHR");
    if ((int)_ret < 0) VFLVkLogError("vkAcquireProfilingLockKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkReleaseProfilingLockKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    void *_fn = VFLVkGenLookup("vkReleaseProfilingLockKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkReleaseProfilingLockKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkReleaseProfilingLockKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice))_fn)(device); else VFLVkLogMissing("vkReleaseProfilingLockKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetBufferOpaqueCaptureAddress(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkBufferDeviceAddressInfo pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkBufferDeviceAddressInfo(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkGetBufferOpaqueCaptureAddress");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferOpaqueCaptureAddress: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferOpaqueCaptureAddress: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    uint64_t _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((uint64_t(*)(VkDevice, const VkBufferDeviceAddressInfo*))_fn)(device, &pInfo); else VFLVkLogMissing("vkGetBufferOpaqueCaptureAddress");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetBufferDeviceAddress(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkBufferDeviceAddressInfo pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkBufferDeviceAddressInfo(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkGetBufferDeviceAddress");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferDeviceAddress: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferDeviceAddress: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkDeviceAddress _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkDeviceAddress(*)(VkDevice, const VkBufferDeviceAddressInfo*))_fn)(device, &pInfo); else VFLVkLogMissing("vkGetBufferDeviceAddress");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeviceMemoryOpaqueCaptureAddress(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDeviceMemoryOpaqueCaptureAddressInfo pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDeviceMemoryOpaqueCaptureAddressInfo(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkGetDeviceMemoryOpaqueCaptureAddress");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceMemoryOpaqueCaptureAddress: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceMemoryOpaqueCaptureAddress: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    uint64_t _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((uint64_t(*)(VkDevice, const VkDeviceMemoryOpaqueCaptureAddressInfo*))_fn)(device, &pInfo); else VFLVkLogMissing("vkGetDeviceMemoryOpaqueCaptureAddress");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPipelineExecutablePropertiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pPipelineInfo_present; vfl_vk_r_u32(r, &_pPipelineInfo_present);
    VkPipelineInfoKHR pPipelineInfo; memset(&pPipelineInfo, 0, sizeof(pPipelineInfo));
    if (_pPipelineInfo_present) vfl_vk_unpack_VkPipelineInfoKHR(r, &pPipelineInfo);
    uint32_t _pExecutableCount_v; vfl_vk_r_bytes(r, &_pExecutableCount_v, (uint32_t)sizeof(_pExecutableCount_v));
    uint32_t *pExecutableCount = &_pExecutableCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkPipelineExecutablePropertiesKHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkPipelineExecutablePropertiesKHR));
    if (!pProperties && pExecutableCount) *pExecutableCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPipelineExecutablePropertiesKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineExecutablePropertiesKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineExecutablePropertiesKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineInfoKHR*, uint32_t*, VkPipelineExecutablePropertiesKHR*))_fn)(device, &pPipelineInfo, pExecutableCount, pProperties); else VFLVkLogMissing("vkGetPipelineExecutablePropertiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPipelineExecutablePropertiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pExecutableCount) vfl_vk_w_bytes(w, pExecutableCount, (uint32_t)sizeof(*pExecutableCount));
    { uint32_t _n = (uint32_t)((*pExecutableCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPipelineExecutablePropertiesKHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkGetPipelineExecutableStatisticsKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pExecutableInfo_present; vfl_vk_r_u32(r, &_pExecutableInfo_present);
    VkPipelineExecutableInfoKHR pExecutableInfo; memset(&pExecutableInfo, 0, sizeof(pExecutableInfo));
    if (_pExecutableInfo_present) vfl_vk_unpack_VkPipelineExecutableInfoKHR(r, &pExecutableInfo);
    uint32_t _pStatisticCount_v; vfl_vk_r_bytes(r, &_pStatisticCount_v, (uint32_t)sizeof(_pStatisticCount_v));
    uint32_t *pStatisticCount = &_pStatisticCount_v;
    uint32_t _pStatistics_n; vfl_vk_r_u32(r, &_pStatistics_n);
    if (_pStatistics_n > 4096) _pStatistics_n = 0;   /* 容量上限保护 */
    VkPipelineExecutableStatisticKHR *pStatistics = NULL;
    if (_pStatistics_n) pStatistics = calloc(_pStatistics_n, sizeof(VkPipelineExecutableStatisticKHR));
    if (!pStatistics && pStatisticCount) *pStatisticCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPipelineExecutableStatisticsKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineExecutableStatisticsKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineExecutableStatisticsKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineExecutableInfoKHR*, uint32_t*, VkPipelineExecutableStatisticKHR*))_fn)(device, &pExecutableInfo, pStatisticCount, pStatistics); else VFLVkLogMissing("vkGetPipelineExecutableStatisticsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPipelineExecutableStatisticsKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pStatisticCount) vfl_vk_w_bytes(w, pStatisticCount, (uint32_t)sizeof(*pStatisticCount));
    { uint32_t _n = (uint32_t)((*pStatisticCount)); if (_n > _pStatistics_n) _n = _pStatistics_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPipelineExecutableStatisticKHR(w, &pStatistics[_i]); }
}
static void vfl_vk_disp_vkGetPipelineExecutableInternalRepresentationsKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pExecutableInfo_present; vfl_vk_r_u32(r, &_pExecutableInfo_present);
    VkPipelineExecutableInfoKHR pExecutableInfo; memset(&pExecutableInfo, 0, sizeof(pExecutableInfo));
    if (_pExecutableInfo_present) vfl_vk_unpack_VkPipelineExecutableInfoKHR(r, &pExecutableInfo);
    uint32_t _pInternalRepresentationCount_v; vfl_vk_r_bytes(r, &_pInternalRepresentationCount_v, (uint32_t)sizeof(_pInternalRepresentationCount_v));
    uint32_t *pInternalRepresentationCount = &_pInternalRepresentationCount_v;
    uint32_t _pInternalRepresentations_n; vfl_vk_r_u32(r, &_pInternalRepresentations_n);
    if (_pInternalRepresentations_n > 4096) _pInternalRepresentations_n = 0;   /* 容量上限保护 */
    VkPipelineExecutableInternalRepresentationKHR *pInternalRepresentations = NULL;
    if (_pInternalRepresentations_n) pInternalRepresentations = calloc(_pInternalRepresentations_n, sizeof(VkPipelineExecutableInternalRepresentationKHR));
    if (!pInternalRepresentations && pInternalRepresentationCount) *pInternalRepresentationCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPipelineExecutableInternalRepresentationsKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineExecutableInternalRepresentationsKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPipelineExecutableInternalRepresentationsKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineExecutableInfoKHR*, uint32_t*, VkPipelineExecutableInternalRepresentationKHR*))_fn)(device, &pExecutableInfo, pInternalRepresentationCount, pInternalRepresentations); else VFLVkLogMissing("vkGetPipelineExecutableInternalRepresentationsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPipelineExecutableInternalRepresentationsKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pInternalRepresentationCount) vfl_vk_w_bytes(w, pInternalRepresentationCount, (uint32_t)sizeof(*pInternalRepresentationCount));
    { uint32_t _n = (uint32_t)((*pInternalRepresentationCount)); if (_n > _pInternalRepresentations_n) _n = _pInternalRepresentations_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPipelineExecutableInternalRepresentationKHR(w, &pInternalRepresentations[_i]); }
}
static void vfl_vk_disp_vkCmdSetLineStipple(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t lineStippleFactor; vfl_vk_r_bytes(r, &lineStippleFactor, (uint32_t)sizeof(lineStippleFactor));
    uint16_t lineStipplePattern; vfl_vk_r_bytes(r, &lineStipplePattern, (uint32_t)sizeof(lineStipplePattern));
    void *_fn = VFLVkGenLookup("vkCmdSetLineStipple");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineStipple: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineStipple: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint16_t))_fn)(commandBuffer, lineStippleFactor, lineStipplePattern); else VFLVkLogMissing("vkCmdSetLineStipple");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceToolProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pToolCount_v; vfl_vk_r_bytes(r, &_pToolCount_v, (uint32_t)sizeof(_pToolCount_v));
    uint32_t *pToolCount = &_pToolCount_v;
    uint32_t _pToolProperties_n; vfl_vk_r_u32(r, &_pToolProperties_n);
    if (_pToolProperties_n > 4096) _pToolProperties_n = 0;   /* 容量上限保护 */
    VkPhysicalDeviceToolProperties *pToolProperties = NULL;
    if (_pToolProperties_n) pToolProperties = calloc(_pToolProperties_n, sizeof(VkPhysicalDeviceToolProperties));
    if (!pToolProperties && pToolCount) *pToolCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceToolProperties");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceToolProperties: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkPhysicalDeviceToolProperties*))_fn)(physicalDevice, pToolCount, pToolProperties); else VFLVkLogMissing("vkGetPhysicalDeviceToolProperties");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceToolProperties", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pToolCount) vfl_vk_w_bytes(w, pToolCount, (uint32_t)sizeof(*pToolCount));
    { uint32_t _n = (uint32_t)((*pToolCount)); if (_n > _pToolProperties_n) _n = _pToolProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPhysicalDeviceToolProperties(w, &pToolProperties[_i]); }
}
static void vfl_vk_disp_vkCreateDeferredOperationKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pDeferredOperation_id = 0; vfl_vk_r_u64(r, &_pDeferredOperation_id);
    VkDeferredOperationKHR pDeferredOperation = (VkDeferredOperationKHR)0;
    void *_fn = VFLVkGenLookup("vkCreateDeferredOperationKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDeferredOperationKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateDeferredOperationKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkAllocationCallbacks*, VkDeferredOperationKHR*))_fn)(device, (_pAllocator_present ? &pAllocator : NULL), &pDeferredOperation); else VFLVkLogMissing("vkCreateDeferredOperationKHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDeferredOperationKHR", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pDeferredOperation_id, (uint64_t)pDeferredOperation);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyDeferredOperationKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _operation_id; vfl_vk_r_u64(r, &_operation_id);
    VkDeferredOperationKHR operation = (VkDeferredOperationKHR)VFLVkMirrorGet(_operation_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyDeferredOperationKHR");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDeferredOperationKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _operation_id && !operation) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyDeferredOperationKHR: handle mirror miss (operation=%llu)", (unsigned long long)_operation_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDeferredOperationKHR, const VkAllocationCallbacks*))_fn)(device, operation, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyDeferredOperationKHR");
    if ((int)_ret >= 0) VFLVkMirrorDel(_operation_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeferredOperationMaxConcurrencyKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _operation_id; vfl_vk_r_u64(r, &_operation_id);
    VkDeferredOperationKHR operation = (VkDeferredOperationKHR)VFLVkMirrorGet(_operation_id);
    void *_fn = VFLVkGenLookup("vkGetDeferredOperationMaxConcurrencyKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeferredOperationMaxConcurrencyKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeferredOperationMaxConcurrencyKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _operation_id && !operation) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeferredOperationMaxConcurrencyKHR: handle mirror miss (operation=%llu)", (unsigned long long)_operation_id); _fn = NULL; }
    uint32_t _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((uint32_t(*)(VkDevice, VkDeferredOperationKHR))_fn)(device, operation); else VFLVkLogMissing("vkGetDeferredOperationMaxConcurrencyKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeferredOperationResultKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _operation_id; vfl_vk_r_u64(r, &_operation_id);
    VkDeferredOperationKHR operation = (VkDeferredOperationKHR)VFLVkMirrorGet(_operation_id);
    void *_fn = VFLVkGenLookup("vkGetDeferredOperationResultKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeferredOperationResultKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeferredOperationResultKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _operation_id && !operation) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeferredOperationResultKHR: handle mirror miss (operation=%llu)", (unsigned long long)_operation_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDeferredOperationKHR))_fn)(device, operation); else VFLVkLogMissing("vkGetDeferredOperationResultKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDeferredOperationResultKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkDeferredOperationJoinKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _operation_id; vfl_vk_r_u64(r, &_operation_id);
    VkDeferredOperationKHR operation = (VkDeferredOperationKHR)VFLVkMirrorGet(_operation_id);
    void *_fn = VFLVkGenLookup("vkDeferredOperationJoinKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDeferredOperationJoinKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDeferredOperationJoinKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _operation_id && !operation) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDeferredOperationJoinKHR: handle mirror miss (operation=%llu)", (unsigned long long)_operation_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDeferredOperationKHR))_fn)(device, operation); else VFLVkLogMissing("vkDeferredOperationJoinKHR");
    if ((int)_ret < 0) VFLVkLogError("vkDeferredOperationJoinKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetCullMode(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkCullModeFlags cullMode; vfl_vk_r_bytes(r, &cullMode, (uint32_t)sizeof(cullMode));
    void *_fn = VFLVkGenLookup("vkCmdSetCullMode");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCullMode: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCullMode: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkCullModeFlags))_fn)(commandBuffer, cullMode); else VFLVkLogMissing("vkCmdSetCullMode");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetFrontFace(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkFrontFace frontFace; vfl_vk_r_bytes(r, &frontFace, (uint32_t)sizeof(frontFace));
    void *_fn = VFLVkGenLookup("vkCmdSetFrontFace");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetFrontFace: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetFrontFace: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkFrontFace))_fn)(commandBuffer, frontFace); else VFLVkLogMissing("vkCmdSetFrontFace");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetPrimitiveTopology(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPrimitiveTopology primitiveTopology; vfl_vk_r_bytes(r, &primitiveTopology, (uint32_t)sizeof(primitiveTopology));
    void *_fn = VFLVkGenLookup("vkCmdSetPrimitiveTopology");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPrimitiveTopology: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPrimitiveTopology: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPrimitiveTopology))_fn)(commandBuffer, primitiveTopology); else VFLVkLogMissing("vkCmdSetPrimitiveTopology");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetViewportWithCount(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t viewportCount; vfl_vk_r_bytes(r, &viewportCount, (uint32_t)sizeof(viewportCount));
    uint32_t _pViewports_n; vfl_vk_r_u32(r, &_pViewports_n);
    if (_pViewports_n > 4096) _pViewports_n = 0;   /* 容量上限保护 */
    VkViewport *pViewports = NULL;
    if (_pViewports_n) { pViewports = calloc(_pViewports_n, sizeof(VkViewport)); for (uint32_t _i = 0; _i < _pViewports_n; ++_i) vfl_vk_unpack_VkViewport(r, &pViewports[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetViewportWithCount");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewportWithCount: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewportWithCount: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkViewport*))_fn)(commandBuffer, viewportCount, pViewports); else VFLVkLogMissing("vkCmdSetViewportWithCount");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetScissorWithCount(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t scissorCount; vfl_vk_r_bytes(r, &scissorCount, (uint32_t)sizeof(scissorCount));
    uint32_t _pScissors_n; vfl_vk_r_u32(r, &_pScissors_n);
    if (_pScissors_n > 4096) _pScissors_n = 0;   /* 容量上限保护 */
    VkRect2D *pScissors = NULL;
    if (_pScissors_n) { pScissors = calloc(_pScissors_n, sizeof(VkRect2D)); for (uint32_t _i = 0; _i < _pScissors_n; ++_i) vfl_vk_unpack_VkRect2D(r, &pScissors[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetScissorWithCount");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetScissorWithCount: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetScissorWithCount: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkRect2D*))_fn)(commandBuffer, scissorCount, pScissors); else VFLVkLogMissing("vkCmdSetScissorWithCount");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindIndexBuffer2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _buffer_id; vfl_vk_r_u64(r, &_buffer_id);
    VkBuffer buffer = (VkBuffer)VFLVkMirrorGet(_buffer_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    VkDeviceSize size; vfl_vk_r_bytes(r, &size, (uint32_t)sizeof(size));
    VkIndexType indexType; vfl_vk_r_bytes(r, &indexType, (uint32_t)sizeof(indexType));
    void *_fn = VFLVkGenLookup("vkCmdBindIndexBuffer2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && !_buffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer2: null handle (buffer)"); _fn = NULL; }
    if (_fn && _buffer_id && !buffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer2: handle mirror miss (buffer=%llu)", (unsigned long long)_buffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBuffer, VkDeviceSize, VkDeviceSize, VkIndexType))_fn)(commandBuffer, buffer, offset, size, indexType); else VFLVkLogMissing("vkCmdBindIndexBuffer2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindVertexBuffers2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstBinding; vfl_vk_r_bytes(r, &firstBinding, (uint32_t)sizeof(firstBinding));
    uint32_t bindingCount; vfl_vk_r_bytes(r, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBuffers_n; vfl_vk_r_u32(r, &_pBuffers_n);
    uint64_t _pBuffers_ids[1024]; VkBuffer _pBuffers_arr[1024];
    if (_pBuffers_n > 1024) _pBuffers_n = 1024;
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pBuffers_ids[_i]); _pBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pBuffers_ids[_i]); }
    uint32_t _pOffsets_n; vfl_vk_r_u32(r, &_pOffsets_n);
    VkDeviceSize *pOffsets = NULL;
    if (_pOffsets_n) { pOffsets = malloc(_pOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pOffsets, _pOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    uint32_t _pSizes_n; vfl_vk_r_u32(r, &_pSizes_n);
    VkDeviceSize *pSizes = NULL;
    if (_pSizes_n) { pSizes = malloc(_pSizes_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pSizes, _pSizes_n * (uint32_t)sizeof(VkDeviceSize)); }
    uint32_t _pStrides_n; vfl_vk_r_u32(r, &_pStrides_n);
    VkDeviceSize *pStrides = NULL;
    if (_pStrides_n) { pStrides = malloc(_pStrides_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pStrides, _pStrides_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdBindVertexBuffers2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pBuffers_n; ++_i) if (_pBuffers_ids[_i] && !_pBuffers_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers2: handle mirror miss (pBuffers[%u]=%llu)", _i, (unsigned long long)_pBuffers_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBuffer*, const VkDeviceSize*, const VkDeviceSize*, const VkDeviceSize*))_fn)(commandBuffer, firstBinding, bindingCount, _pBuffers_arr, pOffsets, pSizes, pStrides); else VFLVkLogMissing("vkCmdBindVertexBuffers2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthTestEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthTestEnable; vfl_vk_r_bytes(r, &depthTestEnable, (uint32_t)sizeof(depthTestEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthTestEnable");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthTestEnable: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthTestEnable: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthTestEnable); else VFLVkLogMissing("vkCmdSetDepthTestEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthWriteEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthWriteEnable; vfl_vk_r_bytes(r, &depthWriteEnable, (uint32_t)sizeof(depthWriteEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthWriteEnable");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthWriteEnable: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthWriteEnable: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthWriteEnable); else VFLVkLogMissing("vkCmdSetDepthWriteEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthCompareOp(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkCompareOp depthCompareOp; vfl_vk_r_bytes(r, &depthCompareOp, (uint32_t)sizeof(depthCompareOp));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthCompareOp");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthCompareOp: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthCompareOp: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkCompareOp))_fn)(commandBuffer, depthCompareOp); else VFLVkLogMissing("vkCmdSetDepthCompareOp");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthBoundsTestEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthBoundsTestEnable; vfl_vk_r_bytes(r, &depthBoundsTestEnable, (uint32_t)sizeof(depthBoundsTestEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthBoundsTestEnable");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBoundsTestEnable: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBoundsTestEnable: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthBoundsTestEnable); else VFLVkLogMissing("vkCmdSetDepthBoundsTestEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetStencilTestEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 stencilTestEnable; vfl_vk_r_bytes(r, &stencilTestEnable, (uint32_t)sizeof(stencilTestEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetStencilTestEnable");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilTestEnable: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilTestEnable: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, stencilTestEnable); else VFLVkLogMissing("vkCmdSetStencilTestEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetStencilOp(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkStencilFaceFlags faceMask; vfl_vk_r_bytes(r, &faceMask, (uint32_t)sizeof(faceMask));
    VkStencilOp failOp; vfl_vk_r_bytes(r, &failOp, (uint32_t)sizeof(failOp));
    VkStencilOp passOp; vfl_vk_r_bytes(r, &passOp, (uint32_t)sizeof(passOp));
    VkStencilOp depthFailOp; vfl_vk_r_bytes(r, &depthFailOp, (uint32_t)sizeof(depthFailOp));
    VkCompareOp compareOp; vfl_vk_r_bytes(r, &compareOp, (uint32_t)sizeof(compareOp));
    void *_fn = VFLVkGenLookup("vkCmdSetStencilOp");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilOp: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetStencilOp: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkStencilFaceFlags, VkStencilOp, VkStencilOp, VkStencilOp, VkCompareOp))_fn)(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp); else VFLVkLogMissing("vkCmdSetStencilOp");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetPatchControlPointsEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t patchControlPoints; vfl_vk_r_bytes(r, &patchControlPoints, (uint32_t)sizeof(patchControlPoints));
    void *_fn = VFLVkGenLookup("vkCmdSetPatchControlPointsEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPatchControlPointsEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPatchControlPointsEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t))_fn)(commandBuffer, patchControlPoints); else VFLVkLogMissing("vkCmdSetPatchControlPointsEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetRasterizerDiscardEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 rasterizerDiscardEnable; vfl_vk_r_bytes(r, &rasterizerDiscardEnable, (uint32_t)sizeof(rasterizerDiscardEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetRasterizerDiscardEnable");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRasterizerDiscardEnable: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRasterizerDiscardEnable: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, rasterizerDiscardEnable); else VFLVkLogMissing("vkCmdSetRasterizerDiscardEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthBiasEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthBiasEnable; vfl_vk_r_bytes(r, &depthBiasEnable, (uint32_t)sizeof(depthBiasEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthBiasEnable");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBiasEnable: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthBiasEnable: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthBiasEnable); else VFLVkLogMissing("vkCmdSetDepthBiasEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetLogicOpEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkLogicOp logicOp; vfl_vk_r_bytes(r, &logicOp, (uint32_t)sizeof(logicOp));
    void *_fn = VFLVkGenLookup("vkCmdSetLogicOpEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLogicOpEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLogicOpEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkLogicOp))_fn)(commandBuffer, logicOp); else VFLVkLogMissing("vkCmdSetLogicOpEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetPrimitiveRestartEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 primitiveRestartEnable; vfl_vk_r_bytes(r, &primitiveRestartEnable, (uint32_t)sizeof(primitiveRestartEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetPrimitiveRestartEnable");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPrimitiveRestartEnable: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPrimitiveRestartEnable: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, primitiveRestartEnable); else VFLVkLogMissing("vkCmdSetPrimitiveRestartEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetTessellationDomainOriginEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkTessellationDomainOrigin domainOrigin; vfl_vk_r_bytes(r, &domainOrigin, (uint32_t)sizeof(domainOrigin));
    void *_fn = VFLVkGenLookup("vkCmdSetTessellationDomainOriginEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetTessellationDomainOriginEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetTessellationDomainOriginEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkTessellationDomainOrigin))_fn)(commandBuffer, domainOrigin); else VFLVkLogMissing("vkCmdSetTessellationDomainOriginEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthClampEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthClampEnable; vfl_vk_r_bytes(r, &depthClampEnable, (uint32_t)sizeof(depthClampEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthClampEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClampEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClampEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthClampEnable); else VFLVkLogMissing("vkCmdSetDepthClampEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetPolygonModeEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPolygonMode polygonMode; vfl_vk_r_bytes(r, &polygonMode, (uint32_t)sizeof(polygonMode));
    void *_fn = VFLVkGenLookup("vkCmdSetPolygonModeEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPolygonModeEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetPolygonModeEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPolygonMode))_fn)(commandBuffer, polygonMode); else VFLVkLogMissing("vkCmdSetPolygonModeEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetRasterizationSamplesEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkSampleCountFlagBits rasterizationSamples; vfl_vk_r_bytes(r, &rasterizationSamples, (uint32_t)sizeof(rasterizationSamples));
    void *_fn = VFLVkGenLookup("vkCmdSetRasterizationSamplesEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRasterizationSamplesEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRasterizationSamplesEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkSampleCountFlagBits))_fn)(commandBuffer, rasterizationSamples); else VFLVkLogMissing("vkCmdSetRasterizationSamplesEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetSampleMaskEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkSampleCountFlagBits samples; vfl_vk_r_bytes(r, &samples, (uint32_t)sizeof(samples));
    VkSampleMask _pSampleMask_v; vfl_vk_r_bytes(r, &_pSampleMask_v, (uint32_t)sizeof(_pSampleMask_v));
    VkSampleMask *pSampleMask = &_pSampleMask_v;
    void *_fn = VFLVkGenLookup("vkCmdSetSampleMaskEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetSampleMaskEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetSampleMaskEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkSampleCountFlagBits, const VkSampleMask*))_fn)(commandBuffer, samples, pSampleMask); else VFLVkLogMissing("vkCmdSetSampleMaskEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetAlphaToCoverageEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 alphaToCoverageEnable; vfl_vk_r_bytes(r, &alphaToCoverageEnable, (uint32_t)sizeof(alphaToCoverageEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetAlphaToCoverageEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetAlphaToCoverageEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetAlphaToCoverageEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, alphaToCoverageEnable); else VFLVkLogMissing("vkCmdSetAlphaToCoverageEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetAlphaToOneEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 alphaToOneEnable; vfl_vk_r_bytes(r, &alphaToOneEnable, (uint32_t)sizeof(alphaToOneEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetAlphaToOneEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetAlphaToOneEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetAlphaToOneEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, alphaToOneEnable); else VFLVkLogMissing("vkCmdSetAlphaToOneEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetLogicOpEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 logicOpEnable; vfl_vk_r_bytes(r, &logicOpEnable, (uint32_t)sizeof(logicOpEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetLogicOpEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLogicOpEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLogicOpEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, logicOpEnable); else VFLVkLogMissing("vkCmdSetLogicOpEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetColorBlendEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstAttachment; vfl_vk_r_bytes(r, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    uint32_t attachmentCount; vfl_vk_r_bytes(r, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    uint32_t _pColorBlendEnables_n; vfl_vk_r_u32(r, &_pColorBlendEnables_n);
    VkBool32 *pColorBlendEnables = NULL;
    if (_pColorBlendEnables_n) { pColorBlendEnables = malloc(_pColorBlendEnables_n * sizeof(VkBool32)); vfl_vk_r_bytes(r, pColorBlendEnables, _pColorBlendEnables_n * (uint32_t)sizeof(VkBool32)); }
    void *_fn = VFLVkGenLookup("vkCmdSetColorBlendEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorBlendEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorBlendEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBool32*))_fn)(commandBuffer, firstAttachment, attachmentCount, pColorBlendEnables); else VFLVkLogMissing("vkCmdSetColorBlendEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetColorBlendEquationEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstAttachment; vfl_vk_r_bytes(r, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    uint32_t attachmentCount; vfl_vk_r_bytes(r, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    uint32_t _pColorBlendEquations_n; vfl_vk_r_u32(r, &_pColorBlendEquations_n);
    if (_pColorBlendEquations_n > 4096) _pColorBlendEquations_n = 0;   /* 容量上限保护 */
    VkColorBlendEquationEXT *pColorBlendEquations = NULL;
    if (_pColorBlendEquations_n) { pColorBlendEquations = calloc(_pColorBlendEquations_n, sizeof(VkColorBlendEquationEXT)); for (uint32_t _i = 0; _i < _pColorBlendEquations_n; ++_i) vfl_vk_unpack_VkColorBlendEquationEXT(r, &pColorBlendEquations[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetColorBlendEquationEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorBlendEquationEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorBlendEquationEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkColorBlendEquationEXT*))_fn)(commandBuffer, firstAttachment, attachmentCount, pColorBlendEquations); else VFLVkLogMissing("vkCmdSetColorBlendEquationEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetColorWriteMaskEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstAttachment; vfl_vk_r_bytes(r, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    uint32_t attachmentCount; vfl_vk_r_bytes(r, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    uint32_t _pColorWriteMasks_n; vfl_vk_r_u32(r, &_pColorWriteMasks_n);
    VkColorComponentFlags *pColorWriteMasks = NULL;
    if (_pColorWriteMasks_n) { pColorWriteMasks = malloc(_pColorWriteMasks_n * sizeof(VkColorComponentFlags)); vfl_vk_r_bytes(r, pColorWriteMasks, _pColorWriteMasks_n * (uint32_t)sizeof(VkColorComponentFlags)); }
    void *_fn = VFLVkGenLookup("vkCmdSetColorWriteMaskEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorWriteMaskEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorWriteMaskEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkColorComponentFlags*))_fn)(commandBuffer, firstAttachment, attachmentCount, pColorWriteMasks); else VFLVkLogMissing("vkCmdSetColorWriteMaskEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetRasterizationStreamEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t rasterizationStream; vfl_vk_r_bytes(r, &rasterizationStream, (uint32_t)sizeof(rasterizationStream));
    void *_fn = VFLVkGenLookup("vkCmdSetRasterizationStreamEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRasterizationStreamEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRasterizationStreamEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t))_fn)(commandBuffer, rasterizationStream); else VFLVkLogMissing("vkCmdSetRasterizationStreamEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetConservativeRasterizationModeEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkConservativeRasterizationModeEXT conservativeRasterizationMode; vfl_vk_r_bytes(r, &conservativeRasterizationMode, (uint32_t)sizeof(conservativeRasterizationMode));
    void *_fn = VFLVkGenLookup("vkCmdSetConservativeRasterizationModeEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetConservativeRasterizationModeEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetConservativeRasterizationModeEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkConservativeRasterizationModeEXT))_fn)(commandBuffer, conservativeRasterizationMode); else VFLVkLogMissing("vkCmdSetConservativeRasterizationModeEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetExtraPrimitiveOverestimationSizeEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    float extraPrimitiveOverestimationSize; vfl_vk_r_bytes(r, &extraPrimitiveOverestimationSize, (uint32_t)sizeof(extraPrimitiveOverestimationSize));
    void *_fn = VFLVkGenLookup("vkCmdSetExtraPrimitiveOverestimationSizeEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetExtraPrimitiveOverestimationSizeEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetExtraPrimitiveOverestimationSizeEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, float))_fn)(commandBuffer, extraPrimitiveOverestimationSize); else VFLVkLogMissing("vkCmdSetExtraPrimitiveOverestimationSizeEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthClipEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthClipEnable; vfl_vk_r_bytes(r, &depthClipEnable, (uint32_t)sizeof(depthClipEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthClipEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClipEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClipEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthClipEnable); else VFLVkLogMissing("vkCmdSetDepthClipEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetSampleLocationsEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 sampleLocationsEnable; vfl_vk_r_bytes(r, &sampleLocationsEnable, (uint32_t)sizeof(sampleLocationsEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetSampleLocationsEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetSampleLocationsEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetSampleLocationsEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, sampleLocationsEnable); else VFLVkLogMissing("vkCmdSetSampleLocationsEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetColorBlendAdvancedEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstAttachment; vfl_vk_r_bytes(r, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    uint32_t attachmentCount; vfl_vk_r_bytes(r, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    uint32_t _pColorBlendAdvanced_n; vfl_vk_r_u32(r, &_pColorBlendAdvanced_n);
    if (_pColorBlendAdvanced_n > 4096) _pColorBlendAdvanced_n = 0;   /* 容量上限保护 */
    VkColorBlendAdvancedEXT *pColorBlendAdvanced = NULL;
    if (_pColorBlendAdvanced_n) { pColorBlendAdvanced = calloc(_pColorBlendAdvanced_n, sizeof(VkColorBlendAdvancedEXT)); for (uint32_t _i = 0; _i < _pColorBlendAdvanced_n; ++_i) vfl_vk_unpack_VkColorBlendAdvancedEXT(r, &pColorBlendAdvanced[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetColorBlendAdvancedEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorBlendAdvancedEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorBlendAdvancedEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkColorBlendAdvancedEXT*))_fn)(commandBuffer, firstAttachment, attachmentCount, pColorBlendAdvanced); else VFLVkLogMissing("vkCmdSetColorBlendAdvancedEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetProvokingVertexModeEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkProvokingVertexModeEXT provokingVertexMode; vfl_vk_r_bytes(r, &provokingVertexMode, (uint32_t)sizeof(provokingVertexMode));
    void *_fn = VFLVkGenLookup("vkCmdSetProvokingVertexModeEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetProvokingVertexModeEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetProvokingVertexModeEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkProvokingVertexModeEXT))_fn)(commandBuffer, provokingVertexMode); else VFLVkLogMissing("vkCmdSetProvokingVertexModeEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetLineRasterizationModeEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkLineRasterizationModeEXT lineRasterizationMode; vfl_vk_r_bytes(r, &lineRasterizationMode, (uint32_t)sizeof(lineRasterizationMode));
    void *_fn = VFLVkGenLookup("vkCmdSetLineRasterizationModeEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineRasterizationModeEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineRasterizationModeEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkLineRasterizationModeEXT))_fn)(commandBuffer, lineRasterizationMode); else VFLVkLogMissing("vkCmdSetLineRasterizationModeEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetLineStippleEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 stippledLineEnable; vfl_vk_r_bytes(r, &stippledLineEnable, (uint32_t)sizeof(stippledLineEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetLineStippleEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineStippleEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetLineStippleEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, stippledLineEnable); else VFLVkLogMissing("vkCmdSetLineStippleEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthClipNegativeOneToOneEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 negativeOneToOne; vfl_vk_r_bytes(r, &negativeOneToOne, (uint32_t)sizeof(negativeOneToOne));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthClipNegativeOneToOneEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClipNegativeOneToOneEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClipNegativeOneToOneEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, negativeOneToOne); else VFLVkLogMissing("vkCmdSetDepthClipNegativeOneToOneEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetViewportWScalingEnableNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 viewportWScalingEnable; vfl_vk_r_bytes(r, &viewportWScalingEnable, (uint32_t)sizeof(viewportWScalingEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetViewportWScalingEnableNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewportWScalingEnableNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewportWScalingEnableNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, viewportWScalingEnable); else VFLVkLogMissing("vkCmdSetViewportWScalingEnableNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetViewportSwizzleNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstViewport; vfl_vk_r_bytes(r, &firstViewport, (uint32_t)sizeof(firstViewport));
    uint32_t viewportCount; vfl_vk_r_bytes(r, &viewportCount, (uint32_t)sizeof(viewportCount));
    uint32_t _pViewportSwizzles_n; vfl_vk_r_u32(r, &_pViewportSwizzles_n);
    if (_pViewportSwizzles_n > 4096) _pViewportSwizzles_n = 0;   /* 容量上限保护 */
    VkViewportSwizzleNV *pViewportSwizzles = NULL;
    if (_pViewportSwizzles_n) { pViewportSwizzles = calloc(_pViewportSwizzles_n, sizeof(VkViewportSwizzleNV)); for (uint32_t _i = 0; _i < _pViewportSwizzles_n; ++_i) vfl_vk_unpack_VkViewportSwizzleNV(r, &pViewportSwizzles[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetViewportSwizzleNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewportSwizzleNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetViewportSwizzleNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkViewportSwizzleNV*))_fn)(commandBuffer, firstViewport, viewportCount, pViewportSwizzles); else VFLVkLogMissing("vkCmdSetViewportSwizzleNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetCoverageToColorEnableNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 coverageToColorEnable; vfl_vk_r_bytes(r, &coverageToColorEnable, (uint32_t)sizeof(coverageToColorEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetCoverageToColorEnableNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageToColorEnableNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageToColorEnableNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, coverageToColorEnable); else VFLVkLogMissing("vkCmdSetCoverageToColorEnableNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetCoverageToColorLocationNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t coverageToColorLocation; vfl_vk_r_bytes(r, &coverageToColorLocation, (uint32_t)sizeof(coverageToColorLocation));
    void *_fn = VFLVkGenLookup("vkCmdSetCoverageToColorLocationNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageToColorLocationNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageToColorLocationNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t))_fn)(commandBuffer, coverageToColorLocation); else VFLVkLogMissing("vkCmdSetCoverageToColorLocationNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetCoverageModulationModeNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkCoverageModulationModeNV coverageModulationMode; vfl_vk_r_bytes(r, &coverageModulationMode, (uint32_t)sizeof(coverageModulationMode));
    void *_fn = VFLVkGenLookup("vkCmdSetCoverageModulationModeNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageModulationModeNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageModulationModeNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkCoverageModulationModeNV))_fn)(commandBuffer, coverageModulationMode); else VFLVkLogMissing("vkCmdSetCoverageModulationModeNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetCoverageModulationTableEnableNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 coverageModulationTableEnable; vfl_vk_r_bytes(r, &coverageModulationTableEnable, (uint32_t)sizeof(coverageModulationTableEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetCoverageModulationTableEnableNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageModulationTableEnableNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageModulationTableEnableNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, coverageModulationTableEnable); else VFLVkLogMissing("vkCmdSetCoverageModulationTableEnableNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetCoverageModulationTableNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t coverageModulationTableCount; vfl_vk_r_bytes(r, &coverageModulationTableCount, (uint32_t)sizeof(coverageModulationTableCount));
    uint32_t _pCoverageModulationTable_n; vfl_vk_r_u32(r, &_pCoverageModulationTable_n);
    float *pCoverageModulationTable = NULL;
    if (_pCoverageModulationTable_n) { pCoverageModulationTable = malloc(_pCoverageModulationTable_n * sizeof(float)); vfl_vk_r_bytes(r, pCoverageModulationTable, _pCoverageModulationTable_n * (uint32_t)sizeof(float)); }
    void *_fn = VFLVkGenLookup("vkCmdSetCoverageModulationTableNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageModulationTableNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageModulationTableNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const float*))_fn)(commandBuffer, coverageModulationTableCount, pCoverageModulationTable); else VFLVkLogMissing("vkCmdSetCoverageModulationTableNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetShadingRateImageEnableNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 shadingRateImageEnable; vfl_vk_r_bytes(r, &shadingRateImageEnable, (uint32_t)sizeof(shadingRateImageEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetShadingRateImageEnableNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetShadingRateImageEnableNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetShadingRateImageEnableNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, shadingRateImageEnable); else VFLVkLogMissing("vkCmdSetShadingRateImageEnableNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetCoverageReductionModeNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkCoverageReductionModeNV coverageReductionMode; vfl_vk_r_bytes(r, &coverageReductionMode, (uint32_t)sizeof(coverageReductionMode));
    void *_fn = VFLVkGenLookup("vkCmdSetCoverageReductionModeNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageReductionModeNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetCoverageReductionModeNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkCoverageReductionModeNV))_fn)(commandBuffer, coverageReductionMode); else VFLVkLogMissing("vkCmdSetCoverageReductionModeNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetRepresentativeFragmentTestEnableNV(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 representativeFragmentTestEnable; vfl_vk_r_bytes(r, &representativeFragmentTestEnable, (uint32_t)sizeof(representativeFragmentTestEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetRepresentativeFragmentTestEnableNV");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRepresentativeFragmentTestEnableNV: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRepresentativeFragmentTestEnableNV: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, representativeFragmentTestEnable); else VFLVkLogMissing("vkCmdSetRepresentativeFragmentTestEnableNV");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreatePrivateDataSlot(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkPrivateDataSlotCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkPrivateDataSlotCreateInfo(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pPrivateDataSlot_id = 0; vfl_vk_r_u64(r, &_pPrivateDataSlot_id);
    VkPrivateDataSlot pPrivateDataSlot = (VkPrivateDataSlot)0;
    void *_fn = VFLVkGenLookup("vkCreatePrivateDataSlot");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePrivateDataSlot: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreatePrivateDataSlot: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPrivateDataSlotCreateInfo*, const VkAllocationCallbacks*, VkPrivateDataSlot*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pPrivateDataSlot); else VFLVkLogMissing("vkCreatePrivateDataSlot");
    if ((int)_ret < 0) VFLVkLogError("vkCreatePrivateDataSlot", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pPrivateDataSlot_id, (uint64_t)pPrivateDataSlot);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyPrivateDataSlot(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _privateDataSlot_id; vfl_vk_r_u64(r, &_privateDataSlot_id);
    VkPrivateDataSlot privateDataSlot = (VkPrivateDataSlot)VFLVkMirrorGet(_privateDataSlot_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyPrivateDataSlot");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPrivateDataSlot: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _privateDataSlot_id && !privateDataSlot) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyPrivateDataSlot: handle mirror miss (privateDataSlot=%llu)", (unsigned long long)_privateDataSlot_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPrivateDataSlot, const VkAllocationCallbacks*))_fn)(device, privateDataSlot, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyPrivateDataSlot");
    if ((int)_ret >= 0) VFLVkMirrorDel(_privateDataSlot_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkSetPrivateData(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    VkObjectType objectType; vfl_vk_r_bytes(r, &objectType, (uint32_t)sizeof(objectType));
    uint64_t objectHandle; vfl_vk_r_bytes(r, &objectHandle, (uint32_t)sizeof(objectHandle));
    uint64_t _privateDataSlot_id; vfl_vk_r_u64(r, &_privateDataSlot_id);
    VkPrivateDataSlot privateDataSlot = (VkPrivateDataSlot)VFLVkMirrorGet(_privateDataSlot_id);
    uint64_t data; vfl_vk_r_bytes(r, &data, (uint32_t)sizeof(data));
    void *_fn = VFLVkGenLookup("vkSetPrivateData");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetPrivateData: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetPrivateData: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _privateDataSlot_id && !privateDataSlot) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetPrivateData: handle mirror miss (privateDataSlot=%llu)", (unsigned long long)_privateDataSlot_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkObjectType, uint64_t, VkPrivateDataSlot, uint64_t))_fn)(device, objectType, objectHandle, privateDataSlot, data); else VFLVkLogMissing("vkSetPrivateData");
    if ((int)_ret < 0) VFLVkLogError("vkSetPrivateData", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPrivateData(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    VkObjectType objectType; vfl_vk_r_bytes(r, &objectType, (uint32_t)sizeof(objectType));
    uint64_t objectHandle; vfl_vk_r_bytes(r, &objectHandle, (uint32_t)sizeof(objectHandle));
    uint64_t _privateDataSlot_id; vfl_vk_r_u64(r, &_privateDataSlot_id);
    VkPrivateDataSlot privateDataSlot = (VkPrivateDataSlot)VFLVkMirrorGet(_privateDataSlot_id);
    uint64_t _pData_v; vfl_vk_r_bytes(r, &_pData_v, (uint32_t)sizeof(_pData_v));
    uint64_t *pData = &_pData_v;
    void *_fn = VFLVkGenLookup("vkGetPrivateData");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPrivateData: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPrivateData: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _privateDataSlot_id && !privateDataSlot) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPrivateData: handle mirror miss (privateDataSlot=%llu)", (unsigned long long)_privateDataSlot_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkObjectType, uint64_t, VkPrivateDataSlot, uint64_t*))_fn)(device, objectType, objectHandle, privateDataSlot, pData); else VFLVkLogMissing("vkGetPrivateData");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pData) vfl_vk_w_bytes(w, pData, (uint32_t)sizeof(*pData));
}
static void vfl_vk_disp_vkCmdCopyBuffer2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyBufferInfo_present; vfl_vk_r_u32(r, &_pCopyBufferInfo_present);
    VkCopyBufferInfo2 pCopyBufferInfo; memset(&pCopyBufferInfo, 0, sizeof(pCopyBufferInfo));
    if (_pCopyBufferInfo_present) vfl_vk_unpack_VkCopyBufferInfo2(r, &pCopyBufferInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyBuffer2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBuffer2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBuffer2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyBufferInfo2*))_fn)(commandBuffer, &pCopyBufferInfo); else VFLVkLogMissing("vkCmdCopyBuffer2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyImage2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyImageInfo_present; vfl_vk_r_u32(r, &_pCopyImageInfo_present);
    VkCopyImageInfo2 pCopyImageInfo; memset(&pCopyImageInfo, 0, sizeof(pCopyImageInfo));
    if (_pCopyImageInfo_present) vfl_vk_unpack_VkCopyImageInfo2(r, &pCopyImageInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyImage2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImage2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImage2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyImageInfo2*))_fn)(commandBuffer, &pCopyImageInfo); else VFLVkLogMissing("vkCmdCopyImage2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBlitImage2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pBlitImageInfo_present; vfl_vk_r_u32(r, &_pBlitImageInfo_present);
    VkBlitImageInfo2 pBlitImageInfo; memset(&pBlitImageInfo, 0, sizeof(pBlitImageInfo));
    if (_pBlitImageInfo_present) vfl_vk_unpack_VkBlitImageInfo2(r, &pBlitImageInfo);
    void *_fn = VFLVkGenLookup("vkCmdBlitImage2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBlitImage2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBlitImage2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkBlitImageInfo2*))_fn)(commandBuffer, &pBlitImageInfo); else VFLVkLogMissing("vkCmdBlitImage2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyBufferToImage2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyBufferToImageInfo_present; vfl_vk_r_u32(r, &_pCopyBufferToImageInfo_present);
    VkCopyBufferToImageInfo2 pCopyBufferToImageInfo; memset(&pCopyBufferToImageInfo, 0, sizeof(pCopyBufferToImageInfo));
    if (_pCopyBufferToImageInfo_present) vfl_vk_unpack_VkCopyBufferToImageInfo2(r, &pCopyBufferToImageInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyBufferToImage2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBufferToImage2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyBufferToImage2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyBufferToImageInfo2*))_fn)(commandBuffer, &pCopyBufferToImageInfo); else VFLVkLogMissing("vkCmdCopyBufferToImage2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyImageToBuffer2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyImageToBufferInfo_present; vfl_vk_r_u32(r, &_pCopyImageToBufferInfo_present);
    VkCopyImageToBufferInfo2 pCopyImageToBufferInfo; memset(&pCopyImageToBufferInfo, 0, sizeof(pCopyImageToBufferInfo));
    if (_pCopyImageToBufferInfo_present) vfl_vk_unpack_VkCopyImageToBufferInfo2(r, &pCopyImageToBufferInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyImageToBuffer2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToBuffer2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToBuffer2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyImageToBufferInfo2*))_fn)(commandBuffer, &pCopyImageToBufferInfo); else VFLVkLogMissing("vkCmdCopyImageToBuffer2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdResolveImage2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pResolveImageInfo_present; vfl_vk_r_u32(r, &_pResolveImageInfo_present);
    VkResolveImageInfo2 pResolveImageInfo; memset(&pResolveImageInfo, 0, sizeof(pResolveImageInfo));
    if (_pResolveImageInfo_present) vfl_vk_unpack_VkResolveImageInfo2(r, &pResolveImageInfo);
    void *_fn = VFLVkGenLookup("vkCmdResolveImage2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResolveImage2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResolveImage2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkResolveImageInfo2*))_fn)(commandBuffer, &pResolveImageInfo); else VFLVkLogMissing("vkCmdResolveImage2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceRefreshableObjectTypesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pRefreshableObjectTypeCount_v; vfl_vk_r_bytes(r, &_pRefreshableObjectTypeCount_v, (uint32_t)sizeof(_pRefreshableObjectTypeCount_v));
    uint32_t *pRefreshableObjectTypeCount = &_pRefreshableObjectTypeCount_v;
    uint32_t _pRefreshableObjectTypes_n; vfl_vk_r_u32(r, &_pRefreshableObjectTypes_n);
    VkObjectType *pRefreshableObjectTypes = NULL;
    if (_pRefreshableObjectTypes_n) { pRefreshableObjectTypes = malloc(_pRefreshableObjectTypes_n * sizeof(VkObjectType)); vfl_vk_r_bytes(r, pRefreshableObjectTypes, _pRefreshableObjectTypes_n * (uint32_t)sizeof(VkObjectType)); }
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceRefreshableObjectTypesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceRefreshableObjectTypesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkObjectType*))_fn)(physicalDevice, pRefreshableObjectTypeCount, pRefreshableObjectTypes); else VFLVkLogMissing("vkGetPhysicalDeviceRefreshableObjectTypesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceRefreshableObjectTypesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pRefreshableObjectTypeCount) vfl_vk_w_bytes(w, pRefreshableObjectTypeCount, (uint32_t)sizeof(*pRefreshableObjectTypeCount));
    if (pRefreshableObjectTypes) vfl_vk_w_bytes(w, pRefreshableObjectTypes, (uint32_t)sizeof(*pRefreshableObjectTypes));
}
static void vfl_vk_disp_vkCmdSetFragmentShadingRateKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pFragmentSize_present; vfl_vk_r_u32(r, &_pFragmentSize_present);
    VkExtent2D pFragmentSize; memset(&pFragmentSize, 0, sizeof(pFragmentSize));
    if (_pFragmentSize_present) vfl_vk_unpack_VkExtent2D(r, &pFragmentSize);
    VkFragmentShadingRateCombinerOpKHR _combinerOps_v; vfl_vk_r_bytes(r, &_combinerOps_v, (uint32_t)sizeof(_combinerOps_v));
    VkFragmentShadingRateCombinerOpKHR *combinerOps = &_combinerOps_v;
    void *_fn = VFLVkGenLookup("vkCmdSetFragmentShadingRateKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetFragmentShadingRateKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetFragmentShadingRateKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkExtent2D*, const VkFragmentShadingRateCombinerOpKHR*))_fn)(commandBuffer, &pFragmentSize, combinerOps); else VFLVkLogMissing("vkCmdSetFragmentShadingRateKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceFragmentShadingRatesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pFragmentShadingRateCount_v; vfl_vk_r_bytes(r, &_pFragmentShadingRateCount_v, (uint32_t)sizeof(_pFragmentShadingRateCount_v));
    uint32_t *pFragmentShadingRateCount = &_pFragmentShadingRateCount_v;
    uint32_t _pFragmentShadingRates_n; vfl_vk_r_u32(r, &_pFragmentShadingRates_n);
    if (_pFragmentShadingRates_n > 4096) _pFragmentShadingRates_n = 0;   /* 容量上限保护 */
    VkPhysicalDeviceFragmentShadingRateKHR *pFragmentShadingRates = NULL;
    if (_pFragmentShadingRates_n) pFragmentShadingRates = calloc(_pFragmentShadingRates_n, sizeof(VkPhysicalDeviceFragmentShadingRateKHR));
    if (!pFragmentShadingRates && pFragmentShadingRateCount) *pFragmentShadingRateCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceFragmentShadingRatesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceFragmentShadingRatesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkPhysicalDeviceFragmentShadingRateKHR*))_fn)(physicalDevice, pFragmentShadingRateCount, pFragmentShadingRates); else VFLVkLogMissing("vkGetPhysicalDeviceFragmentShadingRatesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceFragmentShadingRatesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pFragmentShadingRateCount) vfl_vk_w_bytes(w, pFragmentShadingRateCount, (uint32_t)sizeof(*pFragmentShadingRateCount));
    { uint32_t _n = (uint32_t)((*pFragmentShadingRateCount)); if (_n > _pFragmentShadingRates_n) _n = _pFragmentShadingRates_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPhysicalDeviceFragmentShadingRateKHR(w, &pFragmentShadingRates[_i]); }
}
static void vfl_vk_disp_vkCmdSetVertexInputEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t vertexBindingDescriptionCount; vfl_vk_r_bytes(r, &vertexBindingDescriptionCount, (uint32_t)sizeof(vertexBindingDescriptionCount));
    uint32_t _pVertexBindingDescriptions_n; vfl_vk_r_u32(r, &_pVertexBindingDescriptions_n);
    if (_pVertexBindingDescriptions_n > 4096) _pVertexBindingDescriptions_n = 0;   /* 容量上限保护 */
    VkVertexInputBindingDescription2EXT *pVertexBindingDescriptions = NULL;
    if (_pVertexBindingDescriptions_n) { pVertexBindingDescriptions = calloc(_pVertexBindingDescriptions_n, sizeof(VkVertexInputBindingDescription2EXT)); for (uint32_t _i = 0; _i < _pVertexBindingDescriptions_n; ++_i) vfl_vk_unpack_VkVertexInputBindingDescription2EXT(r, &pVertexBindingDescriptions[_i]); }
    uint32_t vertexAttributeDescriptionCount; vfl_vk_r_bytes(r, &vertexAttributeDescriptionCount, (uint32_t)sizeof(vertexAttributeDescriptionCount));
    uint32_t _pVertexAttributeDescriptions_n; vfl_vk_r_u32(r, &_pVertexAttributeDescriptions_n);
    if (_pVertexAttributeDescriptions_n > 4096) _pVertexAttributeDescriptions_n = 0;   /* 容量上限保护 */
    VkVertexInputAttributeDescription2EXT *pVertexAttributeDescriptions = NULL;
    if (_pVertexAttributeDescriptions_n) { pVertexAttributeDescriptions = calloc(_pVertexAttributeDescriptions_n, sizeof(VkVertexInputAttributeDescription2EXT)); for (uint32_t _i = 0; _i < _pVertexAttributeDescriptions_n; ++_i) vfl_vk_unpack_VkVertexInputAttributeDescription2EXT(r, &pVertexAttributeDescriptions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetVertexInputEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetVertexInputEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetVertexInputEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkVertexInputBindingDescription2EXT*, uint32_t, const VkVertexInputAttributeDescription2EXT*))_fn)(commandBuffer, vertexBindingDescriptionCount, pVertexBindingDescriptions, vertexAttributeDescriptionCount, pVertexAttributeDescriptions); else VFLVkLogMissing("vkCmdSetVertexInputEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetColorWriteEnableEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t attachmentCount; vfl_vk_r_bytes(r, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    uint32_t _pColorWriteEnables_n; vfl_vk_r_u32(r, &_pColorWriteEnables_n);
    VkBool32 *pColorWriteEnables = NULL;
    if (_pColorWriteEnables_n) { pColorWriteEnables = malloc(_pColorWriteEnables_n * sizeof(VkBool32)); vfl_vk_r_bytes(r, pColorWriteEnables, _pColorWriteEnables_n * (uint32_t)sizeof(VkBool32)); }
    void *_fn = VFLVkGenLookup("vkCmdSetColorWriteEnableEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorWriteEnableEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetColorWriteEnableEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkBool32*))_fn)(commandBuffer, attachmentCount, pColorWriteEnables); else VFLVkLogMissing("vkCmdSetColorWriteEnableEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetEvent2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    uint32_t _pDependencyInfo_present; vfl_vk_r_u32(r, &_pDependencyInfo_present);
    VkDependencyInfo pDependencyInfo; memset(&pDependencyInfo, 0, sizeof(pDependencyInfo));
    if (_pDependencyInfo_present) vfl_vk_unpack_VkDependencyInfo(r, &pDependencyInfo);
    void *_fn = VFLVkGenLookup("vkCmdSetEvent2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetEvent2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetEvent2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetEvent2: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkEvent, const VkDependencyInfo*))_fn)(commandBuffer, event, &pDependencyInfo); else VFLVkLogMissing("vkCmdSetEvent2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdResetEvent2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    VkPipelineStageFlags2 stageMask; vfl_vk_r_bytes(r, &stageMask, (uint32_t)sizeof(stageMask));
    void *_fn = VFLVkGenLookup("vkCmdResetEvent2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetEvent2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetEvent2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _event_id && !event) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdResetEvent2: handle mirror miss (event=%llu)", (unsigned long long)_event_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkEvent, VkPipelineStageFlags2))_fn)(commandBuffer, event, stageMask); else VFLVkLogMissing("vkCmdResetEvent2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdWaitEvents2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t eventCount; vfl_vk_r_bytes(r, &eventCount, (uint32_t)sizeof(eventCount));
    uint32_t _pEvents_n; vfl_vk_r_u32(r, &_pEvents_n);
    uint64_t _pEvents_ids[1024]; VkEvent _pEvents_arr[1024];
    if (_pEvents_n > 1024) _pEvents_n = 1024;
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) { vfl_vk_r_u64(r, &_pEvents_ids[_i]); _pEvents_arr[_i] = (VkEvent)VFLVkMirrorGet(_pEvents_ids[_i]); }
    uint32_t _pDependencyInfos_n; vfl_vk_r_u32(r, &_pDependencyInfos_n);
    if (_pDependencyInfos_n > 4096) _pDependencyInfos_n = 0;   /* 容量上限保护 */
    VkDependencyInfo *pDependencyInfos = NULL;
    if (_pDependencyInfos_n) { pDependencyInfos = calloc(_pDependencyInfos_n, sizeof(VkDependencyInfo)); for (uint32_t _i = 0; _i < _pDependencyInfos_n; ++_i) vfl_vk_unpack_VkDependencyInfo(r, &pDependencyInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdWaitEvents2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWaitEvents2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWaitEvents2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pEvents_n; ++_i) if (_pEvents_ids[_i] && !_pEvents_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWaitEvents2: handle mirror miss (pEvents[%u]=%llu)", _i, (unsigned long long)_pEvents_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkEvent*, const VkDependencyInfo*))_fn)(commandBuffer, eventCount, _pEvents_arr, pDependencyInfos); else VFLVkLogMissing("vkCmdWaitEvents2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdPipelineBarrier2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pDependencyInfo_present; vfl_vk_r_u32(r, &_pDependencyInfo_present);
    VkDependencyInfo pDependencyInfo; memset(&pDependencyInfo, 0, sizeof(pDependencyInfo));
    if (_pDependencyInfo_present) vfl_vk_unpack_VkDependencyInfo(r, &pDependencyInfo);
    void *_fn = VFLVkGenLookup("vkCmdPipelineBarrier2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPipelineBarrier2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPipelineBarrier2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDependencyInfo*))_fn)(commandBuffer, &pDependencyInfo); else VFLVkLogMissing("vkCmdPipelineBarrier2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkQueueSubmit2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _queue_id; vfl_vk_r_u64(r, &_queue_id);
    VkQueue queue = (VkQueue)VFLVkMirrorGet(_queue_id);
    uint32_t submitCount; vfl_vk_r_bytes(r, &submitCount, (uint32_t)sizeof(submitCount));
    uint32_t _pSubmits_n; vfl_vk_r_u32(r, &_pSubmits_n);
    if (_pSubmits_n > 4096) _pSubmits_n = 0;   /* 容量上限保护 */
    VkSubmitInfo2 *pSubmits = NULL;
    if (_pSubmits_n) { pSubmits = calloc(_pSubmits_n, sizeof(VkSubmitInfo2)); for (uint32_t _i = 0; _i < _pSubmits_n; ++_i) vfl_vk_unpack_VkSubmitInfo2(r, &pSubmits[_i]); }
    uint64_t _fence_id; vfl_vk_r_u64(r, &_fence_id);
    VkFence fence = (VkFence)VFLVkMirrorGet(_fence_id);
    void *_fn = VFLVkGenLookup("vkQueueSubmit2");
    if (_fn && !_queue_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueSubmit2: null handle (queue)"); _fn = NULL; }
    if (_fn && _queue_id && !queue) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueSubmit2: handle mirror miss (queue=%llu)", (unsigned long long)_queue_id); _fn = NULL; }
    if (_fn && _fence_id && !fence) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkQueueSubmit2: handle mirror miss (fence=%llu)", (unsigned long long)_fence_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkQueue, uint32_t, const VkSubmitInfo2*, VkFence))_fn)(queue, submitCount, pSubmits, fence); else VFLVkLogMissing("vkQueueSubmit2");
    if ((int)_ret < 0) VFLVkLogError("vkQueueSubmit2", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdWriteTimestamp2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPipelineStageFlags2 stage; vfl_vk_r_bytes(r, &stage, (uint32_t)sizeof(stage));
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t query; vfl_vk_r_bytes(r, &query, (uint32_t)sizeof(query));
    void *_fn = VFLVkGenLookup("vkCmdWriteTimestamp2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteTimestamp2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteTimestamp2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteTimestamp2: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineStageFlags2, VkQueryPool, uint32_t))_fn)(commandBuffer, stage, queryPool, query); else VFLVkLogMissing("vkCmdWriteTimestamp2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCopyMemoryToImage(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCopyMemoryToImageInfo_present; vfl_vk_r_u32(r, &_pCopyMemoryToImageInfo_present);
    VkCopyMemoryToImageInfo pCopyMemoryToImageInfo; memset(&pCopyMemoryToImageInfo, 0, sizeof(pCopyMemoryToImageInfo));
    if (_pCopyMemoryToImageInfo_present) vfl_vk_unpack_VkCopyMemoryToImageInfo(r, &pCopyMemoryToImageInfo);
    void *_fn = VFLVkGenLookup("vkCopyMemoryToImage");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCopyMemoryToImage: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCopyMemoryToImage: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkCopyMemoryToImageInfo*))_fn)(device, &pCopyMemoryToImageInfo); else VFLVkLogMissing("vkCopyMemoryToImage");
    if ((int)_ret < 0) VFLVkLogError("vkCopyMemoryToImage", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCopyImageToMemory(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCopyImageToMemoryInfo_present; vfl_vk_r_u32(r, &_pCopyImageToMemoryInfo_present);
    VkCopyImageToMemoryInfo pCopyImageToMemoryInfo; memset(&pCopyImageToMemoryInfo, 0, sizeof(pCopyImageToMemoryInfo));
    if (_pCopyImageToMemoryInfo_present) vfl_vk_unpack_VkCopyImageToMemoryInfo(r, &pCopyImageToMemoryInfo);
    void *_fn = VFLVkGenLookup("vkCopyImageToMemory");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCopyImageToMemory: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCopyImageToMemory: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkCopyImageToMemoryInfo*))_fn)(device, &pCopyImageToMemoryInfo); else VFLVkLogMissing("vkCopyImageToMemory");
    if ((int)_ret < 0) VFLVkLogError("vkCopyImageToMemory", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCopyImageToImage(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCopyImageToImageInfo_present; vfl_vk_r_u32(r, &_pCopyImageToImageInfo_present);
    VkCopyImageToImageInfo pCopyImageToImageInfo; memset(&pCopyImageToImageInfo, 0, sizeof(pCopyImageToImageInfo));
    if (_pCopyImageToImageInfo_present) vfl_vk_unpack_VkCopyImageToImageInfo(r, &pCopyImageToImageInfo);
    void *_fn = VFLVkGenLookup("vkCopyImageToImage");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCopyImageToImage: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCopyImageToImage: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkCopyImageToImageInfo*))_fn)(device, &pCopyImageToImageInfo); else VFLVkLogMissing("vkCopyImageToImage");
    if ((int)_ret < 0) VFLVkLogError("vkCopyImageToImage", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkTransitionImageLayout(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t transitionCount; vfl_vk_r_bytes(r, &transitionCount, (uint32_t)sizeof(transitionCount));
    uint32_t _pTransitions_n; vfl_vk_r_u32(r, &_pTransitions_n);
    if (_pTransitions_n > 4096) _pTransitions_n = 0;   /* 容量上限保护 */
    VkHostImageLayoutTransitionInfo *pTransitions = NULL;
    if (_pTransitions_n) { pTransitions = calloc(_pTransitions_n, sizeof(VkHostImageLayoutTransitionInfo)); for (uint32_t _i = 0; _i < _pTransitions_n; ++_i) vfl_vk_unpack_VkHostImageLayoutTransitionInfo(r, &pTransitions[_i]); }
    void *_fn = VFLVkGenLookup("vkTransitionImageLayout");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkTransitionImageLayout: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkTransitionImageLayout: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkHostImageLayoutTransitionInfo*))_fn)(device, transitionCount, pTransitions); else VFLVkLogMissing("vkTransitionImageLayout");
    if ((int)_ret < 0) VFLVkLogError("vkTransitionImageLayout", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceVideoCapabilitiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pVideoProfile_present; vfl_vk_r_u32(r, &_pVideoProfile_present);
    VkVideoProfileInfoKHR pVideoProfile; memset(&pVideoProfile, 0, sizeof(pVideoProfile));
    if (_pVideoProfile_present) vfl_vk_unpack_VkVideoProfileInfoKHR(r, &pVideoProfile);
    uint32_t _pCapabilities_present; vfl_vk_r_u32(r, &_pCapabilities_present);
    VkVideoCapabilitiesKHR pCapabilities; memset(&pCapabilities, 0, sizeof(pCapabilities));
    if (_pCapabilities_present) vfl_vk_unpack_VkVideoCapabilitiesKHR(r, &pCapabilities);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceVideoCapabilitiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceVideoCapabilitiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, const VkVideoProfileInfoKHR*, VkVideoCapabilitiesKHR*))_fn)(physicalDevice, &pVideoProfile, &pCapabilities); else VFLVkLogMissing("vkGetPhysicalDeviceVideoCapabilitiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceVideoCapabilitiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkVideoCapabilitiesKHR(w, &pCapabilities);
}
static void vfl_vk_disp_vkGetPhysicalDeviceVideoFormatPropertiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pVideoFormatInfo_present; vfl_vk_r_u32(r, &_pVideoFormatInfo_present);
    VkPhysicalDeviceVideoFormatInfoKHR pVideoFormatInfo; memset(&pVideoFormatInfo, 0, sizeof(pVideoFormatInfo));
    if (_pVideoFormatInfo_present) vfl_vk_unpack_VkPhysicalDeviceVideoFormatInfoKHR(r, &pVideoFormatInfo);
    uint32_t _pVideoFormatPropertyCount_v; vfl_vk_r_bytes(r, &_pVideoFormatPropertyCount_v, (uint32_t)sizeof(_pVideoFormatPropertyCount_v));
    uint32_t *pVideoFormatPropertyCount = &_pVideoFormatPropertyCount_v;
    uint32_t _pVideoFormatProperties_n; vfl_vk_r_u32(r, &_pVideoFormatProperties_n);
    if (_pVideoFormatProperties_n > 4096) _pVideoFormatProperties_n = 0;   /* 容量上限保护 */
    VkVideoFormatPropertiesKHR *pVideoFormatProperties = NULL;
    if (_pVideoFormatProperties_n) pVideoFormatProperties = calloc(_pVideoFormatProperties_n, sizeof(VkVideoFormatPropertiesKHR));
    if (!pVideoFormatProperties && pVideoFormatPropertyCount) *pVideoFormatPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceVideoFormatPropertiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceVideoFormatPropertiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, const VkPhysicalDeviceVideoFormatInfoKHR*, uint32_t*, VkVideoFormatPropertiesKHR*))_fn)(physicalDevice, &pVideoFormatInfo, pVideoFormatPropertyCount, pVideoFormatProperties); else VFLVkLogMissing("vkGetPhysicalDeviceVideoFormatPropertiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceVideoFormatPropertiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pVideoFormatPropertyCount) vfl_vk_w_bytes(w, pVideoFormatPropertyCount, (uint32_t)sizeof(*pVideoFormatPropertyCount));
    { uint32_t _n = (uint32_t)((*pVideoFormatPropertyCount)); if (_n > _pVideoFormatProperties_n) _n = _pVideoFormatProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkVideoFormatPropertiesKHR(w, &pVideoFormatProperties[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pQualityLevelInfo_present; vfl_vk_r_u32(r, &_pQualityLevelInfo_present);
    VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR pQualityLevelInfo; memset(&pQualityLevelInfo, 0, sizeof(pQualityLevelInfo));
    if (_pQualityLevelInfo_present) vfl_vk_unpack_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR(r, &pQualityLevelInfo);
    uint32_t _pQualityLevelProperties_present; vfl_vk_r_u32(r, &_pQualityLevelProperties_present);
    VkVideoEncodeQualityLevelPropertiesKHR pQualityLevelProperties; memset(&pQualityLevelProperties, 0, sizeof(pQualityLevelProperties));
    if (_pQualityLevelProperties_present) vfl_vk_unpack_VkVideoEncodeQualityLevelPropertiesKHR(r, &pQualityLevelProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, const VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR*, VkVideoEncodeQualityLevelPropertiesKHR*))_fn)(physicalDevice, &pQualityLevelInfo, &pQualityLevelProperties); else VFLVkLogMissing("vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkVideoEncodeQualityLevelPropertiesKHR(w, &pQualityLevelProperties);
}
static void vfl_vk_disp_vkCreateVideoSessionKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkVideoSessionCreateInfoKHR pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkVideoSessionCreateInfoKHR(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pVideoSession_id = 0; vfl_vk_r_u64(r, &_pVideoSession_id);
    VkVideoSessionKHR pVideoSession = (VkVideoSessionKHR)0;
    void *_fn = VFLVkGenLookup("vkCreateVideoSessionKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateVideoSessionKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateVideoSessionKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkVideoSessionCreateInfoKHR*, const VkAllocationCallbacks*, VkVideoSessionKHR*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pVideoSession); else VFLVkLogMissing("vkCreateVideoSessionKHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreateVideoSessionKHR", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pVideoSession_id, (uint64_t)pVideoSession);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyVideoSessionKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _videoSession_id; vfl_vk_r_u64(r, &_videoSession_id);
    VkVideoSessionKHR videoSession = (VkVideoSessionKHR)VFLVkMirrorGet(_videoSession_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyVideoSessionKHR");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyVideoSessionKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _videoSession_id && !videoSession) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyVideoSessionKHR: handle mirror miss (videoSession=%llu)", (unsigned long long)_videoSession_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkVideoSessionKHR, const VkAllocationCallbacks*))_fn)(device, videoSession, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyVideoSessionKHR");
    if ((int)_ret >= 0) VFLVkMirrorDel(_videoSession_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateVideoSessionParametersKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkVideoSessionParametersCreateInfoKHR pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkVideoSessionParametersCreateInfoKHR(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pVideoSessionParameters_id = 0; vfl_vk_r_u64(r, &_pVideoSessionParameters_id);
    VkVideoSessionParametersKHR pVideoSessionParameters = (VkVideoSessionParametersKHR)0;
    void *_fn = VFLVkGenLookup("vkCreateVideoSessionParametersKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateVideoSessionParametersKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateVideoSessionParametersKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkVideoSessionParametersCreateInfoKHR*, const VkAllocationCallbacks*, VkVideoSessionParametersKHR*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pVideoSessionParameters); else VFLVkLogMissing("vkCreateVideoSessionParametersKHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreateVideoSessionParametersKHR", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pVideoSessionParameters_id, (uint64_t)pVideoSessionParameters);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkUpdateVideoSessionParametersKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _videoSessionParameters_id; vfl_vk_r_u64(r, &_videoSessionParameters_id);
    VkVideoSessionParametersKHR videoSessionParameters = (VkVideoSessionParametersKHR)VFLVkMirrorGet(_videoSessionParameters_id);
    uint32_t _pUpdateInfo_present; vfl_vk_r_u32(r, &_pUpdateInfo_present);
    VkVideoSessionParametersUpdateInfoKHR pUpdateInfo; memset(&pUpdateInfo, 0, sizeof(pUpdateInfo));
    if (_pUpdateInfo_present) vfl_vk_unpack_VkVideoSessionParametersUpdateInfoKHR(r, &pUpdateInfo);
    void *_fn = VFLVkGenLookup("vkUpdateVideoSessionParametersKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateVideoSessionParametersKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateVideoSessionParametersKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _videoSessionParameters_id && !videoSessionParameters) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUpdateVideoSessionParametersKHR: handle mirror miss (videoSessionParameters=%llu)", (unsigned long long)_videoSessionParameters_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkVideoSessionParametersKHR, const VkVideoSessionParametersUpdateInfoKHR*))_fn)(device, videoSessionParameters, &pUpdateInfo); else VFLVkLogMissing("vkUpdateVideoSessionParametersKHR");
    if ((int)_ret < 0) VFLVkLogError("vkUpdateVideoSessionParametersKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetEncodedVideoSessionParametersKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pVideoSessionParametersInfo_present; vfl_vk_r_u32(r, &_pVideoSessionParametersInfo_present);
    VkVideoEncodeSessionParametersGetInfoKHR pVideoSessionParametersInfo; memset(&pVideoSessionParametersInfo, 0, sizeof(pVideoSessionParametersInfo));
    if (_pVideoSessionParametersInfo_present) vfl_vk_unpack_VkVideoEncodeSessionParametersGetInfoKHR(r, &pVideoSessionParametersInfo);
    uint32_t _pFeedbackInfo_present; vfl_vk_r_u32(r, &_pFeedbackInfo_present);
    VkVideoEncodeSessionParametersFeedbackInfoKHR pFeedbackInfo; memset(&pFeedbackInfo, 0, sizeof(pFeedbackInfo));
    if (_pFeedbackInfo_present) vfl_vk_unpack_VkVideoEncodeSessionParametersFeedbackInfoKHR(r, &pFeedbackInfo);
    size_t _pDataSize_v; vfl_vk_r_bytes(r, &_pDataSize_v, (uint32_t)sizeof(_pDataSize_v));
    size_t *pDataSize = &_pDataSize_v;
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetEncodedVideoSessionParametersKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetEncodedVideoSessionParametersKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetEncodedVideoSessionParametersKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkVideoEncodeSessionParametersGetInfoKHR*, VkVideoEncodeSessionParametersFeedbackInfoKHR*, size_t*, void*))_fn)(device, &pVideoSessionParametersInfo, &pFeedbackInfo, pDataSize, pData); else VFLVkLogMissing("vkGetEncodedVideoSessionParametersKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetEncodedVideoSessionParametersKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkVideoEncodeSessionParametersFeedbackInfoKHR(w, &pFeedbackInfo);
    if (pDataSize) vfl_vk_w_bytes(w, pDataSize, (uint32_t)sizeof(*pDataSize));
}
static void vfl_vk_disp_vkDestroyVideoSessionParametersKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _videoSessionParameters_id; vfl_vk_r_u64(r, &_videoSessionParameters_id);
    VkVideoSessionParametersKHR videoSessionParameters = (VkVideoSessionParametersKHR)VFLVkMirrorGet(_videoSessionParameters_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyVideoSessionParametersKHR");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyVideoSessionParametersKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _videoSessionParameters_id && !videoSessionParameters) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyVideoSessionParametersKHR: handle mirror miss (videoSessionParameters=%llu)", (unsigned long long)_videoSessionParameters_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkVideoSessionParametersKHR, const VkAllocationCallbacks*))_fn)(device, videoSessionParameters, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyVideoSessionParametersKHR");
    if ((int)_ret >= 0) VFLVkMirrorDel(_videoSessionParameters_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetVideoSessionMemoryRequirementsKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _videoSession_id; vfl_vk_r_u64(r, &_videoSession_id);
    VkVideoSessionKHR videoSession = (VkVideoSessionKHR)VFLVkMirrorGet(_videoSession_id);
    uint32_t _pMemoryRequirementsCount_v; vfl_vk_r_bytes(r, &_pMemoryRequirementsCount_v, (uint32_t)sizeof(_pMemoryRequirementsCount_v));
    uint32_t *pMemoryRequirementsCount = &_pMemoryRequirementsCount_v;
    uint32_t _pMemoryRequirements_n; vfl_vk_r_u32(r, &_pMemoryRequirements_n);
    if (_pMemoryRequirements_n > 4096) _pMemoryRequirements_n = 0;   /* 容量上限保护 */
    VkVideoSessionMemoryRequirementsKHR *pMemoryRequirements = NULL;
    if (_pMemoryRequirements_n) pMemoryRequirements = calloc(_pMemoryRequirements_n, sizeof(VkVideoSessionMemoryRequirementsKHR));
    if (!pMemoryRequirements && pMemoryRequirementsCount) *pMemoryRequirementsCount = 0;
    void *_fn = VFLVkGenLookup("vkGetVideoSessionMemoryRequirementsKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetVideoSessionMemoryRequirementsKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetVideoSessionMemoryRequirementsKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _videoSession_id && !videoSession) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetVideoSessionMemoryRequirementsKHR: handle mirror miss (videoSession=%llu)", (unsigned long long)_videoSession_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkVideoSessionKHR, uint32_t*, VkVideoSessionMemoryRequirementsKHR*))_fn)(device, videoSession, pMemoryRequirementsCount, pMemoryRequirements); else VFLVkLogMissing("vkGetVideoSessionMemoryRequirementsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetVideoSessionMemoryRequirementsKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pMemoryRequirementsCount) vfl_vk_w_bytes(w, pMemoryRequirementsCount, (uint32_t)sizeof(*pMemoryRequirementsCount));
    { uint32_t _n = (uint32_t)((*pMemoryRequirementsCount)); if (_n > _pMemoryRequirements_n) _n = _pMemoryRequirements_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkVideoSessionMemoryRequirementsKHR(w, &pMemoryRequirements[_i]); }
}
static void vfl_vk_disp_vkBindVideoSessionMemoryKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _videoSession_id; vfl_vk_r_u64(r, &_videoSession_id);
    VkVideoSessionKHR videoSession = (VkVideoSessionKHR)VFLVkMirrorGet(_videoSession_id);
    uint32_t bindSessionMemoryInfoCount; vfl_vk_r_bytes(r, &bindSessionMemoryInfoCount, (uint32_t)sizeof(bindSessionMemoryInfoCount));
    uint32_t _pBindSessionMemoryInfos_n; vfl_vk_r_u32(r, &_pBindSessionMemoryInfos_n);
    if (_pBindSessionMemoryInfos_n > 4096) _pBindSessionMemoryInfos_n = 0;   /* 容量上限保护 */
    VkBindVideoSessionMemoryInfoKHR *pBindSessionMemoryInfos = NULL;
    if (_pBindSessionMemoryInfos_n) { pBindSessionMemoryInfos = calloc(_pBindSessionMemoryInfos_n, sizeof(VkBindVideoSessionMemoryInfoKHR)); for (uint32_t _i = 0; _i < _pBindSessionMemoryInfos_n; ++_i) vfl_vk_unpack_VkBindVideoSessionMemoryInfoKHR(r, &pBindSessionMemoryInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkBindVideoSessionMemoryKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindVideoSessionMemoryKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindVideoSessionMemoryKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _videoSession_id && !videoSession) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkBindVideoSessionMemoryKHR: handle mirror miss (videoSession=%llu)", (unsigned long long)_videoSession_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkVideoSessionKHR, uint32_t, const VkBindVideoSessionMemoryInfoKHR*))_fn)(device, videoSession, bindSessionMemoryInfoCount, pBindSessionMemoryInfos); else VFLVkLogMissing("vkBindVideoSessionMemoryKHR");
    if ((int)_ret < 0) VFLVkLogError("vkBindVideoSessionMemoryKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDecodeVideoKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pDecodeInfo_present; vfl_vk_r_u32(r, &_pDecodeInfo_present);
    VkVideoDecodeInfoKHR pDecodeInfo; memset(&pDecodeInfo, 0, sizeof(pDecodeInfo));
    if (_pDecodeInfo_present) vfl_vk_unpack_VkVideoDecodeInfoKHR(r, &pDecodeInfo);
    void *_fn = VFLVkGenLookup("vkCmdDecodeVideoKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDecodeVideoKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDecodeVideoKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkVideoDecodeInfoKHR*))_fn)(commandBuffer, &pDecodeInfo); else VFLVkLogMissing("vkCmdDecodeVideoKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginVideoCodingKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pBeginInfo_present; vfl_vk_r_u32(r, &_pBeginInfo_present);
    VkVideoBeginCodingInfoKHR pBeginInfo; memset(&pBeginInfo, 0, sizeof(pBeginInfo));
    if (_pBeginInfo_present) vfl_vk_unpack_VkVideoBeginCodingInfoKHR(r, &pBeginInfo);
    void *_fn = VFLVkGenLookup("vkCmdBeginVideoCodingKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginVideoCodingKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginVideoCodingKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkVideoBeginCodingInfoKHR*))_fn)(commandBuffer, &pBeginInfo); else VFLVkLogMissing("vkCmdBeginVideoCodingKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdControlVideoCodingKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCodingControlInfo_present; vfl_vk_r_u32(r, &_pCodingControlInfo_present);
    VkVideoCodingControlInfoKHR pCodingControlInfo; memset(&pCodingControlInfo, 0, sizeof(pCodingControlInfo));
    if (_pCodingControlInfo_present) vfl_vk_unpack_VkVideoCodingControlInfoKHR(r, &pCodingControlInfo);
    void *_fn = VFLVkGenLookup("vkCmdControlVideoCodingKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdControlVideoCodingKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdControlVideoCodingKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkVideoCodingControlInfoKHR*))_fn)(commandBuffer, &pCodingControlInfo); else VFLVkLogMissing("vkCmdControlVideoCodingKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndVideoCodingKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pEndCodingInfo_present; vfl_vk_r_u32(r, &_pEndCodingInfo_present);
    VkVideoEndCodingInfoKHR pEndCodingInfo; memset(&pEndCodingInfo, 0, sizeof(pEndCodingInfo));
    if (_pEndCodingInfo_present) vfl_vk_unpack_VkVideoEndCodingInfoKHR(r, &pEndCodingInfo);
    void *_fn = VFLVkGenLookup("vkCmdEndVideoCodingKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndVideoCodingKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndVideoCodingKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkVideoEndCodingInfoKHR*))_fn)(commandBuffer, &pEndCodingInfo); else VFLVkLogMissing("vkCmdEndVideoCodingKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEncodeVideoKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pEncodeInfo_present; vfl_vk_r_u32(r, &_pEncodeInfo_present);
    VkVideoEncodeInfoKHR pEncodeInfo; memset(&pEncodeInfo, 0, sizeof(pEncodeInfo));
    if (_pEncodeInfo_present) vfl_vk_unpack_VkVideoEncodeInfoKHR(r, &pEncodeInfo);
    void *_fn = VFLVkGenLookup("vkCmdEncodeVideoKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEncodeVideoKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEncodeVideoKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkVideoEncodeInfoKHR*))_fn)(commandBuffer, &pEncodeInfo); else VFLVkLogMissing("vkCmdEncodeVideoKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDescriptorSetLayoutSizeEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkDescriptorSetLayout layout = (VkDescriptorSetLayout)VFLVkMirrorGet(_layout_id);
    VkDeviceSize _pLayoutSizeInBytes_v; vfl_vk_r_bytes(r, &_pLayoutSizeInBytes_v, (uint32_t)sizeof(_pLayoutSizeInBytes_v));
    VkDeviceSize *pLayoutSizeInBytes = &_pLayoutSizeInBytes_v;
    void *_fn = VFLVkGenLookup("vkGetDescriptorSetLayoutSizeEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutSizeEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutSizeEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutSizeEXT: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorSetLayout, VkDeviceSize*))_fn)(device, layout, pLayoutSizeInBytes); else VFLVkLogMissing("vkGetDescriptorSetLayoutSizeEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pLayoutSizeInBytes) vfl_vk_w_bytes(w, pLayoutSizeInBytes, (uint32_t)sizeof(*pLayoutSizeInBytes));
}
static void vfl_vk_disp_vkGetDescriptorSetLayoutBindingOffsetEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkDescriptorSetLayout layout = (VkDescriptorSetLayout)VFLVkMirrorGet(_layout_id);
    uint32_t binding; vfl_vk_r_bytes(r, &binding, (uint32_t)sizeof(binding));
    VkDeviceSize _pOffset_v; vfl_vk_r_bytes(r, &_pOffset_v, (uint32_t)sizeof(_pOffset_v));
    VkDeviceSize *pOffset = &_pOffset_v;
    void *_fn = VFLVkGenLookup("vkGetDescriptorSetLayoutBindingOffsetEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutBindingOffsetEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutBindingOffsetEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorSetLayoutBindingOffsetEXT: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorSetLayout, uint32_t, VkDeviceSize*))_fn)(device, layout, binding, pOffset); else VFLVkLogMissing("vkGetDescriptorSetLayoutBindingOffsetEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pOffset) vfl_vk_w_bytes(w, pOffset, (uint32_t)sizeof(*pOffset));
}
static void vfl_vk_disp_vkGetDescriptorEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pDescriptorInfo_present; vfl_vk_r_u32(r, &_pDescriptorInfo_present);
    VkDescriptorGetInfoEXT pDescriptorInfo; memset(&pDescriptorInfo, 0, sizeof(pDescriptorInfo));
    if (_pDescriptorInfo_present) vfl_vk_unpack_VkDescriptorGetInfoEXT(r, &pDescriptorInfo);
    size_t dataSize; vfl_vk_r_bytes(r, &dataSize, (uint32_t)sizeof(dataSize));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pDescriptor = NULL;
    void *_fn = VFLVkGenLookup("vkGetDescriptorEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDescriptorEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDescriptorGetInfoEXT*, size_t, void*))_fn)(device, &pDescriptorInfo, dataSize, pDescriptor); else VFLVkLogMissing("vkGetDescriptorEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindDescriptorBuffersEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t bufferCount; vfl_vk_r_bytes(r, &bufferCount, (uint32_t)sizeof(bufferCount));
    uint32_t _pBindingInfos_n; vfl_vk_r_u32(r, &_pBindingInfos_n);
    if (_pBindingInfos_n > 4096) _pBindingInfos_n = 0;   /* 容量上限保护 */
    VkDescriptorBufferBindingInfoEXT *pBindingInfos = NULL;
    if (_pBindingInfos_n) { pBindingInfos = calloc(_pBindingInfos_n, sizeof(VkDescriptorBufferBindingInfoEXT)); for (uint32_t _i = 0; _i < _pBindingInfos_n; ++_i) vfl_vk_unpack_VkDescriptorBufferBindingInfoEXT(r, &pBindingInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdBindDescriptorBuffersEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorBuffersEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorBuffersEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkDescriptorBufferBindingInfoEXT*))_fn)(commandBuffer, bufferCount, pBindingInfos); else VFLVkLogMissing("vkCmdBindDescriptorBuffersEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDescriptorBufferOffsetsEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPipelineBindPoint pipelineBindPoint; vfl_vk_r_bytes(r, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkPipelineLayout layout = (VkPipelineLayout)VFLVkMirrorGet(_layout_id);
    uint32_t firstSet; vfl_vk_r_bytes(r, &firstSet, (uint32_t)sizeof(firstSet));
    uint32_t setCount; vfl_vk_r_bytes(r, &setCount, (uint32_t)sizeof(setCount));
    uint32_t _pBufferIndices_n; vfl_vk_r_u32(r, &_pBufferIndices_n);
    uint32_t *pBufferIndices = NULL;
    if (_pBufferIndices_n) { pBufferIndices = malloc(_pBufferIndices_n * sizeof(uint32_t)); vfl_vk_r_bytes(r, pBufferIndices, _pBufferIndices_n * (uint32_t)sizeof(uint32_t)); }
    uint32_t _pOffsets_n; vfl_vk_r_u32(r, &_pOffsets_n);
    VkDeviceSize *pOffsets = NULL;
    if (_pOffsets_n) { pOffsets = malloc(_pOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pOffsets, _pOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdSetDescriptorBufferOffsetsEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDescriptorBufferOffsetsEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDescriptorBufferOffsetsEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDescriptorBufferOffsetsEXT: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineBindPoint, VkPipelineLayout, uint32_t, uint32_t, const uint32_t*, const VkDeviceSize*))_fn)(commandBuffer, pipelineBindPoint, layout, firstSet, setCount, pBufferIndices, pOffsets); else VFLVkLogMissing("vkCmdSetDescriptorBufferOffsetsEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindDescriptorBufferEmbeddedSamplersEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPipelineBindPoint pipelineBindPoint; vfl_vk_r_bytes(r, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    uint64_t _layout_id; vfl_vk_r_u64(r, &_layout_id);
    VkPipelineLayout layout = (VkPipelineLayout)VFLVkMirrorGet(_layout_id);
    uint32_t set; vfl_vk_r_bytes(r, &set, (uint32_t)sizeof(set));
    void *_fn = VFLVkGenLookup("vkCmdBindDescriptorBufferEmbeddedSamplersEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorBufferEmbeddedSamplersEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorBufferEmbeddedSamplersEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _layout_id && !layout) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorBufferEmbeddedSamplersEXT: handle mirror miss (layout=%llu)", (unsigned long long)_layout_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineBindPoint, VkPipelineLayout, uint32_t))_fn)(commandBuffer, pipelineBindPoint, layout, set); else VFLVkLogMissing("vkCmdBindDescriptorBufferEmbeddedSamplersEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetBufferOpaqueCaptureDescriptorDataEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkBufferCaptureDescriptorDataInfoEXT pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkBufferCaptureDescriptorDataInfoEXT(r, &pInfo);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetBufferOpaqueCaptureDescriptorDataEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferOpaqueCaptureDescriptorDataEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetBufferOpaqueCaptureDescriptorDataEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkBufferCaptureDescriptorDataInfoEXT*, void*))_fn)(device, &pInfo, pData); else VFLVkLogMissing("vkGetBufferOpaqueCaptureDescriptorDataEXT");
    if ((int)_ret < 0) VFLVkLogError("vkGetBufferOpaqueCaptureDescriptorDataEXT", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetImageOpaqueCaptureDescriptorDataEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkImageCaptureDescriptorDataInfoEXT pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkImageCaptureDescriptorDataInfoEXT(r, &pInfo);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetImageOpaqueCaptureDescriptorDataEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageOpaqueCaptureDescriptorDataEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageOpaqueCaptureDescriptorDataEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkImageCaptureDescriptorDataInfoEXT*, void*))_fn)(device, &pInfo, pData); else VFLVkLogMissing("vkGetImageOpaqueCaptureDescriptorDataEXT");
    if ((int)_ret < 0) VFLVkLogError("vkGetImageOpaqueCaptureDescriptorDataEXT", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetImageViewOpaqueCaptureDescriptorDataEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkImageViewCaptureDescriptorDataInfoEXT pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkImageViewCaptureDescriptorDataInfoEXT(r, &pInfo);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetImageViewOpaqueCaptureDescriptorDataEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageViewOpaqueCaptureDescriptorDataEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageViewOpaqueCaptureDescriptorDataEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkImageViewCaptureDescriptorDataInfoEXT*, void*))_fn)(device, &pInfo, pData); else VFLVkLogMissing("vkGetImageViewOpaqueCaptureDescriptorDataEXT");
    if ((int)_ret < 0) VFLVkLogError("vkGetImageViewOpaqueCaptureDescriptorDataEXT", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetSamplerOpaqueCaptureDescriptorDataEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkSamplerCaptureDescriptorDataInfoEXT pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkSamplerCaptureDescriptorDataInfoEXT(r, &pInfo);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetSamplerOpaqueCaptureDescriptorDataEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSamplerOpaqueCaptureDescriptorDataEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetSamplerOpaqueCaptureDescriptorDataEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSamplerCaptureDescriptorDataInfoEXT*, void*))_fn)(device, &pInfo, pData); else VFLVkLogMissing("vkGetSamplerOpaqueCaptureDescriptorDataEXT");
    if ((int)_ret < 0) VFLVkLogError("vkGetSamplerOpaqueCaptureDescriptorDataEXT", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkAccelerationStructureCaptureDescriptorDataInfoEXT pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkAccelerationStructureCaptureDescriptorDataInfoEXT(r, &pInfo);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkAccelerationStructureCaptureDescriptorDataInfoEXT*, void*))_fn)(device, &pInfo, pData); else VFLVkLogMissing("vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT");
    if ((int)_ret < 0) VFLVkLogError("vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkSetDeviceMemoryPriorityEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _memory_id; vfl_vk_r_u64(r, &_memory_id);
    VkDeviceMemory memory = (VkDeviceMemory)VFLVkMirrorGet(_memory_id);
    float priority; vfl_vk_r_bytes(r, &priority, (uint32_t)sizeof(priority));
    void *_fn = VFLVkGenLookup("vkSetDeviceMemoryPriorityEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetDeviceMemoryPriorityEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetDeviceMemoryPriorityEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_memory_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetDeviceMemoryPriorityEXT: null handle (memory)"); _fn = NULL; }
    if (_fn && _memory_id && !memory) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkSetDeviceMemoryPriorityEXT: handle mirror miss (memory=%llu)", (unsigned long long)_memory_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDeviceMemory, float))_fn)(device, memory, priority); else VFLVkLogMissing("vkSetDeviceMemoryPriorityEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkWaitForPresent2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _swapchain_id; vfl_vk_r_u64(r, &_swapchain_id);
    VkSwapchainKHR swapchain = (VkSwapchainKHR)VFLVkMirrorGet(_swapchain_id);
    uint32_t _pPresentWait2Info_present; vfl_vk_r_u32(r, &_pPresentWait2Info_present);
    VkPresentWait2InfoKHR pPresentWait2Info; memset(&pPresentWait2Info, 0, sizeof(pPresentWait2Info));
    if (_pPresentWait2Info_present) vfl_vk_unpack_VkPresentWait2InfoKHR(r, &pPresentWait2Info);
    void *_fn = VFLVkGenLookup("vkWaitForPresent2KHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitForPresent2KHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitForPresent2KHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _swapchain_id && !swapchain) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitForPresent2KHR: handle mirror miss (swapchain=%llu)", (unsigned long long)_swapchain_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkSwapchainKHR, const VkPresentWait2InfoKHR*))_fn)(device, swapchain, &pPresentWait2Info); else VFLVkLogMissing("vkWaitForPresent2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkWaitForPresent2KHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkWaitForPresentKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _swapchain_id; vfl_vk_r_u64(r, &_swapchain_id);
    VkSwapchainKHR swapchain = (VkSwapchainKHR)VFLVkMirrorGet(_swapchain_id);
    uint64_t presentId; vfl_vk_r_bytes(r, &presentId, (uint32_t)sizeof(presentId));
    uint64_t timeout; vfl_vk_r_bytes(r, &timeout, (uint32_t)sizeof(timeout));
    void *_fn = VFLVkGenLookup("vkWaitForPresentKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitForPresentKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitForPresentKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _swapchain_id && !swapchain) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkWaitForPresentKHR: handle mirror miss (swapchain=%llu)", (unsigned long long)_swapchain_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkSwapchainKHR, uint64_t, uint64_t))_fn)(device, swapchain, presentId, timeout); else VFLVkLogMissing("vkWaitForPresentKHR");
    if ((int)_ret < 0) VFLVkLogError("vkWaitForPresentKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginRendering(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pRenderingInfo_present; vfl_vk_r_u32(r, &_pRenderingInfo_present);
    VkRenderingInfo pRenderingInfo; memset(&pRenderingInfo, 0, sizeof(pRenderingInfo));
    if (_pRenderingInfo_present) vfl_vk_unpack_VkRenderingInfo(r, &pRenderingInfo);
    void *_fn = VFLVkGenLookup("vkCmdBeginRendering");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginRendering: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginRendering: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderingInfo*))_fn)(commandBuffer, &pRenderingInfo); else VFLVkLogMissing("vkCmdBeginRendering");
    if (_pRenderingInfo_present && pRenderingInfo.colorAttachmentCount && pRenderingInfo.pColorAttachments) VFLVkSetLastColorImageId(VFLVkImageViewImage((uint64_t)pRenderingInfo.pColorAttachments[0].imageView));
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndRendering(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    void *_fn = VFLVkGenLookup("vkCmdEndRendering");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRendering: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRendering: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer))_fn)(commandBuffer); else VFLVkLogMissing("vkCmdEndRendering");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndRendering2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pRenderingEndInfo_present; vfl_vk_r_u32(r, &_pRenderingEndInfo_present);
    VkRenderingEndInfoKHR pRenderingEndInfo; memset(&pRenderingEndInfo, 0, sizeof(pRenderingEndInfo));
    if (_pRenderingEndInfo_present) vfl_vk_unpack_VkRenderingEndInfoKHR(r, &pRenderingEndInfo);
    void *_fn = VFLVkGenLookup("vkCmdEndRendering2KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRendering2KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndRendering2KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderingEndInfoKHR*))_fn)(commandBuffer, &pRenderingEndInfo); else VFLVkLogMissing("vkCmdEndRendering2KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetImageSubresourceLayout2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _image_id; vfl_vk_r_u64(r, &_image_id);
    VkImage image = (VkImage)VFLVkMirrorGet(_image_id);
    uint32_t _pSubresource_present; vfl_vk_r_u32(r, &_pSubresource_present);
    VkImageSubresource2 pSubresource; memset(&pSubresource, 0, sizeof(pSubresource));
    if (_pSubresource_present) vfl_vk_unpack_VkImageSubresource2(r, &pSubresource);
    uint32_t _pLayout_present; vfl_vk_r_u32(r, &_pLayout_present);
    VkSubresourceLayout2 pLayout; memset(&pLayout, 0, sizeof(pLayout));
    if (_pLayout_present) vfl_vk_unpack_VkSubresourceLayout2(r, &pLayout);
    void *_fn = VFLVkGenLookup("vkGetImageSubresourceLayout2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && !_image_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout2: null handle (image)"); _fn = NULL; }
    if (_fn && _image_id && !image) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetImageSubresourceLayout2: handle mirror miss (image=%llu)", (unsigned long long)_image_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkImage, const VkImageSubresource2*, VkSubresourceLayout2*))_fn)(device, image, &pSubresource, &pLayout); else VFLVkLogMissing("vkGetImageSubresourceLayout2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkSubresourceLayout2(w, &pLayout);
}
static void vfl_vk_disp_vkGetDeviceFaultReportsKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t timeout; vfl_vk_r_bytes(r, &timeout, (uint32_t)sizeof(timeout));
    uint32_t _pFaultCounts_v; vfl_vk_r_bytes(r, &_pFaultCounts_v, (uint32_t)sizeof(_pFaultCounts_v));
    uint32_t *pFaultCounts = &_pFaultCounts_v;
    uint32_t _pFaultInfo_n; vfl_vk_r_u32(r, &_pFaultInfo_n);
    if (_pFaultInfo_n > 4096) _pFaultInfo_n = 0;   /* 容量上限保护 */
    VkDeviceFaultInfoKHR *pFaultInfo = NULL;
    if (_pFaultInfo_n) pFaultInfo = calloc(_pFaultInfo_n, sizeof(VkDeviceFaultInfoKHR));
    if (!pFaultInfo && pFaultCounts) *pFaultCounts = 0;
    void *_fn = VFLVkGenLookup("vkGetDeviceFaultReportsKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceFaultReportsKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceFaultReportsKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint64_t, uint32_t*, VkDeviceFaultInfoKHR*))_fn)(device, timeout, pFaultCounts, pFaultInfo); else VFLVkLogMissing("vkGetDeviceFaultReportsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDeviceFaultReportsKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pFaultCounts) vfl_vk_w_bytes(w, pFaultCounts, (uint32_t)sizeof(*pFaultCounts));
    { uint32_t _n = (uint32_t)((*pFaultCounts)); if (_n > _pFaultInfo_n) _n = _pFaultInfo_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkDeviceFaultInfoKHR(w, &pFaultInfo[_i]); }
}
static void vfl_vk_disp_vkGetDeviceFaultDebugInfoKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pDebugInfo_present; vfl_vk_r_u32(r, &_pDebugInfo_present);
    VkDeviceFaultDebugInfoKHR pDebugInfo; memset(&pDebugInfo, 0, sizeof(pDebugInfo));
    if (_pDebugInfo_present) vfl_vk_unpack_VkDeviceFaultDebugInfoKHR(r, &pDebugInfo);
    void *_fn = VFLVkGenLookup("vkGetDeviceFaultDebugInfoKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceFaultDebugInfoKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceFaultDebugInfoKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDeviceFaultDebugInfoKHR*))_fn)(device, &pDebugInfo); else VFLVkLogMissing("vkGetDeviceFaultDebugInfoKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetDeviceFaultDebugInfoKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkDeviceFaultDebugInfoKHR(w, &pDebugInfo);
}
static void vfl_vk_disp_vkReleaseSwapchainImagesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pReleaseInfo_present; vfl_vk_r_u32(r, &_pReleaseInfo_present);
    VkReleaseSwapchainImagesInfoKHR pReleaseInfo; memset(&pReleaseInfo, 0, sizeof(pReleaseInfo));
    if (_pReleaseInfo_present) vfl_vk_unpack_VkReleaseSwapchainImagesInfoKHR(r, &pReleaseInfo);
    void *_fn = VFLVkGenLookup("vkReleaseSwapchainImagesKHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkReleaseSwapchainImagesKHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkReleaseSwapchainImagesKHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkReleaseSwapchainImagesInfoKHR*))_fn)(device, &pReleaseInfo); else VFLVkLogMissing("vkReleaseSwapchainImagesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkReleaseSwapchainImagesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeviceImageSubresourceLayout(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDeviceImageSubresourceInfo pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDeviceImageSubresourceInfo(r, &pInfo);
    uint32_t _pLayout_present; vfl_vk_r_u32(r, &_pLayout_present);
    VkSubresourceLayout2 pLayout; memset(&pLayout, 0, sizeof(pLayout));
    if (_pLayout_present) vfl_vk_unpack_VkSubresourceLayout2(r, &pLayout);
    void *_fn = VFLVkGenLookup("vkGetDeviceImageSubresourceLayout");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceImageSubresourceLayout: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetDeviceImageSubresourceLayout: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDeviceImageSubresourceInfo*, VkSubresourceLayout2*))_fn)(device, &pInfo, &pLayout); else VFLVkLogMissing("vkGetDeviceImageSubresourceLayout");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkSubresourceLayout2(w, &pLayout);
}
static void vfl_vk_disp_vkMapMemory2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pMemoryMapInfo_present; vfl_vk_r_u32(r, &_pMemoryMapInfo_present);
    VkMemoryMapInfo pMemoryMapInfo; memset(&pMemoryMapInfo, 0, sizeof(pMemoryMapInfo));
    if (_pMemoryMapInfo_present) vfl_vk_unpack_VkMemoryMapInfo(r, &pMemoryMapInfo);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *ppData = NULL;
    void *_fn = VFLVkGenLookup("vkMapMemory2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkMapMemory2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkMapMemory2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkMemoryMapInfo*, void**))_fn)(device, &pMemoryMapInfo, ppData); else VFLVkLogMissing("vkMapMemory2");
    if ((int)_ret < 0) VFLVkLogError("vkMapMemory2", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkUnmapMemory2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pMemoryUnmapInfo_present; vfl_vk_r_u32(r, &_pMemoryUnmapInfo_present);
    VkMemoryUnmapInfo pMemoryUnmapInfo; memset(&pMemoryUnmapInfo, 0, sizeof(pMemoryUnmapInfo));
    if (_pMemoryUnmapInfo_present) vfl_vk_unpack_VkMemoryUnmapInfo(r, &pMemoryUnmapInfo);
    void *_fn = VFLVkGenLookup("vkUnmapMemory2");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUnmapMemory2: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkUnmapMemory2: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkMemoryUnmapInfo*))_fn)(device, &pMemoryUnmapInfo); else VFLVkLogMissing("vkUnmapMemory2");
    if ((int)_ret < 0) VFLVkLogError("vkUnmapMemory2", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateShadersEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t createInfoCount; vfl_vk_r_bytes(r, &createInfoCount, (uint32_t)sizeof(createInfoCount));
    uint32_t _pCreateInfos_n; vfl_vk_r_u32(r, &_pCreateInfos_n);
    if (_pCreateInfos_n > 4096) _pCreateInfos_n = 0;   /* 容量上限保护 */
    VkShaderCreateInfoEXT *pCreateInfos = NULL;
    if (_pCreateInfos_n) { pCreateInfos = calloc(_pCreateInfos_n, sizeof(VkShaderCreateInfoEXT)); for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) vfl_vk_unpack_VkShaderCreateInfoEXT(r, &pCreateInfos[_i]); }
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint32_t _pShaders_n; vfl_vk_r_u32(r, &_pShaders_n);
    uint64_t _pShaders_ids[1024]; VkShaderEXT _pShaders_arr[1024];
    if (_pShaders_n > 1024) _pShaders_n = 1024;
    for (uint32_t _i = 0; _i < _pShaders_n; ++_i) { vfl_vk_r_u64(r, &_pShaders_ids[_i]); _pShaders_arr[_i] = (VkShaderEXT)VFLVkMirrorGet(_pShaders_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCreateShadersEXT");
    if (_fn && pCreateInfos->pSetLayouts) for (uint32_t _i = 0; _i < (uint32_t)(pCreateInfos->setLayoutCount); ++_i) if (!pCreateInfos->pSetLayouts[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateShadersEXT: null handle in VkShaderCreateInfoEXT.pSetLayouts[%u]", _i); _fn = NULL; break; }
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateShadersEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateShadersEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkShaderCreateInfoEXT*, const VkAllocationCallbacks*, VkShaderEXT*))_fn)(device, createInfoCount, pCreateInfos, (_pAllocator_present ? &pAllocator : NULL), _pShaders_arr); else VFLVkLogMissing("vkCreateShadersEXT");
    if ((int)_ret < 0) VFLVkLogError("vkCreateShadersEXT", (int)_ret);
    if ((int)_ret >= 0) for (uint32_t _i = 0; _i < _pShaders_n; ++_i) VFLVkMirrorPut(_pShaders_ids[_i], (uint64_t)_pShaders_arr[_i]);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
static void vfl_vk_disp_vkDestroyShaderEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _shader_id; vfl_vk_r_u64(r, &_shader_id);
    VkShaderEXT shader = (VkShaderEXT)VFLVkMirrorGet(_shader_id);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    void *_fn = VFLVkGenLookup("vkDestroyShaderEXT");
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyShaderEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _shader_id && !shader) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkDestroyShaderEXT: handle mirror miss (shader=%llu)", (unsigned long long)_shader_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkShaderEXT, const VkAllocationCallbacks*))_fn)(device, shader, (_pAllocator_present ? &pAllocator : NULL)); else VFLVkLogMissing("vkDestroyShaderEXT");
    if ((int)_ret >= 0) VFLVkMirrorDel(_shader_id);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetShaderBinaryDataEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _shader_id; vfl_vk_r_u64(r, &_shader_id);
    VkShaderEXT shader = (VkShaderEXT)VFLVkMirrorGet(_shader_id);
    size_t _pDataSize_v; vfl_vk_r_bytes(r, &_pDataSize_v, (uint32_t)sizeof(_pDataSize_v));
    size_t *pDataSize = &_pDataSize_v;
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkGetShaderBinaryDataEXT");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetShaderBinaryDataEXT: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetShaderBinaryDataEXT: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    if (_fn && _shader_id && !shader) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetShaderBinaryDataEXT: handle mirror miss (shader=%llu)", (unsigned long long)_shader_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkShaderEXT, size_t*, void*))_fn)(device, shader, pDataSize, pData); else VFLVkLogMissing("vkGetShaderBinaryDataEXT");
    if ((int)_ret < 0) VFLVkLogError("vkGetShaderBinaryDataEXT", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pDataSize) vfl_vk_w_bytes(w, pDataSize, (uint32_t)sizeof(*pDataSize));
}
static void vfl_vk_disp_vkCmdBindShadersEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t stageCount; vfl_vk_r_bytes(r, &stageCount, (uint32_t)sizeof(stageCount));
    uint32_t _pStages_n; vfl_vk_r_u32(r, &_pStages_n);
    VkShaderStageFlagBits *pStages = NULL;
    if (_pStages_n) { pStages = malloc(_pStages_n * sizeof(VkShaderStageFlagBits)); vfl_vk_r_bytes(r, pStages, _pStages_n * (uint32_t)sizeof(VkShaderStageFlagBits)); }
    uint32_t _pShaders_n; vfl_vk_r_u32(r, &_pShaders_n);
    uint64_t _pShaders_ids[1024]; VkShaderEXT _pShaders_arr[1024];
    if (_pShaders_n > 1024) _pShaders_n = 1024;
    for (uint32_t _i = 0; _i < _pShaders_n; ++_i) { vfl_vk_r_u64(r, &_pShaders_ids[_i]); _pShaders_arr[_i] = (VkShaderEXT)VFLVkMirrorGet(_pShaders_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdBindShadersEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindShadersEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindShadersEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    for (uint32_t _i = 0; _fn && _i < _pShaders_n; ++_i) if (_pShaders_ids[_i] && !_pShaders_arr[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindShadersEXT: handle mirror miss (pShaders[%u]=%llu)", _i, (unsigned long long)_pShaders_ids[_i]); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkShaderStageFlagBits*, const VkShaderEXT*))_fn)(commandBuffer, stageCount, pStages, _pShaders_arr); else VFLVkLogMissing("vkCmdBindShadersEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    if (_pProperties_n > 4096) _pProperties_n = 0;   /* 容量上限保护 */
    VkCooperativeMatrixPropertiesKHR *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkCooperativeMatrixPropertiesKHR));
    if (!pProperties && pPropertyCount) *pPropertyCount = 0;
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR");
    if (_fn && _physicalDevice_id && !physicalDevice) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR: handle mirror miss (physicalDevice=%llu)", (unsigned long long)_physicalDevice_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkCooperativeMatrixPropertiesKHR*))_fn)(physicalDevice, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); if (_n > _pProperties_n) _n = _pProperties_n; vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkCooperativeMatrixPropertiesKHR(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkCmdBindDescriptorSets2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pBindDescriptorSetsInfo_present; vfl_vk_r_u32(r, &_pBindDescriptorSetsInfo_present);
    VkBindDescriptorSetsInfo pBindDescriptorSetsInfo; memset(&pBindDescriptorSetsInfo, 0, sizeof(pBindDescriptorSetsInfo));
    if (_pBindDescriptorSetsInfo_present) vfl_vk_unpack_VkBindDescriptorSetsInfo(r, &pBindDescriptorSetsInfo);
    void *_fn = VFLVkGenLookup("vkCmdBindDescriptorSets2");
    if (_fn && pBindDescriptorSetsInfo.pDescriptorSets) for (uint32_t _i = 0; _i < (uint32_t)(pBindDescriptorSetsInfo.descriptorSetCount); ++_i) if (!pBindDescriptorSetsInfo.pDescriptorSets[_i]) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorSets2: null handle in VkBindDescriptorSetsInfo.pDescriptorSets[%u]", _i); _fn = NULL; break; }
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorSets2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorSets2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkBindDescriptorSetsInfo*))_fn)(commandBuffer, &pBindDescriptorSetsInfo); else VFLVkLogMissing("vkCmdBindDescriptorSets2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdPushConstants2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pPushConstantsInfo_present; vfl_vk_r_u32(r, &_pPushConstantsInfo_present);
    VkPushConstantsInfo pPushConstantsInfo; memset(&pPushConstantsInfo, 0, sizeof(pPushConstantsInfo));
    if (_pPushConstantsInfo_present) vfl_vk_unpack_VkPushConstantsInfo(r, &pPushConstantsInfo);
    void *_fn = VFLVkGenLookup("vkCmdPushConstants2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushConstants2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushConstants2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkPushConstantsInfo*))_fn)(commandBuffer, &pPushConstantsInfo); else VFLVkLogMissing("vkCmdPushConstants2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdPushDescriptorSet2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pPushDescriptorSetInfo_present; vfl_vk_r_u32(r, &_pPushDescriptorSetInfo_present);
    VkPushDescriptorSetInfo pPushDescriptorSetInfo; memset(&pPushDescriptorSetInfo, 0, sizeof(pPushDescriptorSetInfo));
    if (_pPushDescriptorSetInfo_present) vfl_vk_unpack_VkPushDescriptorSetInfo(r, &pPushDescriptorSetInfo);
    void *_fn = VFLVkGenLookup("vkCmdPushDescriptorSet2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSet2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSet2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkPushDescriptorSetInfo*))_fn)(commandBuffer, &pPushDescriptorSetInfo); else VFLVkLogMissing("vkCmdPushDescriptorSet2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdPushDescriptorSetWithTemplate2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pPushDescriptorSetWithTemplateInfo_present; vfl_vk_r_u32(r, &_pPushDescriptorSetWithTemplateInfo_present);
    VkPushDescriptorSetWithTemplateInfo pPushDescriptorSetWithTemplateInfo; memset(&pPushDescriptorSetWithTemplateInfo, 0, sizeof(pPushDescriptorSetWithTemplateInfo));
    if (_pPushDescriptorSetWithTemplateInfo_present) vfl_vk_unpack_VkPushDescriptorSetWithTemplateInfo(r, &pPushDescriptorSetWithTemplateInfo);
    void *_fn = VFLVkGenLookup("vkCmdPushDescriptorSetWithTemplate2");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSetWithTemplate2: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdPushDescriptorSetWithTemplate2: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkPushDescriptorSetWithTemplateInfo*))_fn)(commandBuffer, &pPushDescriptorSetWithTemplateInfo); else VFLVkLogMissing("vkCmdPushDescriptorSetWithTemplate2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDescriptorBufferOffsets2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pSetDescriptorBufferOffsetsInfo_present; vfl_vk_r_u32(r, &_pSetDescriptorBufferOffsetsInfo_present);
    VkSetDescriptorBufferOffsetsInfoEXT pSetDescriptorBufferOffsetsInfo; memset(&pSetDescriptorBufferOffsetsInfo, 0, sizeof(pSetDescriptorBufferOffsetsInfo));
    if (_pSetDescriptorBufferOffsetsInfo_present) vfl_vk_unpack_VkSetDescriptorBufferOffsetsInfoEXT(r, &pSetDescriptorBufferOffsetsInfo);
    void *_fn = VFLVkGenLookup("vkCmdSetDescriptorBufferOffsets2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDescriptorBufferOffsets2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDescriptorBufferOffsets2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkSetDescriptorBufferOffsetsInfoEXT*))_fn)(commandBuffer, &pSetDescriptorBufferOffsetsInfo); else VFLVkLogMissing("vkCmdSetDescriptorBufferOffsets2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pBindDescriptorBufferEmbeddedSamplersInfo_present; vfl_vk_r_u32(r, &_pBindDescriptorBufferEmbeddedSamplersInfo_present);
    VkBindDescriptorBufferEmbeddedSamplersInfoEXT pBindDescriptorBufferEmbeddedSamplersInfo; memset(&pBindDescriptorBufferEmbeddedSamplersInfo, 0, sizeof(pBindDescriptorBufferEmbeddedSamplersInfo));
    if (_pBindDescriptorBufferEmbeddedSamplersInfo_present) vfl_vk_unpack_VkBindDescriptorBufferEmbeddedSamplersInfoEXT(r, &pBindDescriptorBufferEmbeddedSamplersInfo);
    void *_fn = VFLVkGenLookup("vkCmdBindDescriptorBufferEmbeddedSamplers2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorBufferEmbeddedSamplers2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindDescriptorBufferEmbeddedSamplers2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkBindDescriptorBufferEmbeddedSamplersInfoEXT*))_fn)(commandBuffer, &pBindDescriptorBufferEmbeddedSamplersInfo); else VFLVkLogMissing("vkCmdBindDescriptorBufferEmbeddedSamplers2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetRenderingAttachmentLocations(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pLocationInfo_present; vfl_vk_r_u32(r, &_pLocationInfo_present);
    VkRenderingAttachmentLocationInfo pLocationInfo; memset(&pLocationInfo, 0, sizeof(pLocationInfo));
    if (_pLocationInfo_present) vfl_vk_unpack_VkRenderingAttachmentLocationInfo(r, &pLocationInfo);
    void *_fn = VFLVkGenLookup("vkCmdSetRenderingAttachmentLocations");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRenderingAttachmentLocations: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRenderingAttachmentLocations: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderingAttachmentLocationInfo*))_fn)(commandBuffer, &pLocationInfo); else VFLVkLogMissing("vkCmdSetRenderingAttachmentLocations");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetRenderingInputAttachmentIndices(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInputAttachmentIndexInfo_present; vfl_vk_r_u32(r, &_pInputAttachmentIndexInfo_present);
    VkRenderingInputAttachmentIndexInfo pInputAttachmentIndexInfo; memset(&pInputAttachmentIndexInfo, 0, sizeof(pInputAttachmentIndexInfo));
    if (_pInputAttachmentIndexInfo_present) vfl_vk_unpack_VkRenderingInputAttachmentIndexInfo(r, &pInputAttachmentIndexInfo);
    void *_fn = VFLVkGenLookup("vkCmdSetRenderingInputAttachmentIndices");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRenderingInputAttachmentIndices: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetRenderingInputAttachmentIndices: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderingInputAttachmentIndexInfo*))_fn)(commandBuffer, &pInputAttachmentIndexInfo); else VFLVkLogMissing("vkCmdSetRenderingInputAttachmentIndices");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthClampRangeEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkDepthClampModeEXT depthClampMode; vfl_vk_r_bytes(r, &depthClampMode, (uint32_t)sizeof(depthClampMode));
    uint32_t _pDepthClampRange_present; vfl_vk_r_u32(r, &_pDepthClampRange_present);
    VkDepthClampRangeEXT pDepthClampRange; memset(&pDepthClampRange, 0, sizeof(pDepthClampRange));
    if (_pDepthClampRange_present) vfl_vk_unpack_VkDepthClampRangeEXT(r, &pDepthClampRange);
    void *_fn = VFLVkGenLookup("vkCmdSetDepthClampRangeEXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClampRangeEXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdSetDepthClampRangeEXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkDepthClampModeEXT, const VkDepthClampRangeEXT*))_fn)(commandBuffer, depthClampMode, &pDepthClampRange); else VFLVkLogMissing("vkCmdSetDepthClampRangeEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyMemoryKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyMemoryInfo_present; vfl_vk_r_u32(r, &_pCopyMemoryInfo_present);
    VkCopyDeviceMemoryInfoKHR pCopyMemoryInfo; memset(&pCopyMemoryInfo, 0, sizeof(pCopyMemoryInfo));
    if (_pCopyMemoryInfo_present) vfl_vk_unpack_VkCopyDeviceMemoryInfoKHR(r, &pCopyMemoryInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyMemoryKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyDeviceMemoryInfoKHR*))_fn)(commandBuffer, &pCopyMemoryInfo); else VFLVkLogMissing("vkCmdCopyMemoryKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyMemoryToImageKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyMemoryInfo_present; vfl_vk_r_u32(r, &_pCopyMemoryInfo_present);
    VkCopyDeviceMemoryImageInfoKHR pCopyMemoryInfo; memset(&pCopyMemoryInfo, 0, sizeof(pCopyMemoryInfo));
    if (_pCopyMemoryInfo_present) vfl_vk_unpack_VkCopyDeviceMemoryImageInfoKHR(r, &pCopyMemoryInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyMemoryToImageKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryToImageKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyMemoryToImageKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyDeviceMemoryImageInfoKHR*))_fn)(commandBuffer, &pCopyMemoryInfo); else VFLVkLogMissing("vkCmdCopyMemoryToImageKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyImageToMemoryKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pCopyMemoryInfo_present; vfl_vk_r_u32(r, &_pCopyMemoryInfo_present);
    VkCopyDeviceMemoryImageInfoKHR pCopyMemoryInfo; memset(&pCopyMemoryInfo, 0, sizeof(pCopyMemoryInfo));
    if (_pCopyMemoryInfo_present) vfl_vk_unpack_VkCopyDeviceMemoryImageInfoKHR(r, &pCopyMemoryInfo);
    void *_fn = VFLVkGenLookup("vkCmdCopyImageToMemoryKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToMemoryKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyImageToMemoryKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkCopyDeviceMemoryImageInfoKHR*))_fn)(commandBuffer, &pCopyMemoryInfo); else VFLVkLogMissing("vkCmdCopyImageToMemoryKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdUpdateMemoryKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pDstRange_present; vfl_vk_r_u32(r, &_pDstRange_present);
    VkDeviceAddressRangeKHR pDstRange; memset(&pDstRange, 0, sizeof(pDstRange));
    if (_pDstRange_present) vfl_vk_unpack_VkDeviceAddressRangeKHR(r, &pDstRange);
    VkAddressCommandFlagsKHR dstFlags; vfl_vk_r_bytes(r, &dstFlags, (uint32_t)sizeof(dstFlags));
    VkDeviceSize dataSize; vfl_vk_r_bytes(r, &dataSize, (uint32_t)sizeof(dataSize));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkCmdUpdateMemoryKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdUpdateMemoryKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdUpdateMemoryKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDeviceAddressRangeKHR*, VkAddressCommandFlagsKHR, VkDeviceSize, const void*))_fn)(commandBuffer, &pDstRange, dstFlags, dataSize, pData); else VFLVkLogMissing("vkCmdUpdateMemoryKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdFillMemoryKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pDstRange_present; vfl_vk_r_u32(r, &_pDstRange_present);
    VkDeviceAddressRangeKHR pDstRange; memset(&pDstRange, 0, sizeof(pDstRange));
    if (_pDstRange_present) vfl_vk_unpack_VkDeviceAddressRangeKHR(r, &pDstRange);
    VkAddressCommandFlagsKHR dstFlags; vfl_vk_r_bytes(r, &dstFlags, (uint32_t)sizeof(dstFlags));
    uint32_t data; vfl_vk_r_bytes(r, &data, (uint32_t)sizeof(data));
    void *_fn = VFLVkGenLookup("vkCmdFillMemoryKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdFillMemoryKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdFillMemoryKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDeviceAddressRangeKHR*, VkAddressCommandFlagsKHR, uint32_t))_fn)(commandBuffer, &pDstRange, dstFlags, data); else VFLVkLogMissing("vkCmdFillMemoryKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdCopyQueryPoolResultsToMemoryKHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint64_t _queryPool_id; vfl_vk_r_u64(r, &_queryPool_id);
    VkQueryPool queryPool = (VkQueryPool)VFLVkMirrorGet(_queryPool_id);
    uint32_t firstQuery; vfl_vk_r_bytes(r, &firstQuery, (uint32_t)sizeof(firstQuery));
    uint32_t queryCount; vfl_vk_r_bytes(r, &queryCount, (uint32_t)sizeof(queryCount));
    uint32_t _pDstRange_present; vfl_vk_r_u32(r, &_pDstRange_present);
    VkStridedDeviceAddressRangeKHR pDstRange; memset(&pDstRange, 0, sizeof(pDstRange));
    if (_pDstRange_present) vfl_vk_unpack_VkStridedDeviceAddressRangeKHR(r, &pDstRange);
    VkAddressCommandFlagsKHR dstFlags; vfl_vk_r_bytes(r, &dstFlags, (uint32_t)sizeof(dstFlags));
    VkQueryResultFlags queryResultFlags; vfl_vk_r_bytes(r, &queryResultFlags, (uint32_t)sizeof(queryResultFlags));
    void *_fn = VFLVkGenLookup("vkCmdCopyQueryPoolResultsToMemoryKHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyQueryPoolResultsToMemoryKHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyQueryPoolResultsToMemoryKHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    if (_fn && _queryPool_id && !queryPool) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdCopyQueryPoolResultsToMemoryKHR: handle mirror miss (queryPool=%llu)", (unsigned long long)_queryPool_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkQueryPool, uint32_t, uint32_t, const VkStridedDeviceAddressRangeKHR*, VkAddressCommandFlagsKHR, VkQueryResultFlags))_fn)(commandBuffer, queryPool, firstQuery, queryCount, &pDstRange, dstFlags, queryResultFlags); else VFLVkLogMissing("vkCmdCopyQueryPoolResultsToMemoryKHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginConditionalRendering2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pConditionalRenderingBegin_present; vfl_vk_r_u32(r, &_pConditionalRenderingBegin_present);
    VkConditionalRenderingBeginInfo2EXT pConditionalRenderingBegin; memset(&pConditionalRenderingBegin, 0, sizeof(pConditionalRenderingBegin));
    if (_pConditionalRenderingBegin_present) vfl_vk_unpack_VkConditionalRenderingBeginInfo2EXT(r, &pConditionalRenderingBegin);
    void *_fn = VFLVkGenLookup("vkCmdBeginConditionalRendering2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginConditionalRendering2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginConditionalRendering2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkConditionalRenderingBeginInfo2EXT*))_fn)(commandBuffer, &pConditionalRenderingBegin); else VFLVkLogMissing("vkCmdBeginConditionalRendering2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindTransformFeedbackBuffers2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstBinding; vfl_vk_r_bytes(r, &firstBinding, (uint32_t)sizeof(firstBinding));
    uint32_t bindingCount; vfl_vk_r_bytes(r, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBindingInfos_n; vfl_vk_r_u32(r, &_pBindingInfos_n);
    if (_pBindingInfos_n > 4096) _pBindingInfos_n = 0;   /* 容量上限保护 */
    VkBindTransformFeedbackBuffer2InfoEXT *pBindingInfos = NULL;
    if (_pBindingInfos_n) { pBindingInfos = calloc(_pBindingInfos_n, sizeof(VkBindTransformFeedbackBuffer2InfoEXT)); for (uint32_t _i = 0; _i < _pBindingInfos_n; ++_i) vfl_vk_unpack_VkBindTransformFeedbackBuffer2InfoEXT(r, &pBindingInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdBindTransformFeedbackBuffers2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindTransformFeedbackBuffers2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindTransformFeedbackBuffers2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBindTransformFeedbackBuffer2InfoEXT*))_fn)(commandBuffer, firstBinding, bindingCount, pBindingInfos); else VFLVkLogMissing("vkCmdBindTransformFeedbackBuffers2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginTransformFeedback2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstCounterRange; vfl_vk_r_bytes(r, &firstCounterRange, (uint32_t)sizeof(firstCounterRange));
    uint32_t counterRangeCount; vfl_vk_r_bytes(r, &counterRangeCount, (uint32_t)sizeof(counterRangeCount));
    uint32_t _pCounterInfos_n; vfl_vk_r_u32(r, &_pCounterInfos_n);
    if (_pCounterInfos_n > 4096) _pCounterInfos_n = 0;   /* 容量上限保护 */
    VkBindTransformFeedbackBuffer2InfoEXT *pCounterInfos = NULL;
    if (_pCounterInfos_n) { pCounterInfos = calloc(_pCounterInfos_n, sizeof(VkBindTransformFeedbackBuffer2InfoEXT)); for (uint32_t _i = 0; _i < _pCounterInfos_n; ++_i) vfl_vk_unpack_VkBindTransformFeedbackBuffer2InfoEXT(r, &pCounterInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdBeginTransformFeedback2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginTransformFeedback2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBeginTransformFeedback2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBindTransformFeedbackBuffer2InfoEXT*))_fn)(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos); else VFLVkLogMissing("vkCmdBeginTransformFeedback2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndTransformFeedback2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstCounterRange; vfl_vk_r_bytes(r, &firstCounterRange, (uint32_t)sizeof(firstCounterRange));
    uint32_t counterRangeCount; vfl_vk_r_bytes(r, &counterRangeCount, (uint32_t)sizeof(counterRangeCount));
    uint32_t _pCounterInfos_n; vfl_vk_r_u32(r, &_pCounterInfos_n);
    if (_pCounterInfos_n > 4096) _pCounterInfos_n = 0;   /* 容量上限保护 */
    VkBindTransformFeedbackBuffer2InfoEXT *pCounterInfos = NULL;
    if (_pCounterInfos_n) { pCounterInfos = calloc(_pCounterInfos_n, sizeof(VkBindTransformFeedbackBuffer2InfoEXT)); for (uint32_t _i = 0; _i < _pCounterInfos_n; ++_i) vfl_vk_unpack_VkBindTransformFeedbackBuffer2InfoEXT(r, &pCounterInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdEndTransformFeedback2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndTransformFeedback2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdEndTransformFeedback2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBindTransformFeedbackBuffer2InfoEXT*))_fn)(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos); else VFLVkLogMissing("vkCmdEndTransformFeedback2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndirectByteCount2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t instanceCount; vfl_vk_r_bytes(r, &instanceCount, (uint32_t)sizeof(instanceCount));
    uint32_t firstInstance; vfl_vk_r_bytes(r, &firstInstance, (uint32_t)sizeof(firstInstance));
    uint32_t _pCounterInfo_present; vfl_vk_r_u32(r, &_pCounterInfo_present);
    VkBindTransformFeedbackBuffer2InfoEXT pCounterInfo; memset(&pCounterInfo, 0, sizeof(pCounterInfo));
    if (_pCounterInfo_present) vfl_vk_unpack_VkBindTransformFeedbackBuffer2InfoEXT(r, &pCounterInfo);
    uint32_t counterOffset; vfl_vk_r_bytes(r, &counterOffset, (uint32_t)sizeof(counterOffset));
    uint32_t vertexStride; vfl_vk_r_bytes(r, &vertexStride, (uint32_t)sizeof(vertexStride));
    void *_fn = VFLVkGenLookup("vkCmdDrawIndirectByteCount2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectByteCount2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectByteCount2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBindTransformFeedbackBuffer2InfoEXT*, uint32_t, uint32_t))_fn)(commandBuffer, instanceCount, firstInstance, &pCounterInfo, counterOffset, vertexStride); else VFLVkLogMissing("vkCmdDrawIndirectByteCount2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdWriteMarkerToMemoryAMD(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkMemoryMarkerInfoAMD pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkMemoryMarkerInfoAMD(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdWriteMarkerToMemoryAMD");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteMarkerToMemoryAMD: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdWriteMarkerToMemoryAMD: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkMemoryMarkerInfoAMD*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdWriteMarkerToMemoryAMD");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindIndexBuffer3KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkBindIndexBuffer3InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkBindIndexBuffer3InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdBindIndexBuffer3KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer3KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindIndexBuffer3KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkBindIndexBuffer3InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdBindIndexBuffer3KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindVertexBuffers3KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstBinding; vfl_vk_r_bytes(r, &firstBinding, (uint32_t)sizeof(firstBinding));
    uint32_t bindingCount; vfl_vk_r_bytes(r, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBindingInfos_n; vfl_vk_r_u32(r, &_pBindingInfos_n);
    if (_pBindingInfos_n > 4096) _pBindingInfos_n = 0;   /* 容量上限保护 */
    VkBindVertexBuffer3InfoKHR *pBindingInfos = NULL;
    if (_pBindingInfos_n) { pBindingInfos = calloc(_pBindingInfos_n, sizeof(VkBindVertexBuffer3InfoKHR)); for (uint32_t _i = 0; _i < _pBindingInfos_n; ++_i) vfl_vk_unpack_VkBindVertexBuffer3InfoKHR(r, &pBindingInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdBindVertexBuffers3KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers3KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdBindVertexBuffers3KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBindVertexBuffer3InfoKHR*))_fn)(commandBuffer, firstBinding, bindingCount, pBindingInfos); else VFLVkLogMissing("vkCmdBindVertexBuffers3KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndirect2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDrawIndirect2InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDrawIndirect2InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdDrawIndirect2KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirect2KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirect2KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDrawIndirect2InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdDrawIndirect2KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndexedIndirect2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDrawIndirect2InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDrawIndirect2InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdDrawIndexedIndirect2KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirect2KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirect2KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDrawIndirect2InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdDrawIndexedIndirect2KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndirectCount2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDrawIndirectCount2InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDrawIndirectCount2InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdDrawIndirectCount2KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectCount2KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndirectCount2KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDrawIndirectCount2InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdDrawIndirectCount2KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawIndexedIndirectCount2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDrawIndirectCount2InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDrawIndirectCount2InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdDrawIndexedIndirectCount2KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirectCount2KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawIndexedIndirectCount2KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDrawIndirectCount2InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdDrawIndexedIndirectCount2KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawMeshTasksIndirect2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDrawIndirect2InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDrawIndirect2InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdDrawMeshTasksIndirect2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMeshTasksIndirect2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMeshTasksIndirect2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDrawIndirect2InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdDrawMeshTasksIndirect2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDrawMeshTasksIndirectCount2EXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDrawIndirectCount2InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDrawIndirectCount2InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdDrawMeshTasksIndirectCount2EXT");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMeshTasksIndirectCount2EXT: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDrawMeshTasksIndirectCount2EXT: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDrawIndirectCount2InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdDrawMeshTasksIndirectCount2EXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdDispatchIndirect2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkDispatchIndirect2InfoKHR pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkDispatchIndirect2InfoKHR(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkCmdDispatchIndirect2KHR");
    if (_fn && !_commandBuffer_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchIndirect2KHR: null handle (commandBuffer)"); _fn = NULL; }
    if (_fn && _commandBuffer_id && !commandBuffer) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCmdDispatchIndirect2KHR: handle mirror miss (commandBuffer=%llu)", (unsigned long long)_commandBuffer_id); _fn = NULL; }
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDispatchIndirect2InfoKHR*))_fn)(commandBuffer, &pInfo); else VFLVkLogMissing("vkCmdDispatchIndirect2KHR");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateAccelerationStructure2KHR(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkAccelerationStructureCreateInfo2KHR pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkAccelerationStructureCreateInfo2KHR(r, &pCreateInfo);
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint64_t _pAccelerationStructure_id = 0; vfl_vk_r_u64(r, &_pAccelerationStructure_id);
    VkAccelerationStructureKHR pAccelerationStructure = (VkAccelerationStructureKHR)0;
    void *_fn = VFLVkGenLookup("vkCreateAccelerationStructure2KHR");
    if (_fn && !_device_id) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateAccelerationStructure2KHR: null handle (device)"); _fn = NULL; }
    if (_fn && _device_id && !device) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] vkCreateAccelerationStructure2KHR: handle mirror miss (device=%llu)", (unsigned long long)_device_id); _fn = NULL; }
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkAccelerationStructureCreateInfo2KHR*, const VkAllocationCallbacks*, VkAccelerationStructureKHR*))_fn)(device, &pCreateInfo, (_pAllocator_present ? &pAllocator : NULL), &pAccelerationStructure); else VFLVkLogMissing("vkCreateAccelerationStructure2KHR");
    if ((int)_ret < 0) VFLVkLogError("vkCreateAccelerationStructure2KHR", (int)_ret);
    if ((int)_ret >= 0) VFLVkMirrorPut(_pAccelerationStructure_id, (uint64_t)pAccelerationStructure);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 0);
}
typedef void (*VFLVkGenDispFn)(VflVkReader *, VflVkWriter *);
const VFLVkGenDispFn g_vk_gen_dispatch[] = {
    vfl_vk_disp_vkGetPhysicalDeviceProperties,
    vfl_vk_disp_vkGetPhysicalDeviceQueueFamilyProperties,
    vfl_vk_disp_vkGetPhysicalDeviceMemoryProperties,
    vfl_vk_disp_vkGetPhysicalDeviceFeatures,
    vfl_vk_disp_vkGetPhysicalDeviceFormatProperties,
    vfl_vk_disp_vkGetPhysicalDeviceImageFormatProperties,
    vfl_vk_disp_vkEnumerateDeviceLayerProperties,
    vfl_vk_disp_vkFlushMappedMemoryRanges,
    vfl_vk_disp_vkInvalidateMappedMemoryRanges,
    vfl_vk_disp_vkGetDeviceMemoryCommitment,
    vfl_vk_disp_vkGetBufferMemoryRequirements,
    vfl_vk_disp_vkBindBufferMemory,
    vfl_vk_disp_vkGetImageSparseMemoryRequirements,
    vfl_vk_disp_vkGetPhysicalDeviceSparseImageFormatProperties,
    vfl_vk_disp_vkQueueBindSparse,
    vfl_vk_disp_vkGetFenceStatus,
    vfl_vk_disp_vkCreateSemaphore,
    vfl_vk_disp_vkDestroySemaphore,
    vfl_vk_disp_vkCreateEvent,
    vfl_vk_disp_vkDestroyEvent,
    vfl_vk_disp_vkGetEventStatus,
    vfl_vk_disp_vkSetEvent,
    vfl_vk_disp_vkResetEvent,
    vfl_vk_disp_vkCreateQueryPool,
    vfl_vk_disp_vkDestroyQueryPool,
    vfl_vk_disp_vkGetQueryPoolResults,
    vfl_vk_disp_vkResetQueryPool,
    vfl_vk_disp_vkCreateBuffer,
    vfl_vk_disp_vkDestroyBuffer,
    vfl_vk_disp_vkCreateBufferView,
    vfl_vk_disp_vkDestroyBufferView,
    vfl_vk_disp_vkGetImageSubresourceLayout,
    vfl_vk_disp_vkCreateImageView,
    vfl_vk_disp_vkDestroyImageView,
    vfl_vk_disp_vkCreateShaderModule,
    vfl_vk_disp_vkDestroyShaderModule,
    vfl_vk_disp_vkCreatePipelineCache,
    vfl_vk_disp_vkDestroyPipelineCache,
    vfl_vk_disp_vkGetPipelineCacheData,
    vfl_vk_disp_vkMergePipelineCaches,
    vfl_vk_disp_vkCreatePipelineBinariesKHR,
    vfl_vk_disp_vkDestroyPipelineBinaryKHR,
    vfl_vk_disp_vkGetPipelineKeyKHR,
    vfl_vk_disp_vkGetPipelineBinaryDataKHR,
    vfl_vk_disp_vkReleaseCapturedPipelineDataKHR,
    vfl_vk_disp_vkCreateGraphicsPipelines,
    vfl_vk_disp_vkCreateComputePipelines,
    vfl_vk_disp_vkDestroyPipeline,
    vfl_vk_disp_vkCreatePipelineLayout,
    vfl_vk_disp_vkDestroyPipelineLayout,
    vfl_vk_disp_vkCreateSampler,
    vfl_vk_disp_vkDestroySampler,
    vfl_vk_disp_vkCreateDescriptorSetLayout,
    vfl_vk_disp_vkDestroyDescriptorSetLayout,
    vfl_vk_disp_vkCreateDescriptorPool,
    vfl_vk_disp_vkDestroyDescriptorPool,
    vfl_vk_disp_vkResetDescriptorPool,
    vfl_vk_disp_vkAllocateDescriptorSets,
    vfl_vk_disp_vkFreeDescriptorSets,
    vfl_vk_disp_vkUpdateDescriptorSets,
    vfl_vk_disp_vkCreateFramebuffer,
    vfl_vk_disp_vkDestroyFramebuffer,
    vfl_vk_disp_vkCreateRenderPass,
    vfl_vk_disp_vkDestroyRenderPass,
    vfl_vk_disp_vkGetRenderAreaGranularity,
    vfl_vk_disp_vkGetRenderingAreaGranularity,
    vfl_vk_disp_vkCreateCommandPool,
    vfl_vk_disp_vkResetCommandPool,
    vfl_vk_disp_vkResetCommandBuffer,
    vfl_vk_disp_vkCmdBindPipeline,
    vfl_vk_disp_vkCmdSetAttachmentFeedbackLoopEnableEXT,
    vfl_vk_disp_vkCmdSetViewport,
    vfl_vk_disp_vkCmdSetScissor,
    vfl_vk_disp_vkCmdSetLineWidth,
    vfl_vk_disp_vkCmdSetDepthBias,
    vfl_vk_disp_vkCmdSetBlendConstants,
    vfl_vk_disp_vkCmdSetDepthBounds,
    vfl_vk_disp_vkCmdSetStencilCompareMask,
    vfl_vk_disp_vkCmdSetStencilWriteMask,
    vfl_vk_disp_vkCmdSetStencilReference,
    vfl_vk_disp_vkCmdBindDescriptorSets,
    vfl_vk_disp_vkCmdBindIndexBuffer,
    vfl_vk_disp_vkCmdBindVertexBuffers,
    vfl_vk_disp_vkCmdDraw,
    vfl_vk_disp_vkCmdDrawIndexed,
    vfl_vk_disp_vkCmdDrawMultiEXT,
    vfl_vk_disp_vkCmdDrawMultiIndexedEXT,
    vfl_vk_disp_vkCmdDrawIndirect,
    vfl_vk_disp_vkCmdDrawIndexedIndirect,
    vfl_vk_disp_vkCmdDispatch,
    vfl_vk_disp_vkCmdDispatchIndirect,
    vfl_vk_disp_vkCmdCopyBuffer,
    vfl_vk_disp_vkCmdCopyImage,
    vfl_vk_disp_vkCmdBlitImage,
    vfl_vk_disp_vkCmdCopyBufferToImage,
    vfl_vk_disp_vkCmdCopyImageToBuffer,
    vfl_vk_disp_vkCmdCopyMemoryIndirectKHR,
    vfl_vk_disp_vkCmdCopyMemoryToImageIndirectKHR,
    vfl_vk_disp_vkCmdUpdateBuffer,
    vfl_vk_disp_vkCmdFillBuffer,
    vfl_vk_disp_vkCmdClearDepthStencilImage,
    vfl_vk_disp_vkCmdClearAttachments,
    vfl_vk_disp_vkCmdResolveImage,
    vfl_vk_disp_vkCmdSetEvent,
    vfl_vk_disp_vkCmdResetEvent,
    vfl_vk_disp_vkCmdWaitEvents,
    vfl_vk_disp_vkCmdBeginQuery,
    vfl_vk_disp_vkCmdEndQuery,
    vfl_vk_disp_vkCmdBeginConditionalRenderingEXT,
    vfl_vk_disp_vkCmdEndConditionalRenderingEXT,
    vfl_vk_disp_vkCmdResetQueryPool,
    vfl_vk_disp_vkCmdWriteTimestamp,
    vfl_vk_disp_vkCmdCopyQueryPoolResults,
    vfl_vk_disp_vkCmdPushConstants,
    vfl_vk_disp_vkCmdBeginRenderPass,
    vfl_vk_disp_vkCmdNextSubpass,
    vfl_vk_disp_vkCmdEndRenderPass,
    vfl_vk_disp_vkCmdExecuteCommands,
    vfl_vk_disp_vkGetPhysicalDeviceDisplayPropertiesKHR,
    vfl_vk_disp_vkGetPhysicalDeviceDisplayPlanePropertiesKHR,
    vfl_vk_disp_vkGetDisplayPlaneSupportedDisplaysKHR,
    vfl_vk_disp_vkGetDisplayModePropertiesKHR,
    vfl_vk_disp_vkCreateDisplayModeKHR,
    vfl_vk_disp_vkGetDisplayPlaneCapabilitiesKHR,
    vfl_vk_disp_vkCreateDisplayPlaneSurfaceKHR,
    vfl_vk_disp_vkCreateSharedSwapchainsKHR,
    vfl_vk_disp_vkGetPhysicalDeviceWin32PresentationSupportKHR,
    vfl_vk_disp_vkGetPhysicalDeviceFeatures2,
    vfl_vk_disp_vkGetPhysicalDeviceProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceFormatProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceImageFormatProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceQueueFamilyProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceMemoryProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceSparseImageFormatProperties2,
    vfl_vk_disp_vkCmdPushDescriptorSet,
    vfl_vk_disp_vkTrimCommandPool,
    vfl_vk_disp_vkGetPhysicalDeviceExternalSemaphoreProperties,
    vfl_vk_disp_vkGetPhysicalDeviceExternalFenceProperties,
    vfl_vk_disp_vkGetFenceFdKHR,
    vfl_vk_disp_vkImportFenceFdKHR,
    vfl_vk_disp_vkEnumeratePhysicalDeviceGroups,
    vfl_vk_disp_vkGetDeviceGroupPeerMemoryFeatures,
    vfl_vk_disp_vkBindBufferMemory2,
    vfl_vk_disp_vkBindImageMemory2,
    vfl_vk_disp_vkCmdSetDeviceMask,
    vfl_vk_disp_vkGetDeviceGroupPresentCapabilitiesKHR,
    vfl_vk_disp_vkGetDeviceGroupSurfacePresentModesKHR,
    vfl_vk_disp_vkAcquireNextImage2KHR,
    vfl_vk_disp_vkCmdDispatchBase,
    vfl_vk_disp_vkGetPhysicalDevicePresentRectanglesKHR,
    vfl_vk_disp_vkCreateDescriptorUpdateTemplate,
    vfl_vk_disp_vkDestroyDescriptorUpdateTemplate,
    vfl_vk_disp_vkUpdateDescriptorSetWithTemplate,
    vfl_vk_disp_vkCmdPushDescriptorSetWithTemplate,
    vfl_vk_disp_vkGetSwapchainStatusKHR,
    vfl_vk_disp_vkCmdSetSampleLocationsEXT,
    vfl_vk_disp_vkGetPhysicalDeviceMultisamplePropertiesEXT,
    vfl_vk_disp_vkGetPhysicalDeviceSurfaceCapabilities2KHR,
    vfl_vk_disp_vkGetPhysicalDeviceSurfaceFormats2KHR,
    vfl_vk_disp_vkGetPhysicalDeviceDisplayProperties2KHR,
    vfl_vk_disp_vkGetPhysicalDeviceDisplayPlaneProperties2KHR,
    vfl_vk_disp_vkGetDisplayModeProperties2KHR,
    vfl_vk_disp_vkGetDisplayPlaneCapabilities2KHR,
    vfl_vk_disp_vkGetBufferMemoryRequirements2,
    vfl_vk_disp_vkGetImageMemoryRequirements2,
    vfl_vk_disp_vkGetImageSparseMemoryRequirements2,
    vfl_vk_disp_vkGetDeviceBufferMemoryRequirements,
    vfl_vk_disp_vkGetDeviceImageMemoryRequirements,
    vfl_vk_disp_vkGetDeviceImageSparseMemoryRequirements,
    vfl_vk_disp_vkCreateSamplerYcbcrConversion,
    vfl_vk_disp_vkDestroySamplerYcbcrConversion,
    vfl_vk_disp_vkGetDeviceQueue2,
    vfl_vk_disp_vkGetDescriptorSetLayoutSupport,
    vfl_vk_disp_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR,
    vfl_vk_disp_vkGetCalibratedTimestampsKHR,
    vfl_vk_disp_vkGetMemoryHostPointerPropertiesEXT,
    vfl_vk_disp_vkCreateRenderPass2,
    vfl_vk_disp_vkCmdBeginRenderPass2,
    vfl_vk_disp_vkCmdNextSubpass2,
    vfl_vk_disp_vkCmdEndRenderPass2,
    vfl_vk_disp_vkGetSemaphoreCounterValue,
    vfl_vk_disp_vkWaitSemaphores,
    vfl_vk_disp_vkSignalSemaphore,
    vfl_vk_disp_vkCmdDrawIndirectCount,
    vfl_vk_disp_vkCmdDrawIndexedIndirectCount,
    vfl_vk_disp_vkCmdBindTransformFeedbackBuffersEXT,
    vfl_vk_disp_vkCmdBeginTransformFeedbackEXT,
    vfl_vk_disp_vkCmdEndTransformFeedbackEXT,
    vfl_vk_disp_vkCmdBeginQueryIndexedEXT,
    vfl_vk_disp_vkCmdEndQueryIndexedEXT,
    vfl_vk_disp_vkCmdDrawIndirectByteCountEXT,
    vfl_vk_disp_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR,
    vfl_vk_disp_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR,
    vfl_vk_disp_vkAcquireProfilingLockKHR,
    vfl_vk_disp_vkReleaseProfilingLockKHR,
    vfl_vk_disp_vkGetBufferOpaqueCaptureAddress,
    vfl_vk_disp_vkGetBufferDeviceAddress,
    vfl_vk_disp_vkGetDeviceMemoryOpaqueCaptureAddress,
    vfl_vk_disp_vkGetPipelineExecutablePropertiesKHR,
    vfl_vk_disp_vkGetPipelineExecutableStatisticsKHR,
    vfl_vk_disp_vkGetPipelineExecutableInternalRepresentationsKHR,
    vfl_vk_disp_vkCmdSetLineStipple,
    vfl_vk_disp_vkGetPhysicalDeviceToolProperties,
    vfl_vk_disp_vkCreateDeferredOperationKHR,
    vfl_vk_disp_vkDestroyDeferredOperationKHR,
    vfl_vk_disp_vkGetDeferredOperationMaxConcurrencyKHR,
    vfl_vk_disp_vkGetDeferredOperationResultKHR,
    vfl_vk_disp_vkDeferredOperationJoinKHR,
    vfl_vk_disp_vkCmdSetCullMode,
    vfl_vk_disp_vkCmdSetFrontFace,
    vfl_vk_disp_vkCmdSetPrimitiveTopology,
    vfl_vk_disp_vkCmdSetViewportWithCount,
    vfl_vk_disp_vkCmdSetScissorWithCount,
    vfl_vk_disp_vkCmdBindIndexBuffer2,
    vfl_vk_disp_vkCmdBindVertexBuffers2,
    vfl_vk_disp_vkCmdSetDepthTestEnable,
    vfl_vk_disp_vkCmdSetDepthWriteEnable,
    vfl_vk_disp_vkCmdSetDepthCompareOp,
    vfl_vk_disp_vkCmdSetDepthBoundsTestEnable,
    vfl_vk_disp_vkCmdSetStencilTestEnable,
    vfl_vk_disp_vkCmdSetStencilOp,
    vfl_vk_disp_vkCmdSetPatchControlPointsEXT,
    vfl_vk_disp_vkCmdSetRasterizerDiscardEnable,
    vfl_vk_disp_vkCmdSetDepthBiasEnable,
    vfl_vk_disp_vkCmdSetLogicOpEXT,
    vfl_vk_disp_vkCmdSetPrimitiveRestartEnable,
    vfl_vk_disp_vkCmdSetTessellationDomainOriginEXT,
    vfl_vk_disp_vkCmdSetDepthClampEnableEXT,
    vfl_vk_disp_vkCmdSetPolygonModeEXT,
    vfl_vk_disp_vkCmdSetRasterizationSamplesEXT,
    vfl_vk_disp_vkCmdSetSampleMaskEXT,
    vfl_vk_disp_vkCmdSetAlphaToCoverageEnableEXT,
    vfl_vk_disp_vkCmdSetAlphaToOneEnableEXT,
    vfl_vk_disp_vkCmdSetLogicOpEnableEXT,
    vfl_vk_disp_vkCmdSetColorBlendEnableEXT,
    vfl_vk_disp_vkCmdSetColorBlendEquationEXT,
    vfl_vk_disp_vkCmdSetColorWriteMaskEXT,
    vfl_vk_disp_vkCmdSetRasterizationStreamEXT,
    vfl_vk_disp_vkCmdSetConservativeRasterizationModeEXT,
    vfl_vk_disp_vkCmdSetExtraPrimitiveOverestimationSizeEXT,
    vfl_vk_disp_vkCmdSetDepthClipEnableEXT,
    vfl_vk_disp_vkCmdSetSampleLocationsEnableEXT,
    vfl_vk_disp_vkCmdSetColorBlendAdvancedEXT,
    vfl_vk_disp_vkCmdSetProvokingVertexModeEXT,
    vfl_vk_disp_vkCmdSetLineRasterizationModeEXT,
    vfl_vk_disp_vkCmdSetLineStippleEnableEXT,
    vfl_vk_disp_vkCmdSetDepthClipNegativeOneToOneEXT,
    vfl_vk_disp_vkCmdSetViewportWScalingEnableNV,
    vfl_vk_disp_vkCmdSetViewportSwizzleNV,
    vfl_vk_disp_vkCmdSetCoverageToColorEnableNV,
    vfl_vk_disp_vkCmdSetCoverageToColorLocationNV,
    vfl_vk_disp_vkCmdSetCoverageModulationModeNV,
    vfl_vk_disp_vkCmdSetCoverageModulationTableEnableNV,
    vfl_vk_disp_vkCmdSetCoverageModulationTableNV,
    vfl_vk_disp_vkCmdSetShadingRateImageEnableNV,
    vfl_vk_disp_vkCmdSetCoverageReductionModeNV,
    vfl_vk_disp_vkCmdSetRepresentativeFragmentTestEnableNV,
    vfl_vk_disp_vkCreatePrivateDataSlot,
    vfl_vk_disp_vkDestroyPrivateDataSlot,
    vfl_vk_disp_vkSetPrivateData,
    vfl_vk_disp_vkGetPrivateData,
    vfl_vk_disp_vkCmdCopyBuffer2,
    vfl_vk_disp_vkCmdCopyImage2,
    vfl_vk_disp_vkCmdBlitImage2,
    vfl_vk_disp_vkCmdCopyBufferToImage2,
    vfl_vk_disp_vkCmdCopyImageToBuffer2,
    vfl_vk_disp_vkCmdResolveImage2,
    vfl_vk_disp_vkGetPhysicalDeviceRefreshableObjectTypesKHR,
    vfl_vk_disp_vkCmdSetFragmentShadingRateKHR,
    vfl_vk_disp_vkGetPhysicalDeviceFragmentShadingRatesKHR,
    vfl_vk_disp_vkCmdSetVertexInputEXT,
    vfl_vk_disp_vkCmdSetColorWriteEnableEXT,
    vfl_vk_disp_vkCmdSetEvent2,
    vfl_vk_disp_vkCmdResetEvent2,
    vfl_vk_disp_vkCmdWaitEvents2,
    vfl_vk_disp_vkCmdPipelineBarrier2,
    vfl_vk_disp_vkQueueSubmit2,
    vfl_vk_disp_vkCmdWriteTimestamp2,
    vfl_vk_disp_vkCopyMemoryToImage,
    vfl_vk_disp_vkCopyImageToMemory,
    vfl_vk_disp_vkCopyImageToImage,
    vfl_vk_disp_vkTransitionImageLayout,
    vfl_vk_disp_vkGetPhysicalDeviceVideoCapabilitiesKHR,
    vfl_vk_disp_vkGetPhysicalDeviceVideoFormatPropertiesKHR,
    vfl_vk_disp_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR,
    vfl_vk_disp_vkCreateVideoSessionKHR,
    vfl_vk_disp_vkDestroyVideoSessionKHR,
    vfl_vk_disp_vkCreateVideoSessionParametersKHR,
    vfl_vk_disp_vkUpdateVideoSessionParametersKHR,
    vfl_vk_disp_vkGetEncodedVideoSessionParametersKHR,
    vfl_vk_disp_vkDestroyVideoSessionParametersKHR,
    vfl_vk_disp_vkGetVideoSessionMemoryRequirementsKHR,
    vfl_vk_disp_vkBindVideoSessionMemoryKHR,
    vfl_vk_disp_vkCmdDecodeVideoKHR,
    vfl_vk_disp_vkCmdBeginVideoCodingKHR,
    vfl_vk_disp_vkCmdControlVideoCodingKHR,
    vfl_vk_disp_vkCmdEndVideoCodingKHR,
    vfl_vk_disp_vkCmdEncodeVideoKHR,
    vfl_vk_disp_vkGetDescriptorSetLayoutSizeEXT,
    vfl_vk_disp_vkGetDescriptorSetLayoutBindingOffsetEXT,
    vfl_vk_disp_vkGetDescriptorEXT,
    vfl_vk_disp_vkCmdBindDescriptorBuffersEXT,
    vfl_vk_disp_vkCmdSetDescriptorBufferOffsetsEXT,
    vfl_vk_disp_vkCmdBindDescriptorBufferEmbeddedSamplersEXT,
    vfl_vk_disp_vkGetBufferOpaqueCaptureDescriptorDataEXT,
    vfl_vk_disp_vkGetImageOpaqueCaptureDescriptorDataEXT,
    vfl_vk_disp_vkGetImageViewOpaqueCaptureDescriptorDataEXT,
    vfl_vk_disp_vkGetSamplerOpaqueCaptureDescriptorDataEXT,
    vfl_vk_disp_vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT,
    vfl_vk_disp_vkSetDeviceMemoryPriorityEXT,
    vfl_vk_disp_vkWaitForPresent2KHR,
    vfl_vk_disp_vkWaitForPresentKHR,
    vfl_vk_disp_vkCmdBeginRendering,
    vfl_vk_disp_vkCmdEndRendering,
    vfl_vk_disp_vkCmdEndRendering2KHR,
    vfl_vk_disp_vkGetImageSubresourceLayout2,
    vfl_vk_disp_vkGetDeviceFaultReportsKHR,
    vfl_vk_disp_vkGetDeviceFaultDebugInfoKHR,
    vfl_vk_disp_vkReleaseSwapchainImagesKHR,
    vfl_vk_disp_vkGetDeviceImageSubresourceLayout,
    vfl_vk_disp_vkMapMemory2,
    vfl_vk_disp_vkUnmapMemory2,
    vfl_vk_disp_vkCreateShadersEXT,
    vfl_vk_disp_vkDestroyShaderEXT,
    vfl_vk_disp_vkGetShaderBinaryDataEXT,
    vfl_vk_disp_vkCmdBindShadersEXT,
    vfl_vk_disp_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR,
    vfl_vk_disp_vkCmdBindDescriptorSets2,
    vfl_vk_disp_vkCmdPushConstants2,
    vfl_vk_disp_vkCmdPushDescriptorSet2,
    vfl_vk_disp_vkCmdPushDescriptorSetWithTemplate2,
    vfl_vk_disp_vkCmdSetDescriptorBufferOffsets2EXT,
    vfl_vk_disp_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT,
    vfl_vk_disp_vkCmdSetRenderingAttachmentLocations,
    vfl_vk_disp_vkCmdSetRenderingInputAttachmentIndices,
    vfl_vk_disp_vkCmdSetDepthClampRangeEXT,
    vfl_vk_disp_vkCmdCopyMemoryKHR,
    vfl_vk_disp_vkCmdCopyMemoryToImageKHR,
    vfl_vk_disp_vkCmdCopyImageToMemoryKHR,
    vfl_vk_disp_vkCmdUpdateMemoryKHR,
    vfl_vk_disp_vkCmdFillMemoryKHR,
    vfl_vk_disp_vkCmdCopyQueryPoolResultsToMemoryKHR,
    vfl_vk_disp_vkCmdBeginConditionalRendering2EXT,
    vfl_vk_disp_vkCmdBindTransformFeedbackBuffers2EXT,
    vfl_vk_disp_vkCmdBeginTransformFeedback2EXT,
    vfl_vk_disp_vkCmdEndTransformFeedback2EXT,
    vfl_vk_disp_vkCmdDrawIndirectByteCount2EXT,
    vfl_vk_disp_vkCmdWriteMarkerToMemoryAMD,
    vfl_vk_disp_vkCmdBindIndexBuffer3KHR,
    vfl_vk_disp_vkCmdBindVertexBuffers3KHR,
    vfl_vk_disp_vkCmdDrawIndirect2KHR,
    vfl_vk_disp_vkCmdDrawIndexedIndirect2KHR,
    vfl_vk_disp_vkCmdDrawIndirectCount2KHR,
    vfl_vk_disp_vkCmdDrawIndexedIndirectCount2KHR,
    vfl_vk_disp_vkCmdDrawMeshTasksIndirect2EXT,
    vfl_vk_disp_vkCmdDrawMeshTasksIndirectCount2EXT,
    vfl_vk_disp_vkCmdDispatchIndirect2KHR,
    vfl_vk_disp_vkCreateAccelerationStructure2KHR,
};
const uint32_t g_vk_gen_dispatch_count = sizeof(g_vk_gen_dispatch) / sizeof(g_vk_gen_dispatch[0]);
