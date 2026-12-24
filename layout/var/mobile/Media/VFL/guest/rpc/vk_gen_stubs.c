/* Auto-generated Vulkan guest stubs - DO NOT EDIT */
#include "vk_marshal.h"
#include "vulkan_core.h"
#include "vfl_rpc_protocol.h"
#include "vfl_vk_rpc_client.h"
#include "vk_handle_map.h"
#include "vk_gen_opcodes.h"
#include "vk_gen_handles.h"
int vfl_vk_gen_call(uint32_t opcode, const void *params, uint32_t plen, void *result, uint32_t *rlen) {
    return vfl_vk_rpc_call(opcode, params, plen, result, rlen);
}
/* guest 侧 codec 的 handle 字段原样保留（ID 已在 guest 侧）；host 侧转换为真实 handle */
static uint64_t VFLVkCodecHandle(uint64_t id) { return id; }

#include "vk_gen_codec.c"

void vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pProperties ? 1 : 0);
    if (pProperties) vfl_vk_pack_VkPhysicalDeviceProperties(&w, pProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pProperties) vfl_vk_unpack_VkPhysicalDeviceProperties(&r, pProperties); }
    (void)_ret;
}
void vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pQueueFamilyPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pQueueFamilyPropertyCount ? (const void *)pQueueFamilyPropertyCount : (const void *)_z, (uint32_t)sizeof(*pQueueFamilyPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pQueueFamilyPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceQueueFamilyProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pQueueFamilyPropertyCount) vfl_vk_r_bytes(&r, pQueueFamilyPropertyCount, (uint32_t)sizeof(*pQueueFamilyPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pQueueFamilyProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pQueueFamilyPropertyCount)); ++_i) vfl_vk_unpack_VkQueueFamilyProperties(&r, &pQueueFamilyProperties[_i]); }
    (void)_ret;
}
void vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties* pMemoryProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pMemoryProperties ? 1 : 0);
    if (pMemoryProperties) vfl_vk_pack_VkPhysicalDeviceMemoryProperties(&w, pMemoryProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceMemoryProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryProperties) vfl_vk_unpack_VkPhysicalDeviceMemoryProperties(&r, pMemoryProperties); }
    (void)_ret;
}
void vkGetPhysicalDeviceFeatures(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures* pFeatures) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pFeatures ? 1 : 0);
    if (pFeatures) vfl_vk_pack_VkPhysicalDeviceFeatures(&w, pFeatures);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceFeatures, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pFeatures) vfl_vk_unpack_VkPhysicalDeviceFeatures(&r, pFeatures); }
    (void)_ret;
}
void vkGetPhysicalDeviceFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties* pFormatProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &format, (uint32_t)sizeof(format));
    vfl_vk_w_u32(&w, pFormatProperties ? 1 : 0);
    if (pFormatProperties) vfl_vk_pack_VkFormatProperties(&w, pFormatProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceFormatProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pFormatProperties) vfl_vk_unpack_VkFormatProperties(&r, pFormatProperties); }
    (void)_ret;
}
VkResult vkGetPhysicalDeviceImageFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkImageTiling tiling, VkImageUsageFlags usage, VkImageCreateFlags flags, VkImageFormatProperties* pImageFormatProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &format, (uint32_t)sizeof(format));
    vfl_vk_w_bytes(&w, &type, (uint32_t)sizeof(type));
    vfl_vk_w_bytes(&w, &tiling, (uint32_t)sizeof(tiling));
    vfl_vk_w_bytes(&w, &usage, (uint32_t)sizeof(usage));
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    vfl_vk_w_u32(&w, pImageFormatProperties ? 1 : 0);
    if (pImageFormatProperties) vfl_vk_pack_VkImageFormatProperties(&w, pImageFormatProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceImageFormatProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pImageFormatProperties) vfl_vk_unpack_VkImageFormatProperties(&r, pImageFormatProperties); }
    return (VkResult)_ret;
}
VkResult vkEnumerateDeviceLayerProperties(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkLayerProperties* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkEnumerateDeviceLayerProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkLayerProperties(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkFlushMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &memoryRangeCount, (uint32_t)sizeof(memoryRangeCount));
    { uint32_t _n = (uint32_t)(memoryRangeCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pMemoryRanges) vfl_vk_pack_VkMappedMemoryRange(&w, &pMemoryRanges[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkFlushMappedMemoryRanges, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkInvalidateMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &memoryRangeCount, (uint32_t)sizeof(memoryRangeCount));
    { uint32_t _n = (uint32_t)(memoryRangeCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pMemoryRanges) vfl_vk_pack_VkMappedMemoryRange(&w, &pMemoryRanges[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkInvalidateMappedMemoryRanges, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkGetDeviceMemoryCommitment(VkDevice device, VkDeviceMemory memory, VkDeviceSize* pCommittedMemoryInBytes) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)memory);
    { uint8_t _z[sizeof(*pCommittedMemoryInBytes)] = {0}; vfl_vk_w_bytes(&w, pCommittedMemoryInBytes ? (const void *)pCommittedMemoryInBytes : (const void *)_z, (uint32_t)sizeof(*pCommittedMemoryInBytes)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceMemoryCommitment, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pCommittedMemoryInBytes) vfl_vk_r_bytes(&r, pCommittedMemoryInBytes, (uint32_t)sizeof(*pCommittedMemoryInBytes));
    (void)_ret;
}
void vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_u32(&w, pMemoryRequirements ? 1 : 0);
    if (pMemoryRequirements) vfl_vk_pack_VkMemoryRequirements(&w, pMemoryRequirements);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetBufferMemoryRequirements, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryRequirements) vfl_vk_unpack_VkMemoryRequirements(&r, pMemoryRequirements); }
    (void)_ret;
}
VkResult vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_u64(&w, (uint64_t)memory);
    vfl_vk_w_bytes(&w, &memoryOffset, (uint32_t)sizeof(memoryOffset));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkBindBufferMemory, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkGetImageSparseMemoryRequirements(VkDevice device, VkImage image, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements* pSparseMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)image);
    { uint8_t _z[sizeof(*pSparseMemoryRequirementCount)] = {0}; vfl_vk_w_bytes(&w, pSparseMemoryRequirementCount ? (const void *)pSparseMemoryRequirementCount : (const void *)_z, (uint32_t)sizeof(*pSparseMemoryRequirementCount)); }
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageSparseMemoryRequirements, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_r_bytes(&r, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pSparseMemoryRequirements) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pSparseMemoryRequirementCount)); ++_i) vfl_vk_unpack_VkSparseImageMemoryRequirements(&r, &pSparseMemoryRequirements[_i]); }
    (void)_ret;
}
void vkGetPhysicalDeviceSparseImageFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkSampleCountFlagBits samples, VkImageUsageFlags usage, VkImageTiling tiling, uint32_t* pPropertyCount, VkSparseImageFormatProperties* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &format, (uint32_t)sizeof(format));
    vfl_vk_w_bytes(&w, &type, (uint32_t)sizeof(type));
    vfl_vk_w_bytes(&w, &samples, (uint32_t)sizeof(samples));
    vfl_vk_w_bytes(&w, &usage, (uint32_t)sizeof(usage));
    vfl_vk_w_bytes(&w, &tiling, (uint32_t)sizeof(tiling));
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSparseImageFormatProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkSparseImageFormatProperties(&r, &pProperties[_i]); }
    (void)_ret;
}
VkResult vkQueueBindSparse(VkQueue queue, uint32_t bindInfoCount, const VkBindSparseInfo* pBindInfo, VkFence fence) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)queue);
    vfl_vk_w_bytes(&w, &bindInfoCount, (uint32_t)sizeof(bindInfoCount));
    { uint32_t _n = (uint32_t)(bindInfoCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBindInfo) vfl_vk_pack_VkBindSparseInfo(&w, &pBindInfo[_i]); }
    vfl_vk_w_u64(&w, (uint64_t)fence);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkQueueBindSparse, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkGetFenceStatus(VkDevice device, VkFence fence) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)fence);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetFenceStatus, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkCreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkSemaphoreCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pSemaphore_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkSemaphore, 0, &_pSemaphore_id);
    vfl_vk_w_u64(&w, _pSemaphore_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateSemaphore, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pSemaphore = (VkSemaphore)_pSemaphore_id;
    return (VkResult)_ret;
}
void vkDestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)semaphore);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroySemaphore, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateEvent(VkDevice device, const VkEventCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkEvent* pEvent) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkEventCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pEvent_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkEvent, 0, &_pEvent_id);
    vfl_vk_w_u64(&w, _pEvent_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateEvent, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pEvent = (VkEvent)_pEvent_id;
    return (VkResult)_ret;
}
void vkDestroyEvent(VkDevice device, VkEvent event, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)event);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyEvent, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetEventStatus(VkDevice device, VkEvent event) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)event);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetEventStatus, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkSetEvent(VkDevice device, VkEvent event) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)event);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkSetEvent, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkResetEvent(VkDevice device, VkEvent event) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)event);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkResetEvent, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkCreateQueryPool(VkDevice device, const VkQueryPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkQueryPool* pQueryPool) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkQueryPoolCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pQueryPool_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkQueryPool, 0, &_pQueryPool_id);
    vfl_vk_w_u64(&w, _pQueryPool_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateQueryPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pQueryPool = (VkQueryPool)_pQueryPool_id;
    return (VkResult)_ret;
}
void vkDestroyQueryPool(VkDevice device, VkQueryPool queryPool, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyQueryPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetQueryPoolResults(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, size_t dataSize, void* pData, VkDeviceSize stride, VkQueryResultFlags flags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &firstQuery, (uint32_t)sizeof(firstQuery));
    vfl_vk_w_bytes(&w, &queryCount, (uint32_t)sizeof(queryCount));
    vfl_vk_w_bytes(&w, &dataSize, (uint32_t)sizeof(dataSize));
    vfl_vk_w_u32(&w, 0);
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetQueryPoolResults, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkResetQueryPool(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &firstQuery, (uint32_t)sizeof(firstQuery));
    vfl_vk_w_bytes(&w, &queryCount, (uint32_t)sizeof(queryCount));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkResetQueryPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkBufferCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pBuffer_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkBuffer, 0, &_pBuffer_id);
    vfl_vk_w_u64(&w, _pBuffer_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pBuffer = (VkBuffer)_pBuffer_id;
    return (VkResult)_ret;
}
void vkDestroyBuffer(VkDevice device, VkBuffer buffer, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateBufferView(VkDevice device, const VkBufferViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBufferView* pView) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkBufferViewCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pView_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkBufferView, 0, &_pView_id);
    vfl_vk_w_u64(&w, _pView_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateBufferView, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pView = (VkBufferView)_pView_id;
    return (VkResult)_ret;
}
void vkDestroyBufferView(VkDevice device, VkBufferView bufferView, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)bufferView);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyBufferView, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkGetImageSubresourceLayout(VkDevice device, VkImage image, const VkImageSubresource* pSubresource, VkSubresourceLayout* pLayout) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)image);
    vfl_vk_w_u32(&w, pSubresource ? 1 : 0);
    if (pSubresource) vfl_vk_pack_VkImageSubresource(&w, pSubresource);
    vfl_vk_w_u32(&w, pLayout ? 1 : 0);
    if (pLayout) vfl_vk_pack_VkSubresourceLayout(&w, pLayout);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageSubresourceLayout, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pLayout) vfl_vk_unpack_VkSubresourceLayout(&r, pLayout); }
    (void)_ret;
}
VkResult vkCreateImageView(VkDevice device, const VkImageViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImageView* pView) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkImageViewCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pView_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkImageView, 0, &_pView_id);
    vfl_vk_w_u64(&w, _pView_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateImageView, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pView = (VkImageView)_pView_id;
    return (VkResult)_ret;
}
void vkDestroyImageView(VkDevice device, VkImageView imageView, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)imageView);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyImageView, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkShaderModuleCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pShaderModule_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkShaderModule, 0, &_pShaderModule_id);
    vfl_vk_w_u64(&w, _pShaderModule_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateShaderModule, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pShaderModule = (VkShaderModule)_pShaderModule_id;
    return (VkResult)_ret;
}
void vkDestroyShaderModule(VkDevice device, VkShaderModule shaderModule, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)shaderModule);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyShaderModule, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreatePipelineCache(VkDevice device, const VkPipelineCacheCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineCache* pPipelineCache) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkPipelineCacheCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pPipelineCache_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkPipelineCache, 0, &_pPipelineCache_id);
    vfl_vk_w_u64(&w, _pPipelineCache_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreatePipelineCache, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pPipelineCache = (VkPipelineCache)_pPipelineCache_id;
    return (VkResult)_ret;
}
void vkDestroyPipelineCache(VkDevice device, VkPipelineCache pipelineCache, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)pipelineCache);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyPipelineCache, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPipelineCacheData(VkDevice device, VkPipelineCache pipelineCache, size_t* pDataSize, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)pipelineCache);
    { uint8_t _z[sizeof(*pDataSize)] = {0}; vfl_vk_w_bytes(&w, pDataSize ? (const void *)pDataSize : (const void *)_z, (uint32_t)sizeof(*pDataSize)); }
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPipelineCacheData, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pDataSize) vfl_vk_r_bytes(&r, pDataSize, (uint32_t)sizeof(*pDataSize));
    return (VkResult)_ret;
}
VkResult vkMergePipelineCaches(VkDevice device, VkPipelineCache dstCache, uint32_t srcCacheCount, const VkPipelineCache* pSrcCaches) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)dstCache);
    vfl_vk_w_bytes(&w, &srcCacheCount, (uint32_t)sizeof(srcCacheCount));
    uint32_t _pSrcCaches_n = (uint32_t)(srcCacheCount);
    uint64_t _pSrcCaches_ids[_pSrcCaches_n ? _pSrcCaches_n : 1];
    for (uint32_t _i = 0; _i < _pSrcCaches_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkPipelineCache, 0, &_pSrcCaches_ids[_i]);
    vfl_vk_w_u32(&w, _pSrcCaches_n);
    for (uint32_t _i = 0; _i < _pSrcCaches_n; ++_i) vfl_vk_w_u64(&w, _pSrcCaches_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkMergePipelineCaches, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkCreatePipelineBinariesKHR(VkDevice device, const VkPipelineBinaryCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineBinaryHandlesInfoKHR* pBinaries) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkPipelineBinaryCreateInfoKHR(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    vfl_vk_w_u32(&w, pBinaries ? 1 : 0);
    if (pBinaries) vfl_vk_pack_VkPipelineBinaryHandlesInfoKHR(&w, pBinaries);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreatePipelineBinariesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pBinaries) vfl_vk_unpack_VkPipelineBinaryHandlesInfoKHR(&r, pBinaries); }
    return (VkResult)_ret;
}
void vkDestroyPipelineBinaryKHR(VkDevice device, VkPipelineBinaryKHR pipelineBinary, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)pipelineBinary);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyPipelineBinaryKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPipelineKeyKHR(VkDevice device, const VkPipelineCreateInfoKHR* pPipelineCreateInfo, VkPipelineBinaryKeyKHR* pPipelineKey) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pPipelineCreateInfo ? 1 : 0);
    if (pPipelineCreateInfo) vfl_vk_pack_VkPipelineCreateInfoKHR(&w, pPipelineCreateInfo);
    vfl_vk_w_u32(&w, pPipelineKey ? 1 : 0);
    if (pPipelineKey) vfl_vk_pack_VkPipelineBinaryKeyKHR(&w, pPipelineKey);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPipelineKeyKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pPipelineKey) vfl_vk_unpack_VkPipelineBinaryKeyKHR(&r, pPipelineKey); }
    return (VkResult)_ret;
}
VkResult vkGetPipelineBinaryDataKHR(VkDevice device, const VkPipelineBinaryDataInfoKHR* pInfo, VkPipelineBinaryKeyKHR* pPipelineBinaryKey, size_t* pPipelineBinaryDataSize, void* pPipelineBinaryData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkPipelineBinaryDataInfoKHR(&w, pInfo);
    vfl_vk_w_u32(&w, pPipelineBinaryKey ? 1 : 0);
    if (pPipelineBinaryKey) vfl_vk_pack_VkPipelineBinaryKeyKHR(&w, pPipelineBinaryKey);
    { uint8_t _z[sizeof(*pPipelineBinaryDataSize)] = {0}; vfl_vk_w_bytes(&w, pPipelineBinaryDataSize ? (const void *)pPipelineBinaryDataSize : (const void *)_z, (uint32_t)sizeof(*pPipelineBinaryDataSize)); }
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPipelineBinaryDataKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pPipelineBinaryKey) vfl_vk_unpack_VkPipelineBinaryKeyKHR(&r, pPipelineBinaryKey); }
    if (pPipelineBinaryDataSize) vfl_vk_r_bytes(&r, pPipelineBinaryDataSize, (uint32_t)sizeof(*pPipelineBinaryDataSize));
    return (VkResult)_ret;
}
VkResult vkReleaseCapturedPipelineDataKHR(VkDevice device, const VkReleaseCapturedPipelineDataInfoKHR* pInfo, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkReleaseCapturedPipelineDataInfoKHR(&w, pInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkReleaseCapturedPipelineDataKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkCreateGraphicsPipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkGraphicsPipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)pipelineCache);
    vfl_vk_w_bytes(&w, &createInfoCount, (uint32_t)sizeof(createInfoCount));
    { uint32_t _n = (uint32_t)(createInfoCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pCreateInfos) vfl_vk_pack_VkGraphicsPipelineCreateInfo(&w, &pCreateInfos[_i]); }
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint32_t _pPipelines_n = (uint32_t)(createInfoCount);
    uint64_t _pPipelines_ids[_pPipelines_n ? _pPipelines_n : 1];
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkPipeline, 0, &_pPipelines_ids[_i]);
    vfl_vk_w_u32(&w, _pPipelines_n);
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) vfl_vk_w_u64(&w, _pPipelines_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateGraphicsPipelines, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) pPipelines[_i] = (VkPipeline)_pPipelines_ids[_i];
    return (VkResult)_ret;
}
VkResult vkCreateComputePipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkComputePipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)pipelineCache);
    vfl_vk_w_bytes(&w, &createInfoCount, (uint32_t)sizeof(createInfoCount));
    { uint32_t _n = (uint32_t)(createInfoCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pCreateInfos) vfl_vk_pack_VkComputePipelineCreateInfo(&w, &pCreateInfos[_i]); }
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint32_t _pPipelines_n = (uint32_t)(createInfoCount);
    uint64_t _pPipelines_ids[_pPipelines_n ? _pPipelines_n : 1];
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkPipeline, 0, &_pPipelines_ids[_i]);
    vfl_vk_w_u32(&w, _pPipelines_n);
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) vfl_vk_w_u64(&w, _pPipelines_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateComputePipelines, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) pPipelines[_i] = (VkPipeline)_pPipelines_ids[_i];
    return (VkResult)_ret;
}
void vkDestroyPipeline(VkDevice device, VkPipeline pipeline, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)pipeline);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyPipeline, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreatePipelineLayout(VkDevice device, const VkPipelineLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineLayout* pPipelineLayout) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkPipelineLayoutCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pPipelineLayout_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkPipelineLayout, 0, &_pPipelineLayout_id);
    vfl_vk_w_u64(&w, _pPipelineLayout_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreatePipelineLayout, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pPipelineLayout = (VkPipelineLayout)_pPipelineLayout_id;
    return (VkResult)_ret;
}
void vkDestroyPipelineLayout(VkDevice device, VkPipelineLayout pipelineLayout, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)pipelineLayout);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyPipelineLayout, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateSampler(VkDevice device, const VkSamplerCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSampler* pSampler) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkSamplerCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pSampler_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkSampler, 0, &_pSampler_id);
    vfl_vk_w_u64(&w, _pSampler_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateSampler, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pSampler = (VkSampler)_pSampler_id;
    return (VkResult)_ret;
}
void vkDestroySampler(VkDevice device, VkSampler sampler, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)sampler);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroySampler, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkDescriptorSetLayoutCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pSetLayout_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkDescriptorSetLayout, 0, &_pSetLayout_id);
    vfl_vk_w_u64(&w, _pSetLayout_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateDescriptorSetLayout, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pSetLayout = (VkDescriptorSetLayout)_pSetLayout_id;
    return (VkResult)_ret;
}
void vkDestroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)descriptorSetLayout);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyDescriptorSetLayout, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateDescriptorPool(VkDevice device, const VkDescriptorPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorPool* pDescriptorPool) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkDescriptorPoolCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pDescriptorPool_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkDescriptorPool, 0, &_pDescriptorPool_id);
    vfl_vk_w_u64(&w, _pDescriptorPool_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateDescriptorPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pDescriptorPool = (VkDescriptorPool)_pDescriptorPool_id;
    return (VkResult)_ret;
}
void vkDestroyDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)descriptorPool);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyDescriptorPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkResetDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, VkDescriptorPoolResetFlags flags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)descriptorPool);
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkResetDescriptorPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkAllocateDescriptorSets(VkDevice device, const VkDescriptorSetAllocateInfo* pAllocateInfo, VkDescriptorSet* pDescriptorSets) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pAllocateInfo ? 1 : 0);
    if (pAllocateInfo) vfl_vk_pack_VkDescriptorSetAllocateInfo(&w, pAllocateInfo);
    uint64_t _pDescriptorSets_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkDescriptorSet, 0, &_pDescriptorSets_id);
    vfl_vk_w_u64(&w, _pDescriptorSets_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkAllocateDescriptorSets, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pDescriptorSets = (VkDescriptorSet)_pDescriptorSets_id;
    return (VkResult)_ret;
}
VkResult vkFreeDescriptorSets(VkDevice device, VkDescriptorPool descriptorPool, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)descriptorPool);
    vfl_vk_w_bytes(&w, &descriptorSetCount, (uint32_t)sizeof(descriptorSetCount));
    uint32_t _pDescriptorSets_n = (uint32_t)(descriptorSetCount);
    uint64_t _pDescriptorSets_ids[_pDescriptorSets_n ? _pDescriptorSets_n : 1];
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkDescriptorSet, 0, &_pDescriptorSets_ids[_i]);
    vfl_vk_w_u32(&w, _pDescriptorSets_n);
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) vfl_vk_w_u64(&w, _pDescriptorSets_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkFreeDescriptorSets, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkUpdateDescriptorSets(VkDevice device, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet* pDescriptorCopies) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &descriptorWriteCount, (uint32_t)sizeof(descriptorWriteCount));
    { uint32_t _n = (uint32_t)(descriptorWriteCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pDescriptorWrites) vfl_vk_pack_VkWriteDescriptorSet(&w, &pDescriptorWrites[_i]); }
    vfl_vk_w_bytes(&w, &descriptorCopyCount, (uint32_t)sizeof(descriptorCopyCount));
    { uint32_t _n = (uint32_t)(descriptorCopyCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pDescriptorCopies) vfl_vk_pack_VkCopyDescriptorSet(&w, &pDescriptorCopies[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkUpdateDescriptorSets, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateFramebuffer(VkDevice device, const VkFramebufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFramebuffer* pFramebuffer) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkFramebufferCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pFramebuffer_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkFramebuffer, 0, &_pFramebuffer_id);
    vfl_vk_w_u64(&w, _pFramebuffer_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateFramebuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pFramebuffer = (VkFramebuffer)_pFramebuffer_id;
    return (VkResult)_ret;
}
void vkDestroyFramebuffer(VkDevice device, VkFramebuffer framebuffer, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)framebuffer);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyFramebuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateRenderPass(VkDevice device, const VkRenderPassCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkRenderPassCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pRenderPass_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkRenderPass, 0, &_pRenderPass_id);
    vfl_vk_w_u64(&w, _pRenderPass_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateRenderPass, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pRenderPass = (VkRenderPass)_pRenderPass_id;
    return (VkResult)_ret;
}
void vkDestroyRenderPass(VkDevice device, VkRenderPass renderPass, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)renderPass);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyRenderPass, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkGetRenderAreaGranularity(VkDevice device, VkRenderPass renderPass, VkExtent2D* pGranularity) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)renderPass);
    vfl_vk_w_u32(&w, pGranularity ? 1 : 0);
    if (pGranularity) vfl_vk_pack_VkExtent2D(&w, pGranularity);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetRenderAreaGranularity, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pGranularity) vfl_vk_unpack_VkExtent2D(&r, pGranularity); }
    (void)_ret;
}
void vkGetRenderingAreaGranularity(VkDevice device, const VkRenderingAreaInfo* pRenderingAreaInfo, VkExtent2D* pGranularity) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pRenderingAreaInfo ? 1 : 0);
    if (pRenderingAreaInfo) vfl_vk_pack_VkRenderingAreaInfo(&w, pRenderingAreaInfo);
    vfl_vk_w_u32(&w, pGranularity ? 1 : 0);
    if (pGranularity) vfl_vk_pack_VkExtent2D(&w, pGranularity);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetRenderingAreaGranularity, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pGranularity) vfl_vk_unpack_VkExtent2D(&r, pGranularity); }
    (void)_ret;
}
VkResult vkCreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkCommandPoolCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pCommandPool_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkCommandPool, 0, &_pCommandPool_id);
    vfl_vk_w_u64(&w, _pCommandPool_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateCommandPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pCommandPool = (VkCommandPool)_pCommandPool_id;
    return (VkResult)_ret;
}
VkResult vkResetCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolResetFlags flags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)commandPool);
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkResetCommandPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkResetCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkResetCommandBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    vfl_vk_w_u64(&w, (uint64_t)pipeline);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindPipeline, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetAttachmentFeedbackLoopEnableEXT(VkCommandBuffer commandBuffer, VkImageAspectFlags aspectMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &aspectMask, (uint32_t)sizeof(aspectMask));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetAttachmentFeedbackLoopEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetViewport(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewport* pViewports) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstViewport, (uint32_t)sizeof(firstViewport));
    vfl_vk_w_bytes(&w, &viewportCount, (uint32_t)sizeof(viewportCount));
    { uint32_t _n = (uint32_t)(viewportCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pViewports) vfl_vk_pack_VkViewport(&w, &pViewports[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetViewport, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetScissor(VkCommandBuffer commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const VkRect2D* pScissors) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstScissor, (uint32_t)sizeof(firstScissor));
    vfl_vk_w_bytes(&w, &scissorCount, (uint32_t)sizeof(scissorCount));
    { uint32_t _n = (uint32_t)(scissorCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pScissors) vfl_vk_pack_VkRect2D(&w, &pScissors[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetScissor, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetLineWidth(VkCommandBuffer commandBuffer, float lineWidth) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &lineWidth, (uint32_t)sizeof(lineWidth));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetLineWidth, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthBias(VkCommandBuffer commandBuffer, float depthBiasConstantFactor, float depthBiasClamp, float depthBiasSlopeFactor) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthBiasConstantFactor, (uint32_t)sizeof(depthBiasConstantFactor));
    vfl_vk_w_bytes(&w, &depthBiasClamp, (uint32_t)sizeof(depthBiasClamp));
    vfl_vk_w_bytes(&w, &depthBiasSlopeFactor, (uint32_t)sizeof(depthBiasSlopeFactor));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthBias, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetBlendConstants(VkCommandBuffer commandBuffer, const float* blendConstants) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    { uint8_t _z[sizeof(*blendConstants)] = {0}; vfl_vk_w_bytes(&w, blendConstants ? (const void *)blendConstants : (const void *)_z, (uint32_t)sizeof(*blendConstants)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetBlendConstants, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthBounds(VkCommandBuffer commandBuffer, float minDepthBounds, float maxDepthBounds) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &minDepthBounds, (uint32_t)sizeof(minDepthBounds));
    vfl_vk_w_bytes(&w, &maxDepthBounds, (uint32_t)sizeof(maxDepthBounds));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthBounds, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetStencilCompareMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t compareMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &faceMask, (uint32_t)sizeof(faceMask));
    vfl_vk_w_bytes(&w, &compareMask, (uint32_t)sizeof(compareMask));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetStencilCompareMask, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetStencilWriteMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t writeMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &faceMask, (uint32_t)sizeof(faceMask));
    vfl_vk_w_bytes(&w, &writeMask, (uint32_t)sizeof(writeMask));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetStencilWriteMask, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetStencilReference(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t reference) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &faceMask, (uint32_t)sizeof(faceMask));
    vfl_vk_w_bytes(&w, &reference, (uint32_t)sizeof(reference));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetStencilReference, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t* pDynamicOffsets) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    vfl_vk_w_u64(&w, (uint64_t)layout);
    vfl_vk_w_bytes(&w, &firstSet, (uint32_t)sizeof(firstSet));
    vfl_vk_w_bytes(&w, &descriptorSetCount, (uint32_t)sizeof(descriptorSetCount));
    uint32_t _pDescriptorSets_n = (uint32_t)(descriptorSetCount);
    uint64_t _pDescriptorSets_ids[_pDescriptorSets_n ? _pDescriptorSets_n : 1];
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkDescriptorSet, 0, &_pDescriptorSets_ids[_i]);
    vfl_vk_w_u32(&w, _pDescriptorSets_n);
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) vfl_vk_w_u64(&w, _pDescriptorSets_ids[_i]);
    vfl_vk_w_bytes(&w, &dynamicOffsetCount, (uint32_t)sizeof(dynamicOffsetCount));
    { uint32_t _n = (uint32_t)(dynamicOffsetCount); vfl_vk_w_u32(&w, _n); if (_n && pDynamicOffsets) vfl_vk_w_bytes(&w, pDynamicOffsets, _n * (uint32_t)sizeof(*pDynamicOffsets)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindDescriptorSets, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindIndexBuffer(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkIndexType indexType) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    vfl_vk_w_bytes(&w, &indexType, (uint32_t)sizeof(indexType));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindIndexBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindVertexBuffers(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstBinding, (uint32_t)sizeof(firstBinding));
    vfl_vk_w_bytes(&w, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBuffers_n = (uint32_t)(bindingCount);
    uint64_t _pBuffers_ids[_pBuffers_n ? _pBuffers_n : 1];
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkBuffer, 0, &_pBuffers_ids[_i]);
    vfl_vk_w_u32(&w, _pBuffers_n);
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) vfl_vk_w_u64(&w, _pBuffers_ids[_i]);
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); if (_n && pOffsets) vfl_vk_w_bytes(&w, pOffsets, _n * (uint32_t)sizeof(*pOffsets)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindVertexBuffers, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDraw(VkCommandBuffer commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &vertexCount, (uint32_t)sizeof(vertexCount));
    vfl_vk_w_bytes(&w, &instanceCount, (uint32_t)sizeof(instanceCount));
    vfl_vk_w_bytes(&w, &firstVertex, (uint32_t)sizeof(firstVertex));
    vfl_vk_w_bytes(&w, &firstInstance, (uint32_t)sizeof(firstInstance));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDraw, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndexed(VkCommandBuffer commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &indexCount, (uint32_t)sizeof(indexCount));
    vfl_vk_w_bytes(&w, &instanceCount, (uint32_t)sizeof(instanceCount));
    vfl_vk_w_bytes(&w, &firstIndex, (uint32_t)sizeof(firstIndex));
    vfl_vk_w_bytes(&w, &vertexOffset, (uint32_t)sizeof(vertexOffset));
    vfl_vk_w_bytes(&w, &firstInstance, (uint32_t)sizeof(firstInstance));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndexed, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawMultiEXT(VkCommandBuffer commandBuffer, uint32_t drawCount, const VkMultiDrawInfoEXT* pVertexInfo, uint32_t instanceCount, uint32_t firstInstance, uint32_t stride) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &drawCount, (uint32_t)sizeof(drawCount));
    { uint32_t _n = (uint32_t)(drawCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pVertexInfo) vfl_vk_pack_VkMultiDrawInfoEXT(&w, &pVertexInfo[_i]); }
    vfl_vk_w_bytes(&w, &instanceCount, (uint32_t)sizeof(instanceCount));
    vfl_vk_w_bytes(&w, &firstInstance, (uint32_t)sizeof(firstInstance));
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawMultiEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawMultiIndexedEXT(VkCommandBuffer commandBuffer, uint32_t drawCount, const VkMultiDrawIndexedInfoEXT* pIndexInfo, uint32_t instanceCount, uint32_t firstInstance, uint32_t stride, const int32_t* pVertexOffset) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &drawCount, (uint32_t)sizeof(drawCount));
    { uint32_t _n = (uint32_t)(drawCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pIndexInfo) vfl_vk_pack_VkMultiDrawIndexedInfoEXT(&w, &pIndexInfo[_i]); }
    vfl_vk_w_bytes(&w, &instanceCount, (uint32_t)sizeof(instanceCount));
    vfl_vk_w_bytes(&w, &firstInstance, (uint32_t)sizeof(firstInstance));
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    { uint8_t _z[sizeof(*pVertexOffset)] = {0}; vfl_vk_w_bytes(&w, pVertexOffset ? (const void *)pVertexOffset : (const void *)_z, (uint32_t)sizeof(*pVertexOffset)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawMultiIndexedEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    vfl_vk_w_bytes(&w, &drawCount, (uint32_t)sizeof(drawCount));
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndirect, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndexedIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    vfl_vk_w_bytes(&w, &drawCount, (uint32_t)sizeof(drawCount));
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndexedIndirect, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDispatch(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &groupCountX, (uint32_t)sizeof(groupCountX));
    vfl_vk_w_bytes(&w, &groupCountY, (uint32_t)sizeof(groupCountY));
    vfl_vk_w_bytes(&w, &groupCountZ, (uint32_t)sizeof(groupCountZ));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDispatch, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDispatchIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDispatchIndirect, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyBuffer(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferCopy* pRegions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)srcBuffer);
    vfl_vk_w_u64(&w, (uint64_t)dstBuffer);
    vfl_vk_w_bytes(&w, &regionCount, (uint32_t)sizeof(regionCount));
    { uint32_t _n = (uint32_t)(regionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRegions) vfl_vk_pack_VkBufferCopy(&w, &pRegions[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageCopy* pRegions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)srcImage);
    vfl_vk_w_bytes(&w, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    vfl_vk_w_u64(&w, (uint64_t)dstImage);
    vfl_vk_w_bytes(&w, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    vfl_vk_w_bytes(&w, &regionCount, (uint32_t)sizeof(regionCount));
    { uint32_t _n = (uint32_t)(regionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRegions) vfl_vk_pack_VkImageCopy(&w, &pRegions[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyImage, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBlitImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageBlit* pRegions, VkFilter filter) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)srcImage);
    vfl_vk_w_bytes(&w, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    vfl_vk_w_u64(&w, (uint64_t)dstImage);
    vfl_vk_w_bytes(&w, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    vfl_vk_w_bytes(&w, &regionCount, (uint32_t)sizeof(regionCount));
    { uint32_t _n = (uint32_t)(regionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRegions) vfl_vk_pack_VkImageBlit(&w, &pRegions[_i]); }
    vfl_vk_w_bytes(&w, &filter, (uint32_t)sizeof(filter));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBlitImage, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)srcBuffer);
    vfl_vk_w_u64(&w, (uint64_t)dstImage);
    vfl_vk_w_bytes(&w, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    vfl_vk_w_bytes(&w, &regionCount, (uint32_t)sizeof(regionCount));
    { uint32_t _n = (uint32_t)(regionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRegions) vfl_vk_pack_VkBufferImageCopy(&w, &pRegions[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyBufferToImage, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)srcImage);
    vfl_vk_w_bytes(&w, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    vfl_vk_w_u64(&w, (uint64_t)dstBuffer);
    vfl_vk_w_bytes(&w, &regionCount, (uint32_t)sizeof(regionCount));
    { uint32_t _n = (uint32_t)(regionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRegions) vfl_vk_pack_VkBufferImageCopy(&w, &pRegions[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyImageToBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyMemoryIndirectKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryIndirectInfoKHR* pCopyMemoryIndirectInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyMemoryIndirectInfo ? 1 : 0);
    if (pCopyMemoryIndirectInfo) vfl_vk_pack_VkCopyMemoryIndirectInfoKHR(&w, pCopyMemoryIndirectInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyMemoryIndirectKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyMemoryToImageIndirectKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryToImageIndirectInfoKHR* pCopyMemoryToImageIndirectInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyMemoryToImageIndirectInfo ? 1 : 0);
    if (pCopyMemoryToImageIndirectInfo) vfl_vk_pack_VkCopyMemoryToImageIndirectInfoKHR(&w, pCopyMemoryToImageIndirectInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyMemoryToImageIndirectKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdUpdateBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize dataSize, const void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)dstBuffer);
    vfl_vk_w_bytes(&w, &dstOffset, (uint32_t)sizeof(dstOffset));
    vfl_vk_w_bytes(&w, &dataSize, (uint32_t)sizeof(dataSize));
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdUpdateBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdFillBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize size, uint32_t data) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)dstBuffer);
    vfl_vk_w_bytes(&w, &dstOffset, (uint32_t)sizeof(dstOffset));
    vfl_vk_w_bytes(&w, &size, (uint32_t)sizeof(size));
    vfl_vk_w_bytes(&w, &data, (uint32_t)sizeof(data));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdFillBuffer, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdClearDepthStencilImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearDepthStencilValue* pDepthStencil, uint32_t rangeCount, const VkImageSubresourceRange* pRanges) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)image);
    vfl_vk_w_bytes(&w, &imageLayout, (uint32_t)sizeof(imageLayout));
    vfl_vk_w_u32(&w, pDepthStencil ? 1 : 0);
    if (pDepthStencil) vfl_vk_pack_VkClearDepthStencilValue(&w, pDepthStencil);
    vfl_vk_w_bytes(&w, &rangeCount, (uint32_t)sizeof(rangeCount));
    { uint32_t _n = (uint32_t)(rangeCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRanges) vfl_vk_pack_VkImageSubresourceRange(&w, &pRanges[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdClearDepthStencilImage, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdClearAttachments(VkCommandBuffer commandBuffer, uint32_t attachmentCount, const VkClearAttachment* pAttachments, uint32_t rectCount, const VkClearRect* pRects) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    { uint32_t _n = (uint32_t)(attachmentCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pAttachments) vfl_vk_pack_VkClearAttachment(&w, &pAttachments[_i]); }
    vfl_vk_w_bytes(&w, &rectCount, (uint32_t)sizeof(rectCount));
    { uint32_t _n = (uint32_t)(rectCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRects) vfl_vk_pack_VkClearRect(&w, &pRects[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdClearAttachments, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdResolveImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageResolve* pRegions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)srcImage);
    vfl_vk_w_bytes(&w, &srcImageLayout, (uint32_t)sizeof(srcImageLayout));
    vfl_vk_w_u64(&w, (uint64_t)dstImage);
    vfl_vk_w_bytes(&w, &dstImageLayout, (uint32_t)sizeof(dstImageLayout));
    vfl_vk_w_bytes(&w, &regionCount, (uint32_t)sizeof(regionCount));
    { uint32_t _n = (uint32_t)(regionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pRegions) vfl_vk_pack_VkImageResolve(&w, &pRegions[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdResolveImage, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetEvent(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags stageMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)event);
    vfl_vk_w_bytes(&w, &stageMask, (uint32_t)sizeof(stageMask));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetEvent, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdResetEvent(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags stageMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)event);
    vfl_vk_w_bytes(&w, &stageMask, (uint32_t)sizeof(stageMask));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdResetEvent, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdWaitEvents(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &eventCount, (uint32_t)sizeof(eventCount));
    uint32_t _pEvents_n = (uint32_t)(eventCount);
    uint64_t _pEvents_ids[_pEvents_n ? _pEvents_n : 1];
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkEvent, 0, &_pEvents_ids[_i]);
    vfl_vk_w_u32(&w, _pEvents_n);
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) vfl_vk_w_u64(&w, _pEvents_ids[_i]);
    vfl_vk_w_bytes(&w, &srcStageMask, (uint32_t)sizeof(srcStageMask));
    vfl_vk_w_bytes(&w, &dstStageMask, (uint32_t)sizeof(dstStageMask));
    vfl_vk_w_bytes(&w, &memoryBarrierCount, (uint32_t)sizeof(memoryBarrierCount));
    { uint32_t _n = (uint32_t)(memoryBarrierCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pMemoryBarriers) vfl_vk_pack_VkMemoryBarrier(&w, &pMemoryBarriers[_i]); }
    vfl_vk_w_bytes(&w, &bufferMemoryBarrierCount, (uint32_t)sizeof(bufferMemoryBarrierCount));
    { uint32_t _n = (uint32_t)(bufferMemoryBarrierCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBufferMemoryBarriers) vfl_vk_pack_VkBufferMemoryBarrier(&w, &pBufferMemoryBarriers[_i]); }
    vfl_vk_w_bytes(&w, &imageMemoryBarrierCount, (uint32_t)sizeof(imageMemoryBarrierCount));
    { uint32_t _n = (uint32_t)(imageMemoryBarrierCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pImageMemoryBarriers) vfl_vk_pack_VkImageMemoryBarrier(&w, &pImageMemoryBarriers[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdWaitEvents, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, VkQueryControlFlags flags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &query, (uint32_t)sizeof(query));
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginQuery, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &query, (uint32_t)sizeof(query));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndQuery, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginConditionalRenderingEXT(VkCommandBuffer commandBuffer, const VkConditionalRenderingBeginInfoEXT* pConditionalRenderingBegin) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pConditionalRenderingBegin ? 1 : 0);
    if (pConditionalRenderingBegin) vfl_vk_pack_VkConditionalRenderingBeginInfoEXT(&w, pConditionalRenderingBegin);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginConditionalRenderingEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndConditionalRenderingEXT(VkCommandBuffer commandBuffer) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndConditionalRenderingEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdResetQueryPool(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &firstQuery, (uint32_t)sizeof(firstQuery));
    vfl_vk_w_bytes(&w, &queryCount, (uint32_t)sizeof(queryCount));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdResetQueryPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdWriteTimestamp(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkQueryPool queryPool, uint32_t query) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &pipelineStage, (uint32_t)sizeof(pipelineStage));
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &query, (uint32_t)sizeof(query));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdWriteTimestamp, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyQueryPoolResults(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize stride, VkQueryResultFlags flags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &firstQuery, (uint32_t)sizeof(firstQuery));
    vfl_vk_w_bytes(&w, &queryCount, (uint32_t)sizeof(queryCount));
    vfl_vk_w_u64(&w, (uint64_t)dstBuffer);
    vfl_vk_w_bytes(&w, &dstOffset, (uint32_t)sizeof(dstOffset));
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyQueryPoolResults, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdPushConstants(VkCommandBuffer commandBuffer, VkPipelineLayout layout, VkShaderStageFlags stageFlags, uint32_t offset, uint32_t size, const void* pValues) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)layout);
    vfl_vk_w_bytes(&w, &stageFlags, (uint32_t)sizeof(stageFlags));
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    vfl_vk_w_bytes(&w, &size, (uint32_t)sizeof(size));
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdPushConstants, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginRenderPass(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, VkSubpassContents contents) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pRenderPassBegin ? 1 : 0);
    if (pRenderPassBegin) vfl_vk_pack_VkRenderPassBeginInfo(&w, pRenderPassBegin);
    vfl_vk_w_bytes(&w, &contents, (uint32_t)sizeof(contents));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginRenderPass, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdNextSubpass(VkCommandBuffer commandBuffer, VkSubpassContents contents) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &contents, (uint32_t)sizeof(contents));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdNextSubpass, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndRenderPass(VkCommandBuffer commandBuffer) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndRenderPass, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdExecuteCommands(VkCommandBuffer commandBuffer, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &commandBufferCount, (uint32_t)sizeof(commandBufferCount));
    uint32_t _pCommandBuffers_n = (uint32_t)(commandBufferCount);
    uint64_t _pCommandBuffers_ids[_pCommandBuffers_n ? _pCommandBuffers_n : 1];
    for (uint32_t _i = 0; _i < _pCommandBuffers_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkCommandBuffer, 0, &_pCommandBuffers_ids[_i]);
    vfl_vk_w_u32(&w, _pCommandBuffers_n);
    for (uint32_t _i = 0; _i < _pCommandBuffers_n; ++_i) vfl_vk_w_u64(&w, _pCommandBuffers_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdExecuteCommands, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPhysicalDeviceDisplayPropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPropertiesKHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceDisplayPropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkDisplayPropertiesKHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceDisplayPlanePropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPlanePropertiesKHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceDisplayPlanePropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkDisplayPlanePropertiesKHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetDisplayPlaneSupportedDisplaysKHR(VkPhysicalDevice physicalDevice, uint32_t planeIndex, uint32_t* pDisplayCount, VkDisplayKHR* pDisplays) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &planeIndex, (uint32_t)sizeof(planeIndex));
    { uint8_t _z[sizeof(*pDisplayCount)] = {0}; vfl_vk_w_bytes(&w, pDisplayCount ? (const void *)pDisplayCount : (const void *)_z, (uint32_t)sizeof(*pDisplayCount)); }
    uint32_t _pDisplays_n = (uint32_t)((*pDisplayCount));
    uint64_t _pDisplays_ids[_pDisplays_n ? _pDisplays_n : 1];
    for (uint32_t _i = 0; _i < _pDisplays_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkDisplayKHR, 0, &_pDisplays_ids[_i]);
    vfl_vk_w_u32(&w, _pDisplays_n);
    for (uint32_t _i = 0; _i < _pDisplays_n; ++_i) vfl_vk_w_u64(&w, _pDisplays_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDisplayPlaneSupportedDisplaysKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pDisplayCount) vfl_vk_r_bytes(&r, pDisplayCount, (uint32_t)sizeof(*pDisplayCount));
    for (uint32_t _i = 0; _i < _pDisplays_n; ++_i) pDisplays[_i] = (VkDisplayKHR)_pDisplays_ids[_i];
    return (VkResult)_ret;
}
VkResult vkGetDisplayModePropertiesKHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, uint32_t* pPropertyCount, VkDisplayModePropertiesKHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)display);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDisplayModePropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkDisplayModePropertiesKHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkCreateDisplayModeKHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, const VkDisplayModeCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDisplayModeKHR* pMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)display);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkDisplayModeCreateInfoKHR(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pMode_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkDisplayModeKHR, 0, &_pMode_id);
    vfl_vk_w_u64(&w, _pMode_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateDisplayModeKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pMode = (VkDisplayModeKHR)_pMode_id;
    return (VkResult)_ret;
}
VkResult vkGetDisplayPlaneCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkDisplayModeKHR mode, uint32_t planeIndex, VkDisplayPlaneCapabilitiesKHR* pCapabilities) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)mode);
    vfl_vk_w_bytes(&w, &planeIndex, (uint32_t)sizeof(planeIndex));
    vfl_vk_w_u32(&w, pCapabilities ? 1 : 0);
    if (pCapabilities) vfl_vk_pack_VkDisplayPlaneCapabilitiesKHR(&w, pCapabilities);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDisplayPlaneCapabilitiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pCapabilities) vfl_vk_unpack_VkDisplayPlaneCapabilitiesKHR(&r, pCapabilities); }
    return (VkResult)_ret;
}
VkResult vkCreateDisplayPlaneSurfaceKHR(VkInstance instance, const VkDisplaySurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)instance);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkDisplaySurfaceCreateInfoKHR(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pSurface_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkSurfaceKHR, 0, &_pSurface_id);
    vfl_vk_w_u64(&w, _pSurface_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateDisplayPlaneSurfaceKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pSurface = (VkSurfaceKHR)_pSurface_id;
    return (VkResult)_ret;
}
VkResult vkCreateSharedSwapchainsKHR(VkDevice device, uint32_t swapchainCount, const VkSwapchainCreateInfoKHR* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchains) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &swapchainCount, (uint32_t)sizeof(swapchainCount));
    { uint32_t _n = (uint32_t)(swapchainCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pCreateInfos) vfl_vk_pack_VkSwapchainCreateInfoKHR(&w, &pCreateInfos[_i]); }
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint32_t _pSwapchains_n = (uint32_t)(swapchainCount);
    uint64_t _pSwapchains_ids[_pSwapchains_n ? _pSwapchains_n : 1];
    for (uint32_t _i = 0; _i < _pSwapchains_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkSwapchainKHR, 0, &_pSwapchains_ids[_i]);
    vfl_vk_w_u32(&w, _pSwapchains_n);
    for (uint32_t _i = 0; _i < _pSwapchains_n; ++_i) vfl_vk_w_u64(&w, _pSwapchains_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateSharedSwapchainsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    for (uint32_t _i = 0; _i < _pSwapchains_n; ++_i) pSwapchains[_i] = (VkSwapchainKHR)_pSwapchains_ids[_i];
    return (VkResult)_ret;
}
void vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)instance);
    vfl_vk_w_u64(&w, (uint64_t)surface);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroySurfaceKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, VkSurfaceKHR surface, VkBool32* pSupported) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &queueFamilyIndex, (uint32_t)sizeof(queueFamilyIndex));
    vfl_vk_w_u64(&w, (uint64_t)surface);
    { uint8_t _z[sizeof(*pSupported)] = {0}; vfl_vk_w_bytes(&w, pSupported ? (const void *)pSupported : (const void *)_z, (uint32_t)sizeof(*pSupported)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSurfaceSupportKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pSupported) vfl_vk_r_bytes(&r, pSupported, (uint32_t)sizeof(*pSupported));
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilitiesKHR* pSurfaceCapabilities) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)surface);
    vfl_vk_w_u32(&w, pSurfaceCapabilities ? 1 : 0);
    if (pSurfaceCapabilities) vfl_vk_pack_VkSurfaceCapabilitiesKHR(&w, pSurfaceCapabilities);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSurfaceCapabilitiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pSurfaceCapabilities) vfl_vk_unpack_VkSurfaceCapabilitiesKHR(&r, pSurfaceCapabilities); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pSurfaceFormatCount, VkSurfaceFormatKHR* pSurfaceFormats) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)surface);
    { uint8_t _z[sizeof(*pSurfaceFormatCount)] = {0}; vfl_vk_w_bytes(&w, pSurfaceFormatCount ? (const void *)pSurfaceFormatCount : (const void *)_z, (uint32_t)sizeof(*pSurfaceFormatCount)); }
    { uint32_t _n = (uint32_t)((*pSurfaceFormatCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSurfaceFormatsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pSurfaceFormatCount) vfl_vk_r_bytes(&r, pSurfaceFormatCount, (uint32_t)sizeof(*pSurfaceFormatCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pSurfaceFormats) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pSurfaceFormatCount)); ++_i) vfl_vk_unpack_VkSurfaceFormatKHR(&r, &pSurfaceFormats[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pPresentModeCount, VkPresentModeKHR* pPresentModes) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)surface);
    { uint8_t _z[sizeof(*pPresentModeCount)] = {0}; vfl_vk_w_bytes(&w, pPresentModeCount ? (const void *)pPresentModeCount : (const void *)_z, (uint32_t)sizeof(*pPresentModeCount)); }
    { uint32_t _n = (uint32_t)((*pPresentModeCount)); vfl_vk_w_u32(&w, _n); if (_n && pPresentModes) vfl_vk_w_bytes(&w, pPresentModes, _n * (uint32_t)sizeof(*pPresentModes)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSurfacePresentModesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPresentModeCount) vfl_vk_r_bytes(&r, pPresentModeCount, (uint32_t)sizeof(*pPresentModeCount));
    if (pPresentModes) vfl_vk_r_bytes(&r, pPresentModes, (uint32_t)sizeof(*pPresentModes));
    return (VkResult)_ret;
}
VkResult vkCreateSwapchainKHR(VkDevice device, const VkSwapchainCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchain) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkSwapchainCreateInfoKHR(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pSwapchain_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkSwapchainKHR, 0, &_pSwapchain_id);
    vfl_vk_w_u64(&w, _pSwapchain_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateSwapchainKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pSwapchain = (VkSwapchainKHR)_pSwapchain_id;
    return (VkResult)_ret;
}
void vkDestroySwapchainKHR(VkDevice device, VkSwapchainKHR swapchain, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)swapchain);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroySwapchainKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pSwapchainImageCount, VkImage* pSwapchainImages) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)swapchain);
    { uint8_t _z[sizeof(*pSwapchainImageCount)] = {0}; vfl_vk_w_bytes(&w, pSwapchainImageCount ? (const void *)pSwapchainImageCount : (const void *)_z, (uint32_t)sizeof(*pSwapchainImageCount)); }
    uint32_t _pSwapchainImages_n = (uint32_t)((*pSwapchainImageCount));
    uint64_t _pSwapchainImages_ids[_pSwapchainImages_n ? _pSwapchainImages_n : 1];
    for (uint32_t _i = 0; _i < _pSwapchainImages_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkImage, 0, &_pSwapchainImages_ids[_i]);
    vfl_vk_w_u32(&w, _pSwapchainImages_n);
    for (uint32_t _i = 0; _i < _pSwapchainImages_n; ++_i) vfl_vk_w_u64(&w, _pSwapchainImages_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetSwapchainImagesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pSwapchainImageCount) vfl_vk_r_bytes(&r, pSwapchainImageCount, (uint32_t)sizeof(*pSwapchainImageCount));
    for (uint32_t _i = 0; _i < _pSwapchainImages_n; ++_i) pSwapchainImages[_i] = (VkImage)_pSwapchainImages_ids[_i];
    return (VkResult)_ret;
}
VkResult vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)swapchain);
    vfl_vk_w_bytes(&w, &timeout, (uint32_t)sizeof(timeout));
    vfl_vk_w_u64(&w, (uint64_t)semaphore);
    vfl_vk_w_u64(&w, (uint64_t)fence);
    { uint8_t _z[sizeof(*pImageIndex)] = {0}; vfl_vk_w_bytes(&w, pImageIndex ? (const void *)pImageIndex : (const void *)_z, (uint32_t)sizeof(*pImageIndex)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkAcquireNextImageKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pImageIndex) vfl_vk_r_bytes(&r, pImageIndex, (uint32_t)sizeof(*pImageIndex));
    return (VkResult)_ret;
}
VkResult vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)queue);
    vfl_vk_w_u32(&w, pPresentInfo ? 1 : 0);
    if (pPresentInfo) vfl_vk_pack_VkPresentInfoKHR(&w, pPresentInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkQueuePresentKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkBool32 vkGetPhysicalDeviceWin32PresentationSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &queueFamilyIndex, (uint32_t)sizeof(queueFamilyIndex));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceWin32PresentationSupportKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkBool32)_ret;
}
void vkGetPhysicalDeviceFeatures2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2* pFeatures) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pFeatures ? 1 : 0);
    if (pFeatures) vfl_vk_pack_VkPhysicalDeviceFeatures2(&w, pFeatures);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceFeatures2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pFeatures) vfl_vk_unpack_VkPhysicalDeviceFeatures2(&r, pFeatures); }
    (void)_ret;
}
void vkGetPhysicalDeviceProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pProperties ? 1 : 0);
    if (pProperties) vfl_vk_pack_VkPhysicalDeviceProperties2(&w, pProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceProperties2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pProperties) vfl_vk_unpack_VkPhysicalDeviceProperties2(&r, pProperties); }
    (void)_ret;
}
void vkGetPhysicalDeviceFormatProperties2(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties2* pFormatProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &format, (uint32_t)sizeof(format));
    vfl_vk_w_u32(&w, pFormatProperties ? 1 : 0);
    if (pFormatProperties) vfl_vk_pack_VkFormatProperties2(&w, pFormatProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceFormatProperties2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pFormatProperties) vfl_vk_unpack_VkFormatProperties2(&r, pFormatProperties); }
    (void)_ret;
}
VkResult vkGetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo, VkImageFormatProperties2* pImageFormatProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pImageFormatInfo ? 1 : 0);
    if (pImageFormatInfo) vfl_vk_pack_VkPhysicalDeviceImageFormatInfo2(&w, pImageFormatInfo);
    vfl_vk_w_u32(&w, pImageFormatProperties ? 1 : 0);
    if (pImageFormatProperties) vfl_vk_pack_VkImageFormatProperties2(&w, pImageFormatProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceImageFormatProperties2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pImageFormatProperties) vfl_vk_unpack_VkImageFormatProperties2(&r, pImageFormatProperties); }
    return (VkResult)_ret;
}
void vkGetPhysicalDeviceQueueFamilyProperties2(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties2* pQueueFamilyProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pQueueFamilyPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pQueueFamilyPropertyCount ? (const void *)pQueueFamilyPropertyCount : (const void *)_z, (uint32_t)sizeof(*pQueueFamilyPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pQueueFamilyPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceQueueFamilyProperties2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pQueueFamilyPropertyCount) vfl_vk_r_bytes(&r, pQueueFamilyPropertyCount, (uint32_t)sizeof(*pQueueFamilyPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pQueueFamilyProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pQueueFamilyPropertyCount)); ++_i) vfl_vk_unpack_VkQueueFamilyProperties2(&r, &pQueueFamilyProperties[_i]); }
    (void)_ret;
}
void vkGetPhysicalDeviceMemoryProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pMemoryProperties ? 1 : 0);
    if (pMemoryProperties) vfl_vk_pack_VkPhysicalDeviceMemoryProperties2(&w, pMemoryProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceMemoryProperties2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryProperties) vfl_vk_unpack_VkPhysicalDeviceMemoryProperties2(&r, pMemoryProperties); }
    (void)_ret;
}
void vkGetPhysicalDeviceSparseImageFormatProperties2(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSparseImageFormatInfo2* pFormatInfo, uint32_t* pPropertyCount, VkSparseImageFormatProperties2* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pFormatInfo ? 1 : 0);
    if (pFormatInfo) vfl_vk_pack_VkPhysicalDeviceSparseImageFormatInfo2(&w, pFormatInfo);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSparseImageFormatProperties2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkSparseImageFormatProperties2(&r, &pProperties[_i]); }
    (void)_ret;
}
void vkCmdPushDescriptorSet(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    vfl_vk_w_u64(&w, (uint64_t)layout);
    vfl_vk_w_bytes(&w, &set, (uint32_t)sizeof(set));
    vfl_vk_w_bytes(&w, &descriptorWriteCount, (uint32_t)sizeof(descriptorWriteCount));
    { uint32_t _n = (uint32_t)(descriptorWriteCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pDescriptorWrites) vfl_vk_pack_VkWriteDescriptorSet(&w, &pDescriptorWrites[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdPushDescriptorSet, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkTrimCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolTrimFlags flags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)commandPool);
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkTrimCommandPool, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkGetPhysicalDeviceExternalBufferProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalBufferInfo* pExternalBufferInfo, VkExternalBufferProperties* pExternalBufferProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pExternalBufferInfo ? 1 : 0);
    if (pExternalBufferInfo) vfl_vk_pack_VkPhysicalDeviceExternalBufferInfo(&w, pExternalBufferInfo);
    vfl_vk_w_u32(&w, pExternalBufferProperties ? 1 : 0);
    if (pExternalBufferProperties) vfl_vk_pack_VkExternalBufferProperties(&w, pExternalBufferProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceExternalBufferProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pExternalBufferProperties) vfl_vk_unpack_VkExternalBufferProperties(&r, pExternalBufferProperties); }
    (void)_ret;
}
VkResult vkGetMemoryFdKHR(VkDevice device, const VkMemoryGetFdInfoKHR* pGetFdInfo, int* pFd) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pGetFdInfo ? 1 : 0);
    if (pGetFdInfo) vfl_vk_pack_VkMemoryGetFdInfoKHR(&w, pGetFdInfo);
    { uint8_t _z[sizeof(*pFd)] = {0}; vfl_vk_w_bytes(&w, pFd ? (const void *)pFd : (const void *)_z, (uint32_t)sizeof(*pFd)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetMemoryFdKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pFd) vfl_vk_r_bytes(&r, pFd, (uint32_t)sizeof(*pFd));
    return (VkResult)_ret;
}
VkResult vkGetMemoryFdPropertiesKHR(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, int fd, VkMemoryFdPropertiesKHR* pMemoryFdProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &handleType, (uint32_t)sizeof(handleType));
    vfl_vk_w_bytes(&w, &fd, (uint32_t)sizeof(fd));
    vfl_vk_w_u32(&w, pMemoryFdProperties ? 1 : 0);
    if (pMemoryFdProperties) vfl_vk_pack_VkMemoryFdPropertiesKHR(&w, pMemoryFdProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetMemoryFdPropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryFdProperties) vfl_vk_unpack_VkMemoryFdPropertiesKHR(&r, pMemoryFdProperties); }
    return (VkResult)_ret;
}
void vkGetPhysicalDeviceExternalSemaphoreProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalSemaphoreInfo* pExternalSemaphoreInfo, VkExternalSemaphoreProperties* pExternalSemaphoreProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pExternalSemaphoreInfo ? 1 : 0);
    if (pExternalSemaphoreInfo) vfl_vk_pack_VkPhysicalDeviceExternalSemaphoreInfo(&w, pExternalSemaphoreInfo);
    vfl_vk_w_u32(&w, pExternalSemaphoreProperties ? 1 : 0);
    if (pExternalSemaphoreProperties) vfl_vk_pack_VkExternalSemaphoreProperties(&w, pExternalSemaphoreProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceExternalSemaphoreProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pExternalSemaphoreProperties) vfl_vk_unpack_VkExternalSemaphoreProperties(&r, pExternalSemaphoreProperties); }
    (void)_ret;
}
VkResult vkGetSemaphoreFdKHR(VkDevice device, const VkSemaphoreGetFdInfoKHR* pGetFdInfo, int* pFd) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pGetFdInfo ? 1 : 0);
    if (pGetFdInfo) vfl_vk_pack_VkSemaphoreGetFdInfoKHR(&w, pGetFdInfo);
    { uint8_t _z[sizeof(*pFd)] = {0}; vfl_vk_w_bytes(&w, pFd ? (const void *)pFd : (const void *)_z, (uint32_t)sizeof(*pFd)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetSemaphoreFdKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pFd) vfl_vk_r_bytes(&r, pFd, (uint32_t)sizeof(*pFd));
    return (VkResult)_ret;
}
VkResult vkImportSemaphoreFdKHR(VkDevice device, const VkImportSemaphoreFdInfoKHR* pImportSemaphoreFdInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pImportSemaphoreFdInfo ? 1 : 0);
    if (pImportSemaphoreFdInfo) vfl_vk_pack_VkImportSemaphoreFdInfoKHR(&w, pImportSemaphoreFdInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkImportSemaphoreFdKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkGetPhysicalDeviceExternalFenceProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalFenceInfo* pExternalFenceInfo, VkExternalFenceProperties* pExternalFenceProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pExternalFenceInfo ? 1 : 0);
    if (pExternalFenceInfo) vfl_vk_pack_VkPhysicalDeviceExternalFenceInfo(&w, pExternalFenceInfo);
    vfl_vk_w_u32(&w, pExternalFenceProperties ? 1 : 0);
    if (pExternalFenceProperties) vfl_vk_pack_VkExternalFenceProperties(&w, pExternalFenceProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceExternalFenceProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pExternalFenceProperties) vfl_vk_unpack_VkExternalFenceProperties(&r, pExternalFenceProperties); }
    (void)_ret;
}
VkResult vkGetFenceFdKHR(VkDevice device, const VkFenceGetFdInfoKHR* pGetFdInfo, int* pFd) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pGetFdInfo ? 1 : 0);
    if (pGetFdInfo) vfl_vk_pack_VkFenceGetFdInfoKHR(&w, pGetFdInfo);
    { uint8_t _z[sizeof(*pFd)] = {0}; vfl_vk_w_bytes(&w, pFd ? (const void *)pFd : (const void *)_z, (uint32_t)sizeof(*pFd)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetFenceFdKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pFd) vfl_vk_r_bytes(&r, pFd, (uint32_t)sizeof(*pFd));
    return (VkResult)_ret;
}
VkResult vkImportFenceFdKHR(VkDevice device, const VkImportFenceFdInfoKHR* pImportFenceFdInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pImportFenceFdInfo ? 1 : 0);
    if (pImportFenceFdInfo) vfl_vk_pack_VkImportFenceFdInfoKHR(&w, pImportFenceFdInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkImportFenceFdKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkEnumeratePhysicalDeviceGroups(VkInstance instance, uint32_t* pPhysicalDeviceGroupCount, VkPhysicalDeviceGroupProperties* pPhysicalDeviceGroupProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)instance);
    { uint8_t _z[sizeof(*pPhysicalDeviceGroupCount)] = {0}; vfl_vk_w_bytes(&w, pPhysicalDeviceGroupCount ? (const void *)pPhysicalDeviceGroupCount : (const void *)_z, (uint32_t)sizeof(*pPhysicalDeviceGroupCount)); }
    { uint32_t _n = (uint32_t)((*pPhysicalDeviceGroupCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkEnumeratePhysicalDeviceGroups, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPhysicalDeviceGroupCount) vfl_vk_r_bytes(&r, pPhysicalDeviceGroupCount, (uint32_t)sizeof(*pPhysicalDeviceGroupCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pPhysicalDeviceGroupProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPhysicalDeviceGroupCount)); ++_i) vfl_vk_unpack_VkPhysicalDeviceGroupProperties(&r, &pPhysicalDeviceGroupProperties[_i]); }
    return (VkResult)_ret;
}
void vkGetDeviceGroupPeerMemoryFeatures(VkDevice device, uint32_t heapIndex, uint32_t localDeviceIndex, uint32_t remoteDeviceIndex, VkPeerMemoryFeatureFlags* pPeerMemoryFeatures) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &heapIndex, (uint32_t)sizeof(heapIndex));
    vfl_vk_w_bytes(&w, &localDeviceIndex, (uint32_t)sizeof(localDeviceIndex));
    vfl_vk_w_bytes(&w, &remoteDeviceIndex, (uint32_t)sizeof(remoteDeviceIndex));
    { uint8_t _z[sizeof(*pPeerMemoryFeatures)] = {0}; vfl_vk_w_bytes(&w, pPeerMemoryFeatures ? (const void *)pPeerMemoryFeatures : (const void *)_z, (uint32_t)sizeof(*pPeerMemoryFeatures)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceGroupPeerMemoryFeatures, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPeerMemoryFeatures) vfl_vk_r_bytes(&r, pPeerMemoryFeatures, (uint32_t)sizeof(*pPeerMemoryFeatures));
    (void)_ret;
}
VkResult vkBindBufferMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &bindInfoCount, (uint32_t)sizeof(bindInfoCount));
    { uint32_t _n = (uint32_t)(bindInfoCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBindInfos) vfl_vk_pack_VkBindBufferMemoryInfo(&w, &pBindInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkBindBufferMemory2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkBindImageMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &bindInfoCount, (uint32_t)sizeof(bindInfoCount));
    { uint32_t _n = (uint32_t)(bindInfoCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBindInfos) vfl_vk_pack_VkBindImageMemoryInfo(&w, &pBindInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkBindImageMemory2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdSetDeviceMask(VkCommandBuffer commandBuffer, uint32_t deviceMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &deviceMask, (uint32_t)sizeof(deviceMask));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDeviceMask, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetDeviceGroupPresentCapabilitiesKHR(VkDevice device, VkDeviceGroupPresentCapabilitiesKHR* pDeviceGroupPresentCapabilities) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pDeviceGroupPresentCapabilities ? 1 : 0);
    if (pDeviceGroupPresentCapabilities) vfl_vk_pack_VkDeviceGroupPresentCapabilitiesKHR(&w, pDeviceGroupPresentCapabilities);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceGroupPresentCapabilitiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pDeviceGroupPresentCapabilities) vfl_vk_unpack_VkDeviceGroupPresentCapabilitiesKHR(&r, pDeviceGroupPresentCapabilities); }
    return (VkResult)_ret;
}
VkResult vkGetDeviceGroupSurfacePresentModesKHR(VkDevice device, VkSurfaceKHR surface, VkDeviceGroupPresentModeFlagsKHR* pModes) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)surface);
    { uint8_t _z[sizeof(*pModes)] = {0}; vfl_vk_w_bytes(&w, pModes ? (const void *)pModes : (const void *)_z, (uint32_t)sizeof(*pModes)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceGroupSurfacePresentModesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pModes) vfl_vk_r_bytes(&r, pModes, (uint32_t)sizeof(*pModes));
    return (VkResult)_ret;
}
VkResult vkAcquireNextImage2KHR(VkDevice device, const VkAcquireNextImageInfoKHR* pAcquireInfo, uint32_t* pImageIndex) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pAcquireInfo ? 1 : 0);
    if (pAcquireInfo) vfl_vk_pack_VkAcquireNextImageInfoKHR(&w, pAcquireInfo);
    { uint8_t _z[sizeof(*pImageIndex)] = {0}; vfl_vk_w_bytes(&w, pImageIndex ? (const void *)pImageIndex : (const void *)_z, (uint32_t)sizeof(*pImageIndex)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkAcquireNextImage2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pImageIndex) vfl_vk_r_bytes(&r, pImageIndex, (uint32_t)sizeof(*pImageIndex));
    return (VkResult)_ret;
}
void vkCmdDispatchBase(VkCommandBuffer commandBuffer, uint32_t baseGroupX, uint32_t baseGroupY, uint32_t baseGroupZ, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &baseGroupX, (uint32_t)sizeof(baseGroupX));
    vfl_vk_w_bytes(&w, &baseGroupY, (uint32_t)sizeof(baseGroupY));
    vfl_vk_w_bytes(&w, &baseGroupZ, (uint32_t)sizeof(baseGroupZ));
    vfl_vk_w_bytes(&w, &groupCountX, (uint32_t)sizeof(groupCountX));
    vfl_vk_w_bytes(&w, &groupCountY, (uint32_t)sizeof(groupCountY));
    vfl_vk_w_bytes(&w, &groupCountZ, (uint32_t)sizeof(groupCountZ));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDispatchBase, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPhysicalDevicePresentRectanglesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pRectCount, VkRect2D* pRects) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)surface);
    { uint8_t _z[sizeof(*pRectCount)] = {0}; vfl_vk_w_bytes(&w, pRectCount ? (const void *)pRectCount : (const void *)_z, (uint32_t)sizeof(*pRectCount)); }
    { uint32_t _n = (uint32_t)((*pRectCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDevicePresentRectanglesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pRectCount) vfl_vk_r_bytes(&r, pRectCount, (uint32_t)sizeof(*pRectCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pRects) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pRectCount)); ++_i) vfl_vk_unpack_VkRect2D(&r, &pRects[_i]); }
    return (VkResult)_ret;
}
VkResult vkCreateDescriptorUpdateTemplate(VkDevice device, const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkDescriptorUpdateTemplateCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pDescriptorUpdateTemplate_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkDescriptorUpdateTemplate, 0, &_pDescriptorUpdateTemplate_id);
    vfl_vk_w_u64(&w, _pDescriptorUpdateTemplate_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateDescriptorUpdateTemplate, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pDescriptorUpdateTemplate = (VkDescriptorUpdateTemplate)_pDescriptorUpdateTemplate_id;
    return (VkResult)_ret;
}
void vkDestroyDescriptorUpdateTemplate(VkDevice device, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)descriptorUpdateTemplate);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyDescriptorUpdateTemplate, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkUpdateDescriptorSetWithTemplate(VkDevice device, VkDescriptorSet descriptorSet, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)descriptorSet);
    vfl_vk_w_u64(&w, (uint64_t)descriptorUpdateTemplate);
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkUpdateDescriptorSetWithTemplate, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdPushDescriptorSetWithTemplate(VkCommandBuffer commandBuffer, VkDescriptorUpdateTemplate descriptorUpdateTemplate, VkPipelineLayout layout, uint32_t set, const void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)descriptorUpdateTemplate);
    vfl_vk_w_u64(&w, (uint64_t)layout);
    vfl_vk_w_bytes(&w, &set, (uint32_t)sizeof(set));
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdPushDescriptorSetWithTemplate, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetSwapchainStatusKHR(VkDevice device, VkSwapchainKHR swapchain) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)swapchain);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetSwapchainStatusKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdSetSampleLocationsEXT(VkCommandBuffer commandBuffer, const VkSampleLocationsInfoEXT* pSampleLocationsInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pSampleLocationsInfo ? 1 : 0);
    if (pSampleLocationsInfo) vfl_vk_pack_VkSampleLocationsInfoEXT(&w, pSampleLocationsInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetSampleLocationsEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkGetPhysicalDeviceMultisamplePropertiesEXT(VkPhysicalDevice physicalDevice, VkSampleCountFlagBits samples, VkMultisamplePropertiesEXT* pMultisampleProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &samples, (uint32_t)sizeof(samples));
    vfl_vk_w_u32(&w, pMultisampleProperties ? 1 : 0);
    if (pMultisampleProperties) vfl_vk_pack_VkMultisamplePropertiesEXT(&w, pMultisampleProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceMultisamplePropertiesEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMultisampleProperties) vfl_vk_unpack_VkMultisamplePropertiesEXT(&r, pMultisampleProperties); }
    (void)_ret;
}
VkResult vkGetPhysicalDeviceSurfaceCapabilities2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, VkSurfaceCapabilities2KHR* pSurfaceCapabilities) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pSurfaceInfo ? 1 : 0);
    if (pSurfaceInfo) vfl_vk_pack_VkPhysicalDeviceSurfaceInfo2KHR(&w, pSurfaceInfo);
    vfl_vk_w_u32(&w, pSurfaceCapabilities ? 1 : 0);
    if (pSurfaceCapabilities) vfl_vk_pack_VkSurfaceCapabilities2KHR(&w, pSurfaceCapabilities);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSurfaceCapabilities2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pSurfaceCapabilities) vfl_vk_unpack_VkSurfaceCapabilities2KHR(&r, pSurfaceCapabilities); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceSurfaceFormats2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, uint32_t* pSurfaceFormatCount, VkSurfaceFormat2KHR* pSurfaceFormats) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pSurfaceInfo ? 1 : 0);
    if (pSurfaceInfo) vfl_vk_pack_VkPhysicalDeviceSurfaceInfo2KHR(&w, pSurfaceInfo);
    { uint8_t _z[sizeof(*pSurfaceFormatCount)] = {0}; vfl_vk_w_bytes(&w, pSurfaceFormatCount ? (const void *)pSurfaceFormatCount : (const void *)_z, (uint32_t)sizeof(*pSurfaceFormatCount)); }
    { uint32_t _n = (uint32_t)((*pSurfaceFormatCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceSurfaceFormats2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pSurfaceFormatCount) vfl_vk_r_bytes(&r, pSurfaceFormatCount, (uint32_t)sizeof(*pSurfaceFormatCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pSurfaceFormats) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pSurfaceFormatCount)); ++_i) vfl_vk_unpack_VkSurfaceFormat2KHR(&r, &pSurfaceFormats[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceDisplayProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayProperties2KHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceDisplayProperties2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkDisplayProperties2KHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceDisplayPlaneProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPlaneProperties2KHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceDisplayPlaneProperties2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkDisplayPlaneProperties2KHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetDisplayModeProperties2KHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, uint32_t* pPropertyCount, VkDisplayModeProperties2KHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u64(&w, (uint64_t)display);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDisplayModeProperties2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkDisplayModeProperties2KHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetDisplayPlaneCapabilities2KHR(VkPhysicalDevice physicalDevice, const VkDisplayPlaneInfo2KHR* pDisplayPlaneInfo, VkDisplayPlaneCapabilities2KHR* pCapabilities) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pDisplayPlaneInfo ? 1 : 0);
    if (pDisplayPlaneInfo) vfl_vk_pack_VkDisplayPlaneInfo2KHR(&w, pDisplayPlaneInfo);
    vfl_vk_w_u32(&w, pCapabilities ? 1 : 0);
    if (pCapabilities) vfl_vk_pack_VkDisplayPlaneCapabilities2KHR(&w, pCapabilities);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDisplayPlaneCapabilities2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pCapabilities) vfl_vk_unpack_VkDisplayPlaneCapabilities2KHR(&r, pCapabilities); }
    return (VkResult)_ret;
}
void vkGetBufferMemoryRequirements2(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkBufferMemoryRequirementsInfo2(&w, pInfo);
    vfl_vk_w_u32(&w, pMemoryRequirements ? 1 : 0);
    if (pMemoryRequirements) vfl_vk_pack_VkMemoryRequirements2(&w, pMemoryRequirements);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetBufferMemoryRequirements2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryRequirements) vfl_vk_unpack_VkMemoryRequirements2(&r, pMemoryRequirements); }
    (void)_ret;
}
void vkGetImageMemoryRequirements2(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkImageMemoryRequirementsInfo2(&w, pInfo);
    vfl_vk_w_u32(&w, pMemoryRequirements ? 1 : 0);
    if (pMemoryRequirements) vfl_vk_pack_VkMemoryRequirements2(&w, pMemoryRequirements);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageMemoryRequirements2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryRequirements) vfl_vk_unpack_VkMemoryRequirements2(&r, pMemoryRequirements); }
    (void)_ret;
}
void vkGetImageSparseMemoryRequirements2(VkDevice device, const VkImageSparseMemoryRequirementsInfo2* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkImageSparseMemoryRequirementsInfo2(&w, pInfo);
    { uint8_t _z[sizeof(*pSparseMemoryRequirementCount)] = {0}; vfl_vk_w_bytes(&w, pSparseMemoryRequirementCount ? (const void *)pSparseMemoryRequirementCount : (const void *)_z, (uint32_t)sizeof(*pSparseMemoryRequirementCount)); }
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageSparseMemoryRequirements2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_r_bytes(&r, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pSparseMemoryRequirements) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pSparseMemoryRequirementCount)); ++_i) vfl_vk_unpack_VkSparseImageMemoryRequirements2(&r, &pSparseMemoryRequirements[_i]); }
    (void)_ret;
}
void vkGetDeviceBufferMemoryRequirements(VkDevice device, const VkDeviceBufferMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDeviceBufferMemoryRequirements(&w, pInfo);
    vfl_vk_w_u32(&w, pMemoryRequirements ? 1 : 0);
    if (pMemoryRequirements) vfl_vk_pack_VkMemoryRequirements2(&w, pMemoryRequirements);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceBufferMemoryRequirements, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryRequirements) vfl_vk_unpack_VkMemoryRequirements2(&r, pMemoryRequirements); }
    (void)_ret;
}
void vkGetDeviceImageMemoryRequirements(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDeviceImageMemoryRequirements(&w, pInfo);
    vfl_vk_w_u32(&w, pMemoryRequirements ? 1 : 0);
    if (pMemoryRequirements) vfl_vk_pack_VkMemoryRequirements2(&w, pMemoryRequirements);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceImageMemoryRequirements, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryRequirements) vfl_vk_unpack_VkMemoryRequirements2(&r, pMemoryRequirements); }
    (void)_ret;
}
void vkGetDeviceImageSparseMemoryRequirements(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDeviceImageMemoryRequirements(&w, pInfo);
    { uint8_t _z[sizeof(*pSparseMemoryRequirementCount)] = {0}; vfl_vk_w_bytes(&w, pSparseMemoryRequirementCount ? (const void *)pSparseMemoryRequirementCount : (const void *)_z, (uint32_t)sizeof(*pSparseMemoryRequirementCount)); }
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceImageSparseMemoryRequirements, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_r_bytes(&r, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pSparseMemoryRequirements) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pSparseMemoryRequirementCount)); ++_i) vfl_vk_unpack_VkSparseImageMemoryRequirements2(&r, &pSparseMemoryRequirements[_i]); }
    (void)_ret;
}
VkResult vkCreateSamplerYcbcrConversion(VkDevice device, const VkSamplerYcbcrConversionCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSamplerYcbcrConversion* pYcbcrConversion) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkSamplerYcbcrConversionCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pYcbcrConversion_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkSamplerYcbcrConversion, 0, &_pYcbcrConversion_id);
    vfl_vk_w_u64(&w, _pYcbcrConversion_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateSamplerYcbcrConversion, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pYcbcrConversion = (VkSamplerYcbcrConversion)_pYcbcrConversion_id;
    return (VkResult)_ret;
}
void vkDestroySamplerYcbcrConversion(VkDevice device, VkSamplerYcbcrConversion ycbcrConversion, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)ycbcrConversion);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroySamplerYcbcrConversion, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkGetDeviceQueue2(VkDevice device, const VkDeviceQueueInfo2* pQueueInfo, VkQueue* pQueue) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pQueueInfo ? 1 : 0);
    if (pQueueInfo) vfl_vk_pack_VkDeviceQueueInfo2(&w, pQueueInfo);
    uint64_t _pQueue_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkQueue, 0, &_pQueue_id);
    vfl_vk_w_u64(&w, _pQueue_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceQueue2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pQueue = (VkQueue)_pQueue_id;
    (void)_ret;
}
void vkGetDescriptorSetLayoutSupport(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, VkDescriptorSetLayoutSupport* pSupport) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkDescriptorSetLayoutCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pSupport ? 1 : 0);
    if (pSupport) vfl_vk_pack_VkDescriptorSetLayoutSupport(&w, pSupport);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDescriptorSetLayoutSupport, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pSupport) vfl_vk_unpack_VkDescriptorSetLayoutSupport(&r, pSupport); }
    (void)_ret;
}
VkResult vkGetPhysicalDeviceCalibrateableTimeDomainsKHR(VkPhysicalDevice physicalDevice, uint32_t* pTimeDomainCount, VkTimeDomainKHR* pTimeDomains) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pTimeDomainCount)] = {0}; vfl_vk_w_bytes(&w, pTimeDomainCount ? (const void *)pTimeDomainCount : (const void *)_z, (uint32_t)sizeof(*pTimeDomainCount)); }
    { uint32_t _n = (uint32_t)((*pTimeDomainCount)); vfl_vk_w_u32(&w, _n); if (_n && pTimeDomains) vfl_vk_w_bytes(&w, pTimeDomains, _n * (uint32_t)sizeof(*pTimeDomains)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pTimeDomainCount) vfl_vk_r_bytes(&r, pTimeDomainCount, (uint32_t)sizeof(*pTimeDomainCount));
    if (pTimeDomains) vfl_vk_r_bytes(&r, pTimeDomains, (uint32_t)sizeof(*pTimeDomains));
    return (VkResult)_ret;
}
VkResult vkGetCalibratedTimestampsKHR(VkDevice device, uint32_t timestampCount, const VkCalibratedTimestampInfoKHR* pTimestampInfos, uint64_t* pTimestamps, uint64_t* pMaxDeviation) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &timestampCount, (uint32_t)sizeof(timestampCount));
    { uint32_t _n = (uint32_t)(timestampCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pTimestampInfos) vfl_vk_pack_VkCalibratedTimestampInfoKHR(&w, &pTimestampInfos[_i]); }
    { uint32_t _n = (uint32_t)(timestampCount); vfl_vk_w_u32(&w, _n); if (_n && pTimestamps) vfl_vk_w_bytes(&w, pTimestamps, _n * (uint32_t)sizeof(*pTimestamps)); }
    { uint8_t _z[sizeof(*pMaxDeviation)] = {0}; vfl_vk_w_bytes(&w, pMaxDeviation ? (const void *)pMaxDeviation : (const void *)_z, (uint32_t)sizeof(*pMaxDeviation)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetCalibratedTimestampsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pTimestamps) vfl_vk_r_bytes(&r, pTimestamps, (uint32_t)sizeof(*pTimestamps));
    if (pMaxDeviation) vfl_vk_r_bytes(&r, pMaxDeviation, (uint32_t)sizeof(*pMaxDeviation));
    return (VkResult)_ret;
}
VkResult vkGetMemoryHostPointerPropertiesEXT(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, const void* pHostPointer, VkMemoryHostPointerPropertiesEXT* pMemoryHostPointerProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &handleType, (uint32_t)sizeof(handleType));
    vfl_vk_w_u32(&w, 0);
    vfl_vk_w_u32(&w, pMemoryHostPointerProperties ? 1 : 0);
    if (pMemoryHostPointerProperties) vfl_vk_pack_VkMemoryHostPointerPropertiesEXT(&w, pMemoryHostPointerProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetMemoryHostPointerPropertiesEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pMemoryHostPointerProperties) vfl_vk_unpack_VkMemoryHostPointerPropertiesEXT(&r, pMemoryHostPointerProperties); }
    return (VkResult)_ret;
}
VkResult vkCreateRenderPass2(VkDevice device, const VkRenderPassCreateInfo2* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkRenderPassCreateInfo2(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pRenderPass_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkRenderPass, 0, &_pRenderPass_id);
    vfl_vk_w_u64(&w, _pRenderPass_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateRenderPass2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pRenderPass = (VkRenderPass)_pRenderPass_id;
    return (VkResult)_ret;
}
void vkCmdBeginRenderPass2(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, const VkSubpassBeginInfo* pSubpassBeginInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pRenderPassBegin ? 1 : 0);
    if (pRenderPassBegin) vfl_vk_pack_VkRenderPassBeginInfo(&w, pRenderPassBegin);
    vfl_vk_w_u32(&w, pSubpassBeginInfo ? 1 : 0);
    if (pSubpassBeginInfo) vfl_vk_pack_VkSubpassBeginInfo(&w, pSubpassBeginInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginRenderPass2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdNextSubpass2(VkCommandBuffer commandBuffer, const VkSubpassBeginInfo* pSubpassBeginInfo, const VkSubpassEndInfo* pSubpassEndInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pSubpassBeginInfo ? 1 : 0);
    if (pSubpassBeginInfo) vfl_vk_pack_VkSubpassBeginInfo(&w, pSubpassBeginInfo);
    vfl_vk_w_u32(&w, pSubpassEndInfo ? 1 : 0);
    if (pSubpassEndInfo) vfl_vk_pack_VkSubpassEndInfo(&w, pSubpassEndInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdNextSubpass2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndRenderPass2(VkCommandBuffer commandBuffer, const VkSubpassEndInfo* pSubpassEndInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pSubpassEndInfo ? 1 : 0);
    if (pSubpassEndInfo) vfl_vk_pack_VkSubpassEndInfo(&w, pSubpassEndInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndRenderPass2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetSemaphoreCounterValue(VkDevice device, VkSemaphore semaphore, uint64_t* pValue) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)semaphore);
    { uint8_t _z[sizeof(*pValue)] = {0}; vfl_vk_w_bytes(&w, pValue ? (const void *)pValue : (const void *)_z, (uint32_t)sizeof(*pValue)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetSemaphoreCounterValue, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pValue) vfl_vk_r_bytes(&r, pValue, (uint32_t)sizeof(*pValue));
    return (VkResult)_ret;
}
VkResult vkWaitSemaphores(VkDevice device, const VkSemaphoreWaitInfo* pWaitInfo, uint64_t timeout) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pWaitInfo ? 1 : 0);
    if (pWaitInfo) vfl_vk_pack_VkSemaphoreWaitInfo(&w, pWaitInfo);
    vfl_vk_w_bytes(&w, &timeout, (uint32_t)sizeof(timeout));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkWaitSemaphores, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkSignalSemaphore(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pSignalInfo ? 1 : 0);
    if (pSignalInfo) vfl_vk_pack_VkSemaphoreSignalInfo(&w, pSignalInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkSignalSemaphore, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdDrawIndirectCount(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    vfl_vk_w_u64(&w, (uint64_t)countBuffer);
    vfl_vk_w_bytes(&w, &countBufferOffset, (uint32_t)sizeof(countBufferOffset));
    vfl_vk_w_bytes(&w, &maxDrawCount, (uint32_t)sizeof(maxDrawCount));
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndirectCount, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndexedIndirectCount(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    vfl_vk_w_u64(&w, (uint64_t)countBuffer);
    vfl_vk_w_bytes(&w, &countBufferOffset, (uint32_t)sizeof(countBufferOffset));
    vfl_vk_w_bytes(&w, &maxDrawCount, (uint32_t)sizeof(maxDrawCount));
    vfl_vk_w_bytes(&w, &stride, (uint32_t)sizeof(stride));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndexedIndirectCount, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindTransformFeedbackBuffersEXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstBinding, (uint32_t)sizeof(firstBinding));
    vfl_vk_w_bytes(&w, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBuffers_n = (uint32_t)(bindingCount);
    uint64_t _pBuffers_ids[_pBuffers_n ? _pBuffers_n : 1];
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkBuffer, 0, &_pBuffers_ids[_i]);
    vfl_vk_w_u32(&w, _pBuffers_n);
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) vfl_vk_w_u64(&w, _pBuffers_ids[_i]);
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); if (_n && pOffsets) vfl_vk_w_bytes(&w, pOffsets, _n * (uint32_t)sizeof(*pOffsets)); }
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); if (_n && pSizes) vfl_vk_w_bytes(&w, pSizes, _n * (uint32_t)sizeof(*pSizes)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindTransformFeedbackBuffersEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginTransformFeedbackEXT(VkCommandBuffer commandBuffer, uint32_t firstCounterBuffer, uint32_t counterBufferCount, const VkBuffer* pCounterBuffers, const VkDeviceSize* pCounterBufferOffsets) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstCounterBuffer, (uint32_t)sizeof(firstCounterBuffer));
    vfl_vk_w_bytes(&w, &counterBufferCount, (uint32_t)sizeof(counterBufferCount));
    uint32_t _pCounterBuffers_n = (uint32_t)(counterBufferCount);
    uint64_t _pCounterBuffers_ids[_pCounterBuffers_n ? _pCounterBuffers_n : 1];
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkBuffer, 0, &_pCounterBuffers_ids[_i]);
    vfl_vk_w_u32(&w, _pCounterBuffers_n);
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) vfl_vk_w_u64(&w, _pCounterBuffers_ids[_i]);
    { uint32_t _n = (uint32_t)(counterBufferCount); vfl_vk_w_u32(&w, _n); if (_n && pCounterBufferOffsets) vfl_vk_w_bytes(&w, pCounterBufferOffsets, _n * (uint32_t)sizeof(*pCounterBufferOffsets)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginTransformFeedbackEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndTransformFeedbackEXT(VkCommandBuffer commandBuffer, uint32_t firstCounterBuffer, uint32_t counterBufferCount, const VkBuffer* pCounterBuffers, const VkDeviceSize* pCounterBufferOffsets) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstCounterBuffer, (uint32_t)sizeof(firstCounterBuffer));
    vfl_vk_w_bytes(&w, &counterBufferCount, (uint32_t)sizeof(counterBufferCount));
    uint32_t _pCounterBuffers_n = (uint32_t)(counterBufferCount);
    uint64_t _pCounterBuffers_ids[_pCounterBuffers_n ? _pCounterBuffers_n : 1];
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkBuffer, 0, &_pCounterBuffers_ids[_i]);
    vfl_vk_w_u32(&w, _pCounterBuffers_n);
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) vfl_vk_w_u64(&w, _pCounterBuffers_ids[_i]);
    { uint32_t _n = (uint32_t)(counterBufferCount); vfl_vk_w_u32(&w, _n); if (_n && pCounterBufferOffsets) vfl_vk_w_bytes(&w, pCounterBufferOffsets, _n * (uint32_t)sizeof(*pCounterBufferOffsets)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndTransformFeedbackEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginQueryIndexedEXT(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, VkQueryControlFlags flags, uint32_t index) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &query, (uint32_t)sizeof(query));
    vfl_vk_w_bytes(&w, &flags, (uint32_t)sizeof(flags));
    vfl_vk_w_bytes(&w, &index, (uint32_t)sizeof(index));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginQueryIndexedEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndQueryIndexedEXT(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, uint32_t index) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &query, (uint32_t)sizeof(query));
    vfl_vk_w_bytes(&w, &index, (uint32_t)sizeof(index));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndQueryIndexedEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndirectByteCountEXT(VkCommandBuffer commandBuffer, uint32_t instanceCount, uint32_t firstInstance, VkBuffer counterBuffer, VkDeviceSize counterBufferOffset, uint32_t counterOffset, uint32_t vertexStride) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &instanceCount, (uint32_t)sizeof(instanceCount));
    vfl_vk_w_bytes(&w, &firstInstance, (uint32_t)sizeof(firstInstance));
    vfl_vk_w_u64(&w, (uint64_t)counterBuffer);
    vfl_vk_w_bytes(&w, &counterBufferOffset, (uint32_t)sizeof(counterBufferOffset));
    vfl_vk_w_bytes(&w, &counterOffset, (uint32_t)sizeof(counterOffset));
    vfl_vk_w_bytes(&w, &vertexStride, (uint32_t)sizeof(vertexStride));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndirectByteCountEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, uint32_t* pCounterCount, VkPerformanceCounterKHR* pCounters, VkPerformanceCounterDescriptionKHR* pCounterDescriptions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_bytes(&w, &queueFamilyIndex, (uint32_t)sizeof(queueFamilyIndex));
    { uint8_t _z[sizeof(*pCounterCount)] = {0}; vfl_vk_w_bytes(&w, pCounterCount ? (const void *)pCounterCount : (const void *)_z, (uint32_t)sizeof(*pCounterCount)); }
    { uint32_t _n = (uint32_t)((*pCounterCount)); vfl_vk_w_u32(&w, _n); }
    { uint32_t _n = (uint32_t)((*pCounterCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pCounterCount) vfl_vk_r_bytes(&r, pCounterCount, (uint32_t)sizeof(*pCounterCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pCounters) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pCounterCount)); ++_i) vfl_vk_unpack_VkPerformanceCounterKHR(&r, &pCounters[_i]); }
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pCounterDescriptions) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pCounterCount)); ++_i) vfl_vk_unpack_VkPerformanceCounterDescriptionKHR(&r, &pCounterDescriptions[_i]); }
    return (VkResult)_ret;
}
void vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR(VkPhysicalDevice physicalDevice, const VkQueryPoolPerformanceCreateInfoKHR* pPerformanceQueryCreateInfo, uint32_t* pNumPasses) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pPerformanceQueryCreateInfo ? 1 : 0);
    if (pPerformanceQueryCreateInfo) vfl_vk_pack_VkQueryPoolPerformanceCreateInfoKHR(&w, pPerformanceQueryCreateInfo);
    { uint8_t _z[sizeof(*pNumPasses)] = {0}; vfl_vk_w_bytes(&w, pNumPasses ? (const void *)pNumPasses : (const void *)_z, (uint32_t)sizeof(*pNumPasses)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pNumPasses) vfl_vk_r_bytes(&r, pNumPasses, (uint32_t)sizeof(*pNumPasses));
    (void)_ret;
}
VkResult vkAcquireProfilingLockKHR(VkDevice device, const VkAcquireProfilingLockInfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkAcquireProfilingLockInfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkAcquireProfilingLockKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkReleaseProfilingLockKHR(VkDevice device) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkReleaseProfilingLockKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetImageDrmFormatModifierPropertiesEXT(VkDevice device, VkImage image, VkImageDrmFormatModifierPropertiesEXT* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)image);
    vfl_vk_w_u32(&w, pProperties ? 1 : 0);
    if (pProperties) vfl_vk_pack_VkImageDrmFormatModifierPropertiesEXT(&w, pProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageDrmFormatModifierPropertiesEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pProperties) vfl_vk_unpack_VkImageDrmFormatModifierPropertiesEXT(&r, pProperties); }
    return (VkResult)_ret;
}
uint64_t vkGetBufferOpaqueCaptureAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkBufferDeviceAddressInfo(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetBufferOpaqueCaptureAddress, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (uint64_t)_ret;
}
VkDeviceAddress vkGetBufferDeviceAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkBufferDeviceAddressInfo(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetBufferDeviceAddress, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkDeviceAddress)_ret;
}
uint64_t vkGetDeviceMemoryOpaqueCaptureAddress(VkDevice device, const VkDeviceMemoryOpaqueCaptureAddressInfo* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDeviceMemoryOpaqueCaptureAddressInfo(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceMemoryOpaqueCaptureAddress, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (uint64_t)_ret;
}
VkResult vkGetPipelineExecutablePropertiesKHR(VkDevice device, const VkPipelineInfoKHR* pPipelineInfo, uint32_t* pExecutableCount, VkPipelineExecutablePropertiesKHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pPipelineInfo ? 1 : 0);
    if (pPipelineInfo) vfl_vk_pack_VkPipelineInfoKHR(&w, pPipelineInfo);
    { uint8_t _z[sizeof(*pExecutableCount)] = {0}; vfl_vk_w_bytes(&w, pExecutableCount ? (const void *)pExecutableCount : (const void *)_z, (uint32_t)sizeof(*pExecutableCount)); }
    { uint32_t _n = (uint32_t)((*pExecutableCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPipelineExecutablePropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pExecutableCount) vfl_vk_r_bytes(&r, pExecutableCount, (uint32_t)sizeof(*pExecutableCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pExecutableCount)); ++_i) vfl_vk_unpack_VkPipelineExecutablePropertiesKHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetPipelineExecutableStatisticsKHR(VkDevice device, const VkPipelineExecutableInfoKHR* pExecutableInfo, uint32_t* pStatisticCount, VkPipelineExecutableStatisticKHR* pStatistics) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pExecutableInfo ? 1 : 0);
    if (pExecutableInfo) vfl_vk_pack_VkPipelineExecutableInfoKHR(&w, pExecutableInfo);
    { uint8_t _z[sizeof(*pStatisticCount)] = {0}; vfl_vk_w_bytes(&w, pStatisticCount ? (const void *)pStatisticCount : (const void *)_z, (uint32_t)sizeof(*pStatisticCount)); }
    { uint32_t _n = (uint32_t)((*pStatisticCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPipelineExecutableStatisticsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pStatisticCount) vfl_vk_r_bytes(&r, pStatisticCount, (uint32_t)sizeof(*pStatisticCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pStatistics) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pStatisticCount)); ++_i) vfl_vk_unpack_VkPipelineExecutableStatisticKHR(&r, &pStatistics[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetPipelineExecutableInternalRepresentationsKHR(VkDevice device, const VkPipelineExecutableInfoKHR* pExecutableInfo, uint32_t* pInternalRepresentationCount, VkPipelineExecutableInternalRepresentationKHR* pInternalRepresentations) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pExecutableInfo ? 1 : 0);
    if (pExecutableInfo) vfl_vk_pack_VkPipelineExecutableInfoKHR(&w, pExecutableInfo);
    { uint8_t _z[sizeof(*pInternalRepresentationCount)] = {0}; vfl_vk_w_bytes(&w, pInternalRepresentationCount ? (const void *)pInternalRepresentationCount : (const void *)_z, (uint32_t)sizeof(*pInternalRepresentationCount)); }
    { uint32_t _n = (uint32_t)((*pInternalRepresentationCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPipelineExecutableInternalRepresentationsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pInternalRepresentationCount) vfl_vk_r_bytes(&r, pInternalRepresentationCount, (uint32_t)sizeof(*pInternalRepresentationCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pInternalRepresentations) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pInternalRepresentationCount)); ++_i) vfl_vk_unpack_VkPipelineExecutableInternalRepresentationKHR(&r, &pInternalRepresentations[_i]); }
    return (VkResult)_ret;
}
void vkCmdSetLineStipple(VkCommandBuffer commandBuffer, uint32_t lineStippleFactor, uint16_t lineStipplePattern) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &lineStippleFactor, (uint32_t)sizeof(lineStippleFactor));
    vfl_vk_w_bytes(&w, &lineStipplePattern, (uint32_t)sizeof(lineStipplePattern));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetLineStipple, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPhysicalDeviceToolProperties(VkPhysicalDevice physicalDevice, uint32_t* pToolCount, VkPhysicalDeviceToolProperties* pToolProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pToolCount)] = {0}; vfl_vk_w_bytes(&w, pToolCount ? (const void *)pToolCount : (const void *)_z, (uint32_t)sizeof(*pToolCount)); }
    { uint32_t _n = (uint32_t)((*pToolCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceToolProperties, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pToolCount) vfl_vk_r_bytes(&r, pToolCount, (uint32_t)sizeof(*pToolCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pToolProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pToolCount)); ++_i) vfl_vk_unpack_VkPhysicalDeviceToolProperties(&r, &pToolProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkCreateDeferredOperationKHR(VkDevice device, const VkAllocationCallbacks* pAllocator, VkDeferredOperationKHR* pDeferredOperation) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pDeferredOperation_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkDeferredOperationKHR, 0, &_pDeferredOperation_id);
    vfl_vk_w_u64(&w, _pDeferredOperation_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateDeferredOperationKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pDeferredOperation = (VkDeferredOperationKHR)_pDeferredOperation_id;
    return (VkResult)_ret;
}
void vkDestroyDeferredOperationKHR(VkDevice device, VkDeferredOperationKHR operation, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)operation);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyDeferredOperationKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
uint32_t vkGetDeferredOperationMaxConcurrencyKHR(VkDevice device, VkDeferredOperationKHR operation) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)operation);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeferredOperationMaxConcurrencyKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (uint32_t)_ret;
}
VkResult vkGetDeferredOperationResultKHR(VkDevice device, VkDeferredOperationKHR operation) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)operation);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeferredOperationResultKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkDeferredOperationJoinKHR(VkDevice device, VkDeferredOperationKHR operation) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)operation);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDeferredOperationJoinKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdSetCullMode(VkCommandBuffer commandBuffer, VkCullModeFlags cullMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &cullMode, (uint32_t)sizeof(cullMode));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetCullMode, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetFrontFace(VkCommandBuffer commandBuffer, VkFrontFace frontFace) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &frontFace, (uint32_t)sizeof(frontFace));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetFrontFace, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetPrimitiveTopology(VkCommandBuffer commandBuffer, VkPrimitiveTopology primitiveTopology) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &primitiveTopology, (uint32_t)sizeof(primitiveTopology));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetPrimitiveTopology, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetViewportWithCount(VkCommandBuffer commandBuffer, uint32_t viewportCount, const VkViewport* pViewports) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &viewportCount, (uint32_t)sizeof(viewportCount));
    { uint32_t _n = (uint32_t)(viewportCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pViewports) vfl_vk_pack_VkViewport(&w, &pViewports[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetViewportWithCount, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetScissorWithCount(VkCommandBuffer commandBuffer, uint32_t scissorCount, const VkRect2D* pScissors) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &scissorCount, (uint32_t)sizeof(scissorCount));
    { uint32_t _n = (uint32_t)(scissorCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pScissors) vfl_vk_pack_VkRect2D(&w, &pScissors[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetScissorWithCount, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindIndexBuffer2(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkDeviceSize size, VkIndexType indexType) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)buffer);
    vfl_vk_w_bytes(&w, &offset, (uint32_t)sizeof(offset));
    vfl_vk_w_bytes(&w, &size, (uint32_t)sizeof(size));
    vfl_vk_w_bytes(&w, &indexType, (uint32_t)sizeof(indexType));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindIndexBuffer2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindVertexBuffers2(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes, const VkDeviceSize* pStrides) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstBinding, (uint32_t)sizeof(firstBinding));
    vfl_vk_w_bytes(&w, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBuffers_n = (uint32_t)(bindingCount);
    uint64_t _pBuffers_ids[_pBuffers_n ? _pBuffers_n : 1];
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkBuffer, 0, &_pBuffers_ids[_i]);
    vfl_vk_w_u32(&w, _pBuffers_n);
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) vfl_vk_w_u64(&w, _pBuffers_ids[_i]);
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); if (_n && pOffsets) vfl_vk_w_bytes(&w, pOffsets, _n * (uint32_t)sizeof(*pOffsets)); }
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); if (_n && pSizes) vfl_vk_w_bytes(&w, pSizes, _n * (uint32_t)sizeof(*pSizes)); }
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); if (_n && pStrides) vfl_vk_w_bytes(&w, pStrides, _n * (uint32_t)sizeof(*pStrides)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindVertexBuffers2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthTestEnable(VkCommandBuffer commandBuffer, VkBool32 depthTestEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthTestEnable, (uint32_t)sizeof(depthTestEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthTestEnable, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthWriteEnable(VkCommandBuffer commandBuffer, VkBool32 depthWriteEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthWriteEnable, (uint32_t)sizeof(depthWriteEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthWriteEnable, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthCompareOp(VkCommandBuffer commandBuffer, VkCompareOp depthCompareOp) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthCompareOp, (uint32_t)sizeof(depthCompareOp));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthCompareOp, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthBoundsTestEnable(VkCommandBuffer commandBuffer, VkBool32 depthBoundsTestEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthBoundsTestEnable, (uint32_t)sizeof(depthBoundsTestEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthBoundsTestEnable, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetStencilTestEnable(VkCommandBuffer commandBuffer, VkBool32 stencilTestEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &stencilTestEnable, (uint32_t)sizeof(stencilTestEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetStencilTestEnable, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetStencilOp(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, VkStencilOp failOp, VkStencilOp passOp, VkStencilOp depthFailOp, VkCompareOp compareOp) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &faceMask, (uint32_t)sizeof(faceMask));
    vfl_vk_w_bytes(&w, &failOp, (uint32_t)sizeof(failOp));
    vfl_vk_w_bytes(&w, &passOp, (uint32_t)sizeof(passOp));
    vfl_vk_w_bytes(&w, &depthFailOp, (uint32_t)sizeof(depthFailOp));
    vfl_vk_w_bytes(&w, &compareOp, (uint32_t)sizeof(compareOp));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetStencilOp, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetPatchControlPointsEXT(VkCommandBuffer commandBuffer, uint32_t patchControlPoints) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &patchControlPoints, (uint32_t)sizeof(patchControlPoints));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetPatchControlPointsEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetRasterizerDiscardEnable(VkCommandBuffer commandBuffer, VkBool32 rasterizerDiscardEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &rasterizerDiscardEnable, (uint32_t)sizeof(rasterizerDiscardEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetRasterizerDiscardEnable, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthBiasEnable(VkCommandBuffer commandBuffer, VkBool32 depthBiasEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthBiasEnable, (uint32_t)sizeof(depthBiasEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthBiasEnable, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetLogicOpEXT(VkCommandBuffer commandBuffer, VkLogicOp logicOp) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &logicOp, (uint32_t)sizeof(logicOp));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetLogicOpEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetPrimitiveRestartEnable(VkCommandBuffer commandBuffer, VkBool32 primitiveRestartEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &primitiveRestartEnable, (uint32_t)sizeof(primitiveRestartEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetPrimitiveRestartEnable, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetTessellationDomainOriginEXT(VkCommandBuffer commandBuffer, VkTessellationDomainOrigin domainOrigin) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &domainOrigin, (uint32_t)sizeof(domainOrigin));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetTessellationDomainOriginEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthClampEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthClampEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthClampEnable, (uint32_t)sizeof(depthClampEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthClampEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetPolygonModeEXT(VkCommandBuffer commandBuffer, VkPolygonMode polygonMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &polygonMode, (uint32_t)sizeof(polygonMode));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetPolygonModeEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetRasterizationSamplesEXT(VkCommandBuffer commandBuffer, VkSampleCountFlagBits rasterizationSamples) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &rasterizationSamples, (uint32_t)sizeof(rasterizationSamples));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetRasterizationSamplesEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetSampleMaskEXT(VkCommandBuffer commandBuffer, VkSampleCountFlagBits samples, const VkSampleMask* pSampleMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &samples, (uint32_t)sizeof(samples));
    { uint8_t _z[sizeof(*pSampleMask)] = {0}; vfl_vk_w_bytes(&w, pSampleMask ? (const void *)pSampleMask : (const void *)_z, (uint32_t)sizeof(*pSampleMask)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetSampleMaskEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetAlphaToCoverageEnableEXT(VkCommandBuffer commandBuffer, VkBool32 alphaToCoverageEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &alphaToCoverageEnable, (uint32_t)sizeof(alphaToCoverageEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetAlphaToCoverageEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetAlphaToOneEnableEXT(VkCommandBuffer commandBuffer, VkBool32 alphaToOneEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &alphaToOneEnable, (uint32_t)sizeof(alphaToOneEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetAlphaToOneEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetLogicOpEnableEXT(VkCommandBuffer commandBuffer, VkBool32 logicOpEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &logicOpEnable, (uint32_t)sizeof(logicOpEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetLogicOpEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetColorBlendEnableEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkBool32* pColorBlendEnables) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    vfl_vk_w_bytes(&w, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    { uint32_t _n = (uint32_t)(attachmentCount); vfl_vk_w_u32(&w, _n); if (_n && pColorBlendEnables) vfl_vk_w_bytes(&w, pColorBlendEnables, _n * (uint32_t)sizeof(*pColorBlendEnables)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetColorBlendEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetColorBlendEquationEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorBlendEquationEXT* pColorBlendEquations) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    vfl_vk_w_bytes(&w, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    { uint32_t _n = (uint32_t)(attachmentCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pColorBlendEquations) vfl_vk_pack_VkColorBlendEquationEXT(&w, &pColorBlendEquations[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetColorBlendEquationEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetColorWriteMaskEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorComponentFlags* pColorWriteMasks) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    vfl_vk_w_bytes(&w, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    { uint32_t _n = (uint32_t)(attachmentCount); vfl_vk_w_u32(&w, _n); if (_n && pColorWriteMasks) vfl_vk_w_bytes(&w, pColorWriteMasks, _n * (uint32_t)sizeof(*pColorWriteMasks)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetColorWriteMaskEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetRasterizationStreamEXT(VkCommandBuffer commandBuffer, uint32_t rasterizationStream) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &rasterizationStream, (uint32_t)sizeof(rasterizationStream));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetRasterizationStreamEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetConservativeRasterizationModeEXT(VkCommandBuffer commandBuffer, VkConservativeRasterizationModeEXT conservativeRasterizationMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &conservativeRasterizationMode, (uint32_t)sizeof(conservativeRasterizationMode));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetConservativeRasterizationModeEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetExtraPrimitiveOverestimationSizeEXT(VkCommandBuffer commandBuffer, float extraPrimitiveOverestimationSize) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &extraPrimitiveOverestimationSize, (uint32_t)sizeof(extraPrimitiveOverestimationSize));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetExtraPrimitiveOverestimationSizeEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthClipEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthClipEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthClipEnable, (uint32_t)sizeof(depthClipEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthClipEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetSampleLocationsEnableEXT(VkCommandBuffer commandBuffer, VkBool32 sampleLocationsEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &sampleLocationsEnable, (uint32_t)sizeof(sampleLocationsEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetSampleLocationsEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetColorBlendAdvancedEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorBlendAdvancedEXT* pColorBlendAdvanced) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstAttachment, (uint32_t)sizeof(firstAttachment));
    vfl_vk_w_bytes(&w, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    { uint32_t _n = (uint32_t)(attachmentCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pColorBlendAdvanced) vfl_vk_pack_VkColorBlendAdvancedEXT(&w, &pColorBlendAdvanced[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetColorBlendAdvancedEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetProvokingVertexModeEXT(VkCommandBuffer commandBuffer, VkProvokingVertexModeEXT provokingVertexMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &provokingVertexMode, (uint32_t)sizeof(provokingVertexMode));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetProvokingVertexModeEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetLineRasterizationModeEXT(VkCommandBuffer commandBuffer, VkLineRasterizationModeEXT lineRasterizationMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &lineRasterizationMode, (uint32_t)sizeof(lineRasterizationMode));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetLineRasterizationModeEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetLineStippleEnableEXT(VkCommandBuffer commandBuffer, VkBool32 stippledLineEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &stippledLineEnable, (uint32_t)sizeof(stippledLineEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetLineStippleEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthClipNegativeOneToOneEXT(VkCommandBuffer commandBuffer, VkBool32 negativeOneToOne) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &negativeOneToOne, (uint32_t)sizeof(negativeOneToOne));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthClipNegativeOneToOneEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetViewportWScalingEnableNV(VkCommandBuffer commandBuffer, VkBool32 viewportWScalingEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &viewportWScalingEnable, (uint32_t)sizeof(viewportWScalingEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetViewportWScalingEnableNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetViewportSwizzleNV(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewportSwizzleNV* pViewportSwizzles) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstViewport, (uint32_t)sizeof(firstViewport));
    vfl_vk_w_bytes(&w, &viewportCount, (uint32_t)sizeof(viewportCount));
    { uint32_t _n = (uint32_t)(viewportCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pViewportSwizzles) vfl_vk_pack_VkViewportSwizzleNV(&w, &pViewportSwizzles[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetViewportSwizzleNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetCoverageToColorEnableNV(VkCommandBuffer commandBuffer, VkBool32 coverageToColorEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &coverageToColorEnable, (uint32_t)sizeof(coverageToColorEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetCoverageToColorEnableNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetCoverageToColorLocationNV(VkCommandBuffer commandBuffer, uint32_t coverageToColorLocation) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &coverageToColorLocation, (uint32_t)sizeof(coverageToColorLocation));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetCoverageToColorLocationNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetCoverageModulationModeNV(VkCommandBuffer commandBuffer, VkCoverageModulationModeNV coverageModulationMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &coverageModulationMode, (uint32_t)sizeof(coverageModulationMode));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetCoverageModulationModeNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetCoverageModulationTableEnableNV(VkCommandBuffer commandBuffer, VkBool32 coverageModulationTableEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &coverageModulationTableEnable, (uint32_t)sizeof(coverageModulationTableEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetCoverageModulationTableEnableNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetCoverageModulationTableNV(VkCommandBuffer commandBuffer, uint32_t coverageModulationTableCount, const float* pCoverageModulationTable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &coverageModulationTableCount, (uint32_t)sizeof(coverageModulationTableCount));
    { uint32_t _n = (uint32_t)(coverageModulationTableCount); vfl_vk_w_u32(&w, _n); if (_n && pCoverageModulationTable) vfl_vk_w_bytes(&w, pCoverageModulationTable, _n * (uint32_t)sizeof(*pCoverageModulationTable)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetCoverageModulationTableNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetShadingRateImageEnableNV(VkCommandBuffer commandBuffer, VkBool32 shadingRateImageEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &shadingRateImageEnable, (uint32_t)sizeof(shadingRateImageEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetShadingRateImageEnableNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetCoverageReductionModeNV(VkCommandBuffer commandBuffer, VkCoverageReductionModeNV coverageReductionMode) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &coverageReductionMode, (uint32_t)sizeof(coverageReductionMode));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetCoverageReductionModeNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetRepresentativeFragmentTestEnableNV(VkCommandBuffer commandBuffer, VkBool32 representativeFragmentTestEnable) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &representativeFragmentTestEnable, (uint32_t)sizeof(representativeFragmentTestEnable));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetRepresentativeFragmentTestEnableNV, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreatePrivateDataSlot(VkDevice device, const VkPrivateDataSlotCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPrivateDataSlot* pPrivateDataSlot) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkPrivateDataSlotCreateInfo(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pPrivateDataSlot_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkPrivateDataSlot, 0, &_pPrivateDataSlot_id);
    vfl_vk_w_u64(&w, _pPrivateDataSlot_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreatePrivateDataSlot, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pPrivateDataSlot = (VkPrivateDataSlot)_pPrivateDataSlot_id;
    return (VkResult)_ret;
}
void vkDestroyPrivateDataSlot(VkDevice device, VkPrivateDataSlot privateDataSlot, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)privateDataSlot);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyPrivateDataSlot, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkSetPrivateData(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t data) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &objectType, (uint32_t)sizeof(objectType));
    vfl_vk_w_bytes(&w, &objectHandle, (uint32_t)sizeof(objectHandle));
    vfl_vk_w_u64(&w, (uint64_t)privateDataSlot);
    vfl_vk_w_bytes(&w, &data, (uint32_t)sizeof(data));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkSetPrivateData, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkGetPrivateData(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &objectType, (uint32_t)sizeof(objectType));
    vfl_vk_w_bytes(&w, &objectHandle, (uint32_t)sizeof(objectHandle));
    vfl_vk_w_u64(&w, (uint64_t)privateDataSlot);
    { uint8_t _z[sizeof(*pData)] = {0}; vfl_vk_w_bytes(&w, pData ? (const void *)pData : (const void *)_z, (uint32_t)sizeof(*pData)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPrivateData, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pData) vfl_vk_r_bytes(&r, pData, (uint32_t)sizeof(*pData));
    (void)_ret;
}
void vkCmdCopyBuffer2(VkCommandBuffer commandBuffer, const VkCopyBufferInfo2* pCopyBufferInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyBufferInfo ? 1 : 0);
    if (pCopyBufferInfo) vfl_vk_pack_VkCopyBufferInfo2(&w, pCopyBufferInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyBuffer2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyImage2(VkCommandBuffer commandBuffer, const VkCopyImageInfo2* pCopyImageInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyImageInfo ? 1 : 0);
    if (pCopyImageInfo) vfl_vk_pack_VkCopyImageInfo2(&w, pCopyImageInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyImage2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBlitImage2(VkCommandBuffer commandBuffer, const VkBlitImageInfo2* pBlitImageInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pBlitImageInfo ? 1 : 0);
    if (pBlitImageInfo) vfl_vk_pack_VkBlitImageInfo2(&w, pBlitImageInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBlitImage2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyBufferToImage2(VkCommandBuffer commandBuffer, const VkCopyBufferToImageInfo2* pCopyBufferToImageInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyBufferToImageInfo ? 1 : 0);
    if (pCopyBufferToImageInfo) vfl_vk_pack_VkCopyBufferToImageInfo2(&w, pCopyBufferToImageInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyBufferToImage2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyImageToBuffer2(VkCommandBuffer commandBuffer, const VkCopyImageToBufferInfo2* pCopyImageToBufferInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyImageToBufferInfo ? 1 : 0);
    if (pCopyImageToBufferInfo) vfl_vk_pack_VkCopyImageToBufferInfo2(&w, pCopyImageToBufferInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyImageToBuffer2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdResolveImage2(VkCommandBuffer commandBuffer, const VkResolveImageInfo2* pResolveImageInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pResolveImageInfo ? 1 : 0);
    if (pResolveImageInfo) vfl_vk_pack_VkResolveImageInfo2(&w, pResolveImageInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdResolveImage2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPhysicalDeviceRefreshableObjectTypesKHR(VkPhysicalDevice physicalDevice, uint32_t* pRefreshableObjectTypeCount, VkObjectType* pRefreshableObjectTypes) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pRefreshableObjectTypeCount)] = {0}; vfl_vk_w_bytes(&w, pRefreshableObjectTypeCount ? (const void *)pRefreshableObjectTypeCount : (const void *)_z, (uint32_t)sizeof(*pRefreshableObjectTypeCount)); }
    { uint32_t _n = (uint32_t)((*pRefreshableObjectTypeCount)); vfl_vk_w_u32(&w, _n); if (_n && pRefreshableObjectTypes) vfl_vk_w_bytes(&w, pRefreshableObjectTypes, _n * (uint32_t)sizeof(*pRefreshableObjectTypes)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceRefreshableObjectTypesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pRefreshableObjectTypeCount) vfl_vk_r_bytes(&r, pRefreshableObjectTypeCount, (uint32_t)sizeof(*pRefreshableObjectTypeCount));
    if (pRefreshableObjectTypes) vfl_vk_r_bytes(&r, pRefreshableObjectTypes, (uint32_t)sizeof(*pRefreshableObjectTypes));
    return (VkResult)_ret;
}
void vkCmdSetFragmentShadingRateKHR(VkCommandBuffer commandBuffer, const VkExtent2D* pFragmentSize, const VkFragmentShadingRateCombinerOpKHR* combinerOps) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pFragmentSize ? 1 : 0);
    if (pFragmentSize) vfl_vk_pack_VkExtent2D(&w, pFragmentSize);
    { uint8_t _z[sizeof(*combinerOps)] = {0}; vfl_vk_w_bytes(&w, combinerOps ? (const void *)combinerOps : (const void *)_z, (uint32_t)sizeof(*combinerOps)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetFragmentShadingRateKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPhysicalDeviceFragmentShadingRatesKHR(VkPhysicalDevice physicalDevice, uint32_t* pFragmentShadingRateCount, VkPhysicalDeviceFragmentShadingRateKHR* pFragmentShadingRates) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pFragmentShadingRateCount)] = {0}; vfl_vk_w_bytes(&w, pFragmentShadingRateCount ? (const void *)pFragmentShadingRateCount : (const void *)_z, (uint32_t)sizeof(*pFragmentShadingRateCount)); }
    { uint32_t _n = (uint32_t)((*pFragmentShadingRateCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceFragmentShadingRatesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pFragmentShadingRateCount) vfl_vk_r_bytes(&r, pFragmentShadingRateCount, (uint32_t)sizeof(*pFragmentShadingRateCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pFragmentShadingRates) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pFragmentShadingRateCount)); ++_i) vfl_vk_unpack_VkPhysicalDeviceFragmentShadingRateKHR(&r, &pFragmentShadingRates[_i]); }
    return (VkResult)_ret;
}
void vkCmdSetVertexInputEXT(VkCommandBuffer commandBuffer, uint32_t vertexBindingDescriptionCount, const VkVertexInputBindingDescription2EXT* pVertexBindingDescriptions, uint32_t vertexAttributeDescriptionCount, const VkVertexInputAttributeDescription2EXT* pVertexAttributeDescriptions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &vertexBindingDescriptionCount, (uint32_t)sizeof(vertexBindingDescriptionCount));
    { uint32_t _n = (uint32_t)(vertexBindingDescriptionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pVertexBindingDescriptions) vfl_vk_pack_VkVertexInputBindingDescription2EXT(&w, &pVertexBindingDescriptions[_i]); }
    vfl_vk_w_bytes(&w, &vertexAttributeDescriptionCount, (uint32_t)sizeof(vertexAttributeDescriptionCount));
    { uint32_t _n = (uint32_t)(vertexAttributeDescriptionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pVertexAttributeDescriptions) vfl_vk_pack_VkVertexInputAttributeDescription2EXT(&w, &pVertexAttributeDescriptions[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetVertexInputEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetColorWriteEnableEXT(VkCommandBuffer commandBuffer, uint32_t attachmentCount, const VkBool32* pColorWriteEnables) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    { uint32_t _n = (uint32_t)(attachmentCount); vfl_vk_w_u32(&w, _n); if (_n && pColorWriteEnables) vfl_vk_w_bytes(&w, pColorWriteEnables, _n * (uint32_t)sizeof(*pColorWriteEnables)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetColorWriteEnableEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetEvent2(VkCommandBuffer commandBuffer, VkEvent event, const VkDependencyInfo* pDependencyInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)event);
    vfl_vk_w_u32(&w, pDependencyInfo ? 1 : 0);
    if (pDependencyInfo) vfl_vk_pack_VkDependencyInfo(&w, pDependencyInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetEvent2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdResetEvent2(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags2 stageMask) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)event);
    vfl_vk_w_bytes(&w, &stageMask, (uint32_t)sizeof(stageMask));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdResetEvent2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdWaitEvents2(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, const VkDependencyInfo* pDependencyInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &eventCount, (uint32_t)sizeof(eventCount));
    uint32_t _pEvents_n = (uint32_t)(eventCount);
    uint64_t _pEvents_ids[_pEvents_n ? _pEvents_n : 1];
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkEvent, 0, &_pEvents_ids[_i]);
    vfl_vk_w_u32(&w, _pEvents_n);
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) vfl_vk_w_u64(&w, _pEvents_ids[_i]);
    { uint32_t _n = (uint32_t)(eventCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pDependencyInfos) vfl_vk_pack_VkDependencyInfo(&w, &pDependencyInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdWaitEvents2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdPipelineBarrier2(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pDependencyInfo ? 1 : 0);
    if (pDependencyInfo) vfl_vk_pack_VkDependencyInfo(&w, pDependencyInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdPipelineBarrier2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)queue);
    vfl_vk_w_bytes(&w, &submitCount, (uint32_t)sizeof(submitCount));
    { uint32_t _n = (uint32_t)(submitCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pSubmits) vfl_vk_pack_VkSubmitInfo2(&w, &pSubmits[_i]); }
    vfl_vk_w_u64(&w, (uint64_t)fence);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkQueueSubmit2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdWriteTimestamp2(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkQueryPool queryPool, uint32_t query) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &stage, (uint32_t)sizeof(stage));
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &query, (uint32_t)sizeof(query));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdWriteTimestamp2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCopyMemoryToImage(VkDevice device, const VkCopyMemoryToImageInfo* pCopyMemoryToImageInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCopyMemoryToImageInfo ? 1 : 0);
    if (pCopyMemoryToImageInfo) vfl_vk_pack_VkCopyMemoryToImageInfo(&w, pCopyMemoryToImageInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCopyMemoryToImage, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkCopyImageToMemory(VkDevice device, const VkCopyImageToMemoryInfo* pCopyImageToMemoryInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCopyImageToMemoryInfo ? 1 : 0);
    if (pCopyImageToMemoryInfo) vfl_vk_pack_VkCopyImageToMemoryInfo(&w, pCopyImageToMemoryInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCopyImageToMemory, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkCopyImageToImage(VkDevice device, const VkCopyImageToImageInfo* pCopyImageToImageInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCopyImageToImageInfo ? 1 : 0);
    if (pCopyImageToImageInfo) vfl_vk_pack_VkCopyImageToImageInfo(&w, pCopyImageToImageInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCopyImageToImage, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkTransitionImageLayout(VkDevice device, uint32_t transitionCount, const VkHostImageLayoutTransitionInfo* pTransitions) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &transitionCount, (uint32_t)sizeof(transitionCount));
    { uint32_t _n = (uint32_t)(transitionCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pTransitions) vfl_vk_pack_VkHostImageLayoutTransitionInfo(&w, &pTransitions[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkTransitionImageLayout, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceVideoCapabilitiesKHR(VkPhysicalDevice physicalDevice, const VkVideoProfileInfoKHR* pVideoProfile, VkVideoCapabilitiesKHR* pCapabilities) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pVideoProfile ? 1 : 0);
    if (pVideoProfile) vfl_vk_pack_VkVideoProfileInfoKHR(&w, pVideoProfile);
    vfl_vk_w_u32(&w, pCapabilities ? 1 : 0);
    if (pCapabilities) vfl_vk_pack_VkVideoCapabilitiesKHR(&w, pCapabilities);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceVideoCapabilitiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pCapabilities) vfl_vk_unpack_VkVideoCapabilitiesKHR(&r, pCapabilities); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceVideoFormatPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceVideoFormatInfoKHR* pVideoFormatInfo, uint32_t* pVideoFormatPropertyCount, VkVideoFormatPropertiesKHR* pVideoFormatProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pVideoFormatInfo ? 1 : 0);
    if (pVideoFormatInfo) vfl_vk_pack_VkPhysicalDeviceVideoFormatInfoKHR(&w, pVideoFormatInfo);
    { uint8_t _z[sizeof(*pVideoFormatPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pVideoFormatPropertyCount ? (const void *)pVideoFormatPropertyCount : (const void *)_z, (uint32_t)sizeof(*pVideoFormatPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pVideoFormatPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceVideoFormatPropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pVideoFormatPropertyCount) vfl_vk_r_bytes(&r, pVideoFormatPropertyCount, (uint32_t)sizeof(*pVideoFormatPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pVideoFormatProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pVideoFormatPropertyCount)); ++_i) vfl_vk_unpack_VkVideoFormatPropertiesKHR(&r, &pVideoFormatProperties[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR* pQualityLevelInfo, VkVideoEncodeQualityLevelPropertiesKHR* pQualityLevelProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    vfl_vk_w_u32(&w, pQualityLevelInfo ? 1 : 0);
    if (pQualityLevelInfo) vfl_vk_pack_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR(&w, pQualityLevelInfo);
    vfl_vk_w_u32(&w, pQualityLevelProperties ? 1 : 0);
    if (pQualityLevelProperties) vfl_vk_pack_VkVideoEncodeQualityLevelPropertiesKHR(&w, pQualityLevelProperties);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pQualityLevelProperties) vfl_vk_unpack_VkVideoEncodeQualityLevelPropertiesKHR(&r, pQualityLevelProperties); }
    return (VkResult)_ret;
}
VkResult vkCreateVideoSessionKHR(VkDevice device, const VkVideoSessionCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkVideoSessionKHR* pVideoSession) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkVideoSessionCreateInfoKHR(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pVideoSession_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkVideoSessionKHR, 0, &_pVideoSession_id);
    vfl_vk_w_u64(&w, _pVideoSession_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateVideoSessionKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pVideoSession = (VkVideoSessionKHR)_pVideoSession_id;
    return (VkResult)_ret;
}
void vkDestroyVideoSessionKHR(VkDevice device, VkVideoSessionKHR videoSession, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)videoSession);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyVideoSessionKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateVideoSessionParametersKHR(VkDevice device, const VkVideoSessionParametersCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkVideoSessionParametersKHR* pVideoSessionParameters) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkVideoSessionParametersCreateInfoKHR(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pVideoSessionParameters_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkVideoSessionParametersKHR, 0, &_pVideoSessionParameters_id);
    vfl_vk_w_u64(&w, _pVideoSessionParameters_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateVideoSessionParametersKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pVideoSessionParameters = (VkVideoSessionParametersKHR)_pVideoSessionParameters_id;
    return (VkResult)_ret;
}
VkResult vkUpdateVideoSessionParametersKHR(VkDevice device, VkVideoSessionParametersKHR videoSessionParameters, const VkVideoSessionParametersUpdateInfoKHR* pUpdateInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)videoSessionParameters);
    vfl_vk_w_u32(&w, pUpdateInfo ? 1 : 0);
    if (pUpdateInfo) vfl_vk_pack_VkVideoSessionParametersUpdateInfoKHR(&w, pUpdateInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkUpdateVideoSessionParametersKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkGetEncodedVideoSessionParametersKHR(VkDevice device, const VkVideoEncodeSessionParametersGetInfoKHR* pVideoSessionParametersInfo, VkVideoEncodeSessionParametersFeedbackInfoKHR* pFeedbackInfo, size_t* pDataSize, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pVideoSessionParametersInfo ? 1 : 0);
    if (pVideoSessionParametersInfo) vfl_vk_pack_VkVideoEncodeSessionParametersGetInfoKHR(&w, pVideoSessionParametersInfo);
    vfl_vk_w_u32(&w, pFeedbackInfo ? 1 : 0);
    if (pFeedbackInfo) vfl_vk_pack_VkVideoEncodeSessionParametersFeedbackInfoKHR(&w, pFeedbackInfo);
    { uint8_t _z[sizeof(*pDataSize)] = {0}; vfl_vk_w_bytes(&w, pDataSize ? (const void *)pDataSize : (const void *)_z, (uint32_t)sizeof(*pDataSize)); }
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetEncodedVideoSessionParametersKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pFeedbackInfo) vfl_vk_unpack_VkVideoEncodeSessionParametersFeedbackInfoKHR(&r, pFeedbackInfo); }
    if (pDataSize) vfl_vk_r_bytes(&r, pDataSize, (uint32_t)sizeof(*pDataSize));
    return (VkResult)_ret;
}
void vkDestroyVideoSessionParametersKHR(VkDevice device, VkVideoSessionParametersKHR videoSessionParameters, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)videoSessionParameters);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyVideoSessionParametersKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetVideoSessionMemoryRequirementsKHR(VkDevice device, VkVideoSessionKHR videoSession, uint32_t* pMemoryRequirementsCount, VkVideoSessionMemoryRequirementsKHR* pMemoryRequirements) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)videoSession);
    { uint8_t _z[sizeof(*pMemoryRequirementsCount)] = {0}; vfl_vk_w_bytes(&w, pMemoryRequirementsCount ? (const void *)pMemoryRequirementsCount : (const void *)_z, (uint32_t)sizeof(*pMemoryRequirementsCount)); }
    { uint32_t _n = (uint32_t)((*pMemoryRequirementsCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetVideoSessionMemoryRequirementsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pMemoryRequirementsCount) vfl_vk_r_bytes(&r, pMemoryRequirementsCount, (uint32_t)sizeof(*pMemoryRequirementsCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pMemoryRequirements) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pMemoryRequirementsCount)); ++_i) vfl_vk_unpack_VkVideoSessionMemoryRequirementsKHR(&r, &pMemoryRequirements[_i]); }
    return (VkResult)_ret;
}
VkResult vkBindVideoSessionMemoryKHR(VkDevice device, VkVideoSessionKHR videoSession, uint32_t bindSessionMemoryInfoCount, const VkBindVideoSessionMemoryInfoKHR* pBindSessionMemoryInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)videoSession);
    vfl_vk_w_bytes(&w, &bindSessionMemoryInfoCount, (uint32_t)sizeof(bindSessionMemoryInfoCount));
    { uint32_t _n = (uint32_t)(bindSessionMemoryInfoCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBindSessionMemoryInfos) vfl_vk_pack_VkBindVideoSessionMemoryInfoKHR(&w, &pBindSessionMemoryInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkBindVideoSessionMemoryKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdDecodeVideoKHR(VkCommandBuffer commandBuffer, const VkVideoDecodeInfoKHR* pDecodeInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pDecodeInfo ? 1 : 0);
    if (pDecodeInfo) vfl_vk_pack_VkVideoDecodeInfoKHR(&w, pDecodeInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDecodeVideoKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoBeginCodingInfoKHR* pBeginInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pBeginInfo ? 1 : 0);
    if (pBeginInfo) vfl_vk_pack_VkVideoBeginCodingInfoKHR(&w, pBeginInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginVideoCodingKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdControlVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoCodingControlInfoKHR* pCodingControlInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCodingControlInfo ? 1 : 0);
    if (pCodingControlInfo) vfl_vk_pack_VkVideoCodingControlInfoKHR(&w, pCodingControlInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdControlVideoCodingKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoEndCodingInfoKHR* pEndCodingInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pEndCodingInfo ? 1 : 0);
    if (pEndCodingInfo) vfl_vk_pack_VkVideoEndCodingInfoKHR(&w, pEndCodingInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndVideoCodingKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEncodeVideoKHR(VkCommandBuffer commandBuffer, const VkVideoEncodeInfoKHR* pEncodeInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pEncodeInfo ? 1 : 0);
    if (pEncodeInfo) vfl_vk_pack_VkVideoEncodeInfoKHR(&w, pEncodeInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEncodeVideoKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkGetDescriptorSetLayoutSizeEXT(VkDevice device, VkDescriptorSetLayout layout, VkDeviceSize* pLayoutSizeInBytes) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)layout);
    { uint8_t _z[sizeof(*pLayoutSizeInBytes)] = {0}; vfl_vk_w_bytes(&w, pLayoutSizeInBytes ? (const void *)pLayoutSizeInBytes : (const void *)_z, (uint32_t)sizeof(*pLayoutSizeInBytes)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDescriptorSetLayoutSizeEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pLayoutSizeInBytes) vfl_vk_r_bytes(&r, pLayoutSizeInBytes, (uint32_t)sizeof(*pLayoutSizeInBytes));
    (void)_ret;
}
void vkGetDescriptorSetLayoutBindingOffsetEXT(VkDevice device, VkDescriptorSetLayout layout, uint32_t binding, VkDeviceSize* pOffset) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)layout);
    vfl_vk_w_bytes(&w, &binding, (uint32_t)sizeof(binding));
    { uint8_t _z[sizeof(*pOffset)] = {0}; vfl_vk_w_bytes(&w, pOffset ? (const void *)pOffset : (const void *)_z, (uint32_t)sizeof(*pOffset)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDescriptorSetLayoutBindingOffsetEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pOffset) vfl_vk_r_bytes(&r, pOffset, (uint32_t)sizeof(*pOffset));
    (void)_ret;
}
void vkGetDescriptorEXT(VkDevice device, const VkDescriptorGetInfoEXT* pDescriptorInfo, size_t dataSize, void* pDescriptor) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pDescriptorInfo ? 1 : 0);
    if (pDescriptorInfo) vfl_vk_pack_VkDescriptorGetInfoEXT(&w, pDescriptorInfo);
    vfl_vk_w_bytes(&w, &dataSize, (uint32_t)sizeof(dataSize));
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDescriptorEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindDescriptorBuffersEXT(VkCommandBuffer commandBuffer, uint32_t bufferCount, const VkDescriptorBufferBindingInfoEXT* pBindingInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &bufferCount, (uint32_t)sizeof(bufferCount));
    { uint32_t _n = (uint32_t)(bufferCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBindingInfos) vfl_vk_pack_VkDescriptorBufferBindingInfoEXT(&w, &pBindingInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindDescriptorBuffersEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDescriptorBufferOffsetsEXT(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t setCount, const uint32_t* pBufferIndices, const VkDeviceSize* pOffsets) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    vfl_vk_w_u64(&w, (uint64_t)layout);
    vfl_vk_w_bytes(&w, &firstSet, (uint32_t)sizeof(firstSet));
    vfl_vk_w_bytes(&w, &setCount, (uint32_t)sizeof(setCount));
    { uint32_t _n = (uint32_t)(setCount); vfl_vk_w_u32(&w, _n); if (_n && pBufferIndices) vfl_vk_w_bytes(&w, pBufferIndices, _n * (uint32_t)sizeof(*pBufferIndices)); }
    { uint32_t _n = (uint32_t)(setCount); vfl_vk_w_u32(&w, _n); if (_n && pOffsets) vfl_vk_w_bytes(&w, pOffsets, _n * (uint32_t)sizeof(*pOffsets)); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDescriptorBufferOffsetsEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindDescriptorBufferEmbeddedSamplersEXT(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &pipelineBindPoint, (uint32_t)sizeof(pipelineBindPoint));
    vfl_vk_w_u64(&w, (uint64_t)layout);
    vfl_vk_w_bytes(&w, &set, (uint32_t)sizeof(set));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindDescriptorBufferEmbeddedSamplersEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetBufferOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkBufferCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkBufferCaptureDescriptorDataInfoEXT(&w, pInfo);
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetBufferOpaqueCaptureDescriptorDataEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkGetImageOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkImageCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkImageCaptureDescriptorDataInfoEXT(&w, pInfo);
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageOpaqueCaptureDescriptorDataEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkGetImageViewOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkImageViewCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkImageViewCaptureDescriptorDataInfoEXT(&w, pInfo);
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageViewOpaqueCaptureDescriptorDataEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkGetSamplerOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkSamplerCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkSamplerCaptureDescriptorDataInfoEXT(&w, pInfo);
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetSamplerOpaqueCaptureDescriptorDataEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkAccelerationStructureCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkAccelerationStructureCaptureDescriptorDataInfoEXT(&w, pInfo);
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkSetDeviceMemoryPriorityEXT(VkDevice device, VkDeviceMemory memory, float priority) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)memory);
    vfl_vk_w_bytes(&w, &priority, (uint32_t)sizeof(priority));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkSetDeviceMemoryPriorityEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkWaitForPresent2KHR(VkDevice device, VkSwapchainKHR swapchain, const VkPresentWait2InfoKHR* pPresentWait2Info) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)swapchain);
    vfl_vk_w_u32(&w, pPresentWait2Info ? 1 : 0);
    if (pPresentWait2Info) vfl_vk_pack_VkPresentWait2InfoKHR(&w, pPresentWait2Info);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkWaitForPresent2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkWaitForPresentKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t presentId, uint64_t timeout) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)swapchain);
    vfl_vk_w_bytes(&w, &presentId, (uint32_t)sizeof(presentId));
    vfl_vk_w_bytes(&w, &timeout, (uint32_t)sizeof(timeout));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkWaitForPresentKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkCmdBeginRendering(VkCommandBuffer commandBuffer, const VkRenderingInfo* pRenderingInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pRenderingInfo ? 1 : 0);
    if (pRenderingInfo) vfl_vk_pack_VkRenderingInfo(&w, pRenderingInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginRendering, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndRendering(VkCommandBuffer commandBuffer) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndRendering, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndRendering2KHR(VkCommandBuffer commandBuffer, const VkRenderingEndInfoKHR* pRenderingEndInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pRenderingEndInfo ? 1 : 0);
    if (pRenderingEndInfo) vfl_vk_pack_VkRenderingEndInfoKHR(&w, pRenderingEndInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndRendering2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkGetImageSubresourceLayout2(VkDevice device, VkImage image, const VkImageSubresource2* pSubresource, VkSubresourceLayout2* pLayout) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)image);
    vfl_vk_w_u32(&w, pSubresource ? 1 : 0);
    if (pSubresource) vfl_vk_pack_VkImageSubresource2(&w, pSubresource);
    vfl_vk_w_u32(&w, pLayout ? 1 : 0);
    if (pLayout) vfl_vk_pack_VkSubresourceLayout2(&w, pLayout);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetImageSubresourceLayout2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pLayout) vfl_vk_unpack_VkSubresourceLayout2(&r, pLayout); }
    (void)_ret;
}
VkResult vkGetDeviceFaultReportsKHR(VkDevice device, uint64_t timeout, uint32_t* pFaultCounts, VkDeviceFaultInfoKHR* pFaultInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &timeout, (uint32_t)sizeof(timeout));
    { uint8_t _z[sizeof(*pFaultCounts)] = {0}; vfl_vk_w_bytes(&w, pFaultCounts ? (const void *)pFaultCounts : (const void *)_z, (uint32_t)sizeof(*pFaultCounts)); }
    { uint32_t _n = (uint32_t)((*pFaultCounts)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceFaultReportsKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pFaultCounts) vfl_vk_r_bytes(&r, pFaultCounts, (uint32_t)sizeof(*pFaultCounts));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pFaultInfo) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pFaultCounts)); ++_i) vfl_vk_unpack_VkDeviceFaultInfoKHR(&r, &pFaultInfo[_i]); }
    return (VkResult)_ret;
}
VkResult vkGetDeviceFaultDebugInfoKHR(VkDevice device, VkDeviceFaultDebugInfoKHR* pDebugInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pDebugInfo ? 1 : 0);
    if (pDebugInfo) vfl_vk_pack_VkDeviceFaultDebugInfoKHR(&w, pDebugInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceFaultDebugInfoKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pDebugInfo) vfl_vk_unpack_VkDeviceFaultDebugInfoKHR(&r, pDebugInfo); }
    return (VkResult)_ret;
}
VkResult vkReleaseSwapchainImagesKHR(VkDevice device, const VkReleaseSwapchainImagesInfoKHR* pReleaseInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pReleaseInfo ? 1 : 0);
    if (pReleaseInfo) vfl_vk_pack_VkReleaseSwapchainImagesInfoKHR(&w, pReleaseInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkReleaseSwapchainImagesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
void vkGetDeviceImageSubresourceLayout(VkDevice device, const VkDeviceImageSubresourceInfo* pInfo, VkSubresourceLayout2* pLayout) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDeviceImageSubresourceInfo(&w, pInfo);
    vfl_vk_w_u32(&w, pLayout ? 1 : 0);
    if (pLayout) vfl_vk_pack_VkSubresourceLayout2(&w, pLayout);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetDeviceImageSubresourceLayout, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    { uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && pLayout) vfl_vk_unpack_VkSubresourceLayout2(&r, pLayout); }
    (void)_ret;
}
VkResult vkMapMemory2(VkDevice device, const VkMemoryMapInfo* pMemoryMapInfo, void** ppData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pMemoryMapInfo ? 1 : 0);
    if (pMemoryMapInfo) vfl_vk_pack_VkMemoryMapInfo(&w, pMemoryMapInfo);
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkMapMemory2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkUnmapMemory2(VkDevice device, const VkMemoryUnmapInfo* pMemoryUnmapInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pMemoryUnmapInfo ? 1 : 0);
    if (pMemoryUnmapInfo) vfl_vk_pack_VkMemoryUnmapInfo(&w, pMemoryUnmapInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkUnmapMemory2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    return (VkResult)_ret;
}
VkResult vkCreateShadersEXT(VkDevice device, uint32_t createInfoCount, const VkShaderCreateInfoEXT* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkShaderEXT* pShaders) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_bytes(&w, &createInfoCount, (uint32_t)sizeof(createInfoCount));
    { uint32_t _n = (uint32_t)(createInfoCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pCreateInfos) vfl_vk_pack_VkShaderCreateInfoEXT(&w, &pCreateInfos[_i]); }
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint32_t _pShaders_n = (uint32_t)(createInfoCount);
    uint64_t _pShaders_ids[_pShaders_n ? _pShaders_n : 1];
    for (uint32_t _i = 0; _i < _pShaders_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkShaderEXT, 0, &_pShaders_ids[_i]);
    vfl_vk_w_u32(&w, _pShaders_n);
    for (uint32_t _i = 0; _i < _pShaders_n; ++_i) vfl_vk_w_u64(&w, _pShaders_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateShadersEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    for (uint32_t _i = 0; _i < _pShaders_n; ++_i) pShaders[_i] = (VkShaderEXT)_pShaders_ids[_i];
    return (VkResult)_ret;
}
void vkDestroyShaderEXT(VkDevice device, VkShaderEXT shader, const VkAllocationCallbacks* pAllocator) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)shader);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkDestroyShaderEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetShaderBinaryDataEXT(VkDevice device, VkShaderEXT shader, size_t* pDataSize, void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u64(&w, (uint64_t)shader);
    { uint8_t _z[sizeof(*pDataSize)] = {0}; vfl_vk_w_bytes(&w, pDataSize ? (const void *)pDataSize : (const void *)_z, (uint32_t)sizeof(*pDataSize)); }
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetShaderBinaryDataEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pDataSize) vfl_vk_r_bytes(&r, pDataSize, (uint32_t)sizeof(*pDataSize));
    return (VkResult)_ret;
}
void vkCmdBindShadersEXT(VkCommandBuffer commandBuffer, uint32_t stageCount, const VkShaderStageFlagBits* pStages, const VkShaderEXT* pShaders) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &stageCount, (uint32_t)sizeof(stageCount));
    { uint32_t _n = (uint32_t)(stageCount); vfl_vk_w_u32(&w, _n); if (_n && pStages) vfl_vk_w_bytes(&w, pStages, _n * (uint32_t)sizeof(*pStages)); }
    uint32_t _pShaders_n = (uint32_t)(stageCount);
    uint64_t _pShaders_ids[_pShaders_n ? _pShaders_n : 1];
    for (uint32_t _i = 0; _i < _pShaders_n; ++_i) vfl_vk_handle_alloc(VFL_VK_HT_VkShaderEXT, 0, &_pShaders_ids[_i]);
    vfl_vk_w_u32(&w, _pShaders_n);
    for (uint32_t _i = 0; _i < _pShaders_n; ++_i) vfl_vk_w_u64(&w, _pShaders_ids[_i]);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindShadersEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeMatrixPropertiesKHR* pProperties) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)physicalDevice);
    { uint8_t _z[sizeof(*pPropertyCount)] = {0}; vfl_vk_w_bytes(&w, pPropertyCount ? (const void *)pPropertyCount : (const void *)_z, (uint32_t)sizeof(*pPropertyCount)); }
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(&w, _n); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    if (pPropertyCount) vfl_vk_r_bytes(&r, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n; vfl_vk_r_u32(&r, &_n); if (pProperties) for (uint32_t _i = 0; _i < _n && _i < (uint32_t)((*pPropertyCount)); ++_i) vfl_vk_unpack_VkCooperativeMatrixPropertiesKHR(&r, &pProperties[_i]); }
    return (VkResult)_ret;
}
void vkCmdBindDescriptorSets2(VkCommandBuffer commandBuffer, const VkBindDescriptorSetsInfo* pBindDescriptorSetsInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pBindDescriptorSetsInfo ? 1 : 0);
    if (pBindDescriptorSetsInfo) vfl_vk_pack_VkBindDescriptorSetsInfo(&w, pBindDescriptorSetsInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindDescriptorSets2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdPushConstants2(VkCommandBuffer commandBuffer, const VkPushConstantsInfo* pPushConstantsInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pPushConstantsInfo ? 1 : 0);
    if (pPushConstantsInfo) vfl_vk_pack_VkPushConstantsInfo(&w, pPushConstantsInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdPushConstants2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdPushDescriptorSet2(VkCommandBuffer commandBuffer, const VkPushDescriptorSetInfo* pPushDescriptorSetInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pPushDescriptorSetInfo ? 1 : 0);
    if (pPushDescriptorSetInfo) vfl_vk_pack_VkPushDescriptorSetInfo(&w, pPushDescriptorSetInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdPushDescriptorSet2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdPushDescriptorSetWithTemplate2(VkCommandBuffer commandBuffer, const VkPushDescriptorSetWithTemplateInfo* pPushDescriptorSetWithTemplateInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pPushDescriptorSetWithTemplateInfo ? 1 : 0);
    if (pPushDescriptorSetWithTemplateInfo) vfl_vk_pack_VkPushDescriptorSetWithTemplateInfo(&w, pPushDescriptorSetWithTemplateInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdPushDescriptorSetWithTemplate2, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDescriptorBufferOffsets2EXT(VkCommandBuffer commandBuffer, const VkSetDescriptorBufferOffsetsInfoEXT* pSetDescriptorBufferOffsetsInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pSetDescriptorBufferOffsetsInfo ? 1 : 0);
    if (pSetDescriptorBufferOffsetsInfo) vfl_vk_pack_VkSetDescriptorBufferOffsetsInfoEXT(&w, pSetDescriptorBufferOffsetsInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDescriptorBufferOffsets2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindDescriptorBufferEmbeddedSamplers2EXT(VkCommandBuffer commandBuffer, const VkBindDescriptorBufferEmbeddedSamplersInfoEXT* pBindDescriptorBufferEmbeddedSamplersInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pBindDescriptorBufferEmbeddedSamplersInfo ? 1 : 0);
    if (pBindDescriptorBufferEmbeddedSamplersInfo) vfl_vk_pack_VkBindDescriptorBufferEmbeddedSamplersInfoEXT(&w, pBindDescriptorBufferEmbeddedSamplersInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetRenderingAttachmentLocations(VkCommandBuffer commandBuffer, const VkRenderingAttachmentLocationInfo* pLocationInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pLocationInfo ? 1 : 0);
    if (pLocationInfo) vfl_vk_pack_VkRenderingAttachmentLocationInfo(&w, pLocationInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetRenderingAttachmentLocations, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetRenderingInputAttachmentIndices(VkCommandBuffer commandBuffer, const VkRenderingInputAttachmentIndexInfo* pInputAttachmentIndexInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInputAttachmentIndexInfo ? 1 : 0);
    if (pInputAttachmentIndexInfo) vfl_vk_pack_VkRenderingInputAttachmentIndexInfo(&w, pInputAttachmentIndexInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetRenderingInputAttachmentIndices, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdSetDepthClampRangeEXT(VkCommandBuffer commandBuffer, VkDepthClampModeEXT depthClampMode, const VkDepthClampRangeEXT* pDepthClampRange) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &depthClampMode, (uint32_t)sizeof(depthClampMode));
    vfl_vk_w_u32(&w, pDepthClampRange ? 1 : 0);
    if (pDepthClampRange) vfl_vk_pack_VkDepthClampRangeEXT(&w, pDepthClampRange);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdSetDepthClampRangeEXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryInfoKHR* pCopyMemoryInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyMemoryInfo ? 1 : 0);
    if (pCopyMemoryInfo) vfl_vk_pack_VkCopyDeviceMemoryInfoKHR(&w, pCopyMemoryInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyMemoryKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyMemoryToImageKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryImageInfoKHR* pCopyMemoryInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyMemoryInfo ? 1 : 0);
    if (pCopyMemoryInfo) vfl_vk_pack_VkCopyDeviceMemoryImageInfoKHR(&w, pCopyMemoryInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyMemoryToImageKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyImageToMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryImageInfoKHR* pCopyMemoryInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pCopyMemoryInfo ? 1 : 0);
    if (pCopyMemoryInfo) vfl_vk_pack_VkCopyDeviceMemoryImageInfoKHR(&w, pCopyMemoryInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyImageToMemoryKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdUpdateMemoryKHR(VkCommandBuffer commandBuffer, const VkDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, VkDeviceSize dataSize, const void* pData) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pDstRange ? 1 : 0);
    if (pDstRange) vfl_vk_pack_VkDeviceAddressRangeKHR(&w, pDstRange);
    vfl_vk_w_bytes(&w, &dstFlags, (uint32_t)sizeof(dstFlags));
    vfl_vk_w_bytes(&w, &dataSize, (uint32_t)sizeof(dataSize));
    vfl_vk_w_u32(&w, 0);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdUpdateMemoryKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdFillMemoryKHR(VkCommandBuffer commandBuffer, const VkDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, uint32_t data) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pDstRange ? 1 : 0);
    if (pDstRange) vfl_vk_pack_VkDeviceAddressRangeKHR(&w, pDstRange);
    vfl_vk_w_bytes(&w, &dstFlags, (uint32_t)sizeof(dstFlags));
    vfl_vk_w_bytes(&w, &data, (uint32_t)sizeof(data));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdFillMemoryKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdCopyQueryPoolResultsToMemoryKHR(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, const VkStridedDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, VkQueryResultFlags queryResultFlags) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u64(&w, (uint64_t)queryPool);
    vfl_vk_w_bytes(&w, &firstQuery, (uint32_t)sizeof(firstQuery));
    vfl_vk_w_bytes(&w, &queryCount, (uint32_t)sizeof(queryCount));
    vfl_vk_w_u32(&w, pDstRange ? 1 : 0);
    if (pDstRange) vfl_vk_pack_VkStridedDeviceAddressRangeKHR(&w, pDstRange);
    vfl_vk_w_bytes(&w, &dstFlags, (uint32_t)sizeof(dstFlags));
    vfl_vk_w_bytes(&w, &queryResultFlags, (uint32_t)sizeof(queryResultFlags));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdCopyQueryPoolResultsToMemoryKHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginConditionalRendering2EXT(VkCommandBuffer commandBuffer, const VkConditionalRenderingBeginInfo2EXT* pConditionalRenderingBegin) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pConditionalRenderingBegin ? 1 : 0);
    if (pConditionalRenderingBegin) vfl_vk_pack_VkConditionalRenderingBeginInfo2EXT(&w, pConditionalRenderingBegin);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginConditionalRendering2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindTransformFeedbackBuffers2EXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBindTransformFeedbackBuffer2InfoEXT* pBindingInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstBinding, (uint32_t)sizeof(firstBinding));
    vfl_vk_w_bytes(&w, &bindingCount, (uint32_t)sizeof(bindingCount));
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBindingInfos) vfl_vk_pack_VkBindTransformFeedbackBuffer2InfoEXT(&w, &pBindingInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindTransformFeedbackBuffers2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBeginTransformFeedback2EXT(VkCommandBuffer commandBuffer, uint32_t firstCounterRange, uint32_t counterRangeCount, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstCounterRange, (uint32_t)sizeof(firstCounterRange));
    vfl_vk_w_bytes(&w, &counterRangeCount, (uint32_t)sizeof(counterRangeCount));
    { uint32_t _n = (uint32_t)(counterRangeCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pCounterInfos) vfl_vk_pack_VkBindTransformFeedbackBuffer2InfoEXT(&w, &pCounterInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBeginTransformFeedback2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdEndTransformFeedback2EXT(VkCommandBuffer commandBuffer, uint32_t firstCounterRange, uint32_t counterRangeCount, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstCounterRange, (uint32_t)sizeof(firstCounterRange));
    vfl_vk_w_bytes(&w, &counterRangeCount, (uint32_t)sizeof(counterRangeCount));
    { uint32_t _n = (uint32_t)(counterRangeCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pCounterInfos) vfl_vk_pack_VkBindTransformFeedbackBuffer2InfoEXT(&w, &pCounterInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdEndTransformFeedback2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndirectByteCount2EXT(VkCommandBuffer commandBuffer, uint32_t instanceCount, uint32_t firstInstance, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfo, uint32_t counterOffset, uint32_t vertexStride) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &instanceCount, (uint32_t)sizeof(instanceCount));
    vfl_vk_w_bytes(&w, &firstInstance, (uint32_t)sizeof(firstInstance));
    vfl_vk_w_u32(&w, pCounterInfo ? 1 : 0);
    if (pCounterInfo) vfl_vk_pack_VkBindTransformFeedbackBuffer2InfoEXT(&w, pCounterInfo);
    vfl_vk_w_bytes(&w, &counterOffset, (uint32_t)sizeof(counterOffset));
    vfl_vk_w_bytes(&w, &vertexStride, (uint32_t)sizeof(vertexStride));
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndirectByteCount2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdWriteMarkerToMemoryAMD(VkCommandBuffer commandBuffer, const VkMemoryMarkerInfoAMD* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkMemoryMarkerInfoAMD(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdWriteMarkerToMemoryAMD, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindIndexBuffer3KHR(VkCommandBuffer commandBuffer, const VkBindIndexBuffer3InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkBindIndexBuffer3InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindIndexBuffer3KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdBindVertexBuffers3KHR(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBindVertexBuffer3InfoKHR* pBindingInfos) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_bytes(&w, &firstBinding, (uint32_t)sizeof(firstBinding));
    vfl_vk_w_bytes(&w, &bindingCount, (uint32_t)sizeof(bindingCount));
    { uint32_t _n = (uint32_t)(bindingCount); vfl_vk_w_u32(&w, _n); for (uint32_t _i = 0; _i < _n; ++_i) if (pBindingInfos) vfl_vk_pack_VkBindVertexBuffer3InfoKHR(&w, &pBindingInfos[_i]); }
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdBindVertexBuffers3KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndirect2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDrawIndirect2InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndirect2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndexedIndirect2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDrawIndirect2InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndexedIndirect2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndirectCount2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDrawIndirectCount2InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndirectCount2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawIndexedIndirectCount2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDrawIndirectCount2InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawIndexedIndirectCount2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawMeshTasksIndirect2EXT(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDrawIndirect2InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawMeshTasksIndirect2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDrawMeshTasksIndirectCount2EXT(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDrawIndirectCount2InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDrawMeshTasksIndirectCount2EXT, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
void vkCmdDispatchIndirect2KHR(VkCommandBuffer commandBuffer, const VkDispatchIndirect2InfoKHR* pInfo) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)commandBuffer);
    vfl_vk_w_u32(&w, pInfo ? 1 : 0);
    if (pInfo) vfl_vk_pack_VkDispatchIndirect2InfoKHR(&w, pInfo);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCmdDispatchIndirect2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (void)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    (void)_ret;
}
VkResult vkCreateAccelerationStructure2KHR(VkDevice device, const VkAccelerationStructureCreateInfo2KHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkAccelerationStructureKHR* pAccelerationStructure) {
    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };
    vfl_vk_w_u64(&w, (uint64_t)device);
    vfl_vk_w_u32(&w, pCreateInfo ? 1 : 0);
    if (pCreateInfo) vfl_vk_pack_VkAccelerationStructureCreateInfo2KHR(&w, pCreateInfo);
    vfl_vk_w_u32(&w, pAllocator ? 1 : 0);
    if (pAllocator) vfl_vk_pack_VkAllocationCallbacks(&w, pAllocator);
    uint64_t _pAccelerationStructure_id = 0; vfl_vk_handle_alloc(VFL_VK_HT_VkAccelerationStructureKHR, 0, &_pAccelerationStructure_id);
    vfl_vk_w_u64(&w, _pAccelerationStructure_id);
    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);
    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_vkCreateAccelerationStructure2KHR, _buf, w.off, _res, &_rlen);
    if (_st != 0) return (VkResult)_st;
    VflVkReader r = { _res, 0, _rlen };
    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);
    *pAccelerationStructure = (VkAccelerationStructureKHR)_pAccelerationStructure_id;
    return (VkResult)_ret;
}
typedef struct { const char *name; void *fn; } VFLVkGenEntry;
const VFLVkGenEntry g_vk_gen_entries[] = {
    { "vkGetPhysicalDeviceProperties", (void *)vkGetPhysicalDeviceProperties },
    { "vkGetPhysicalDeviceQueueFamilyProperties", (void *)vkGetPhysicalDeviceQueueFamilyProperties },
    { "vkGetPhysicalDeviceMemoryProperties", (void *)vkGetPhysicalDeviceMemoryProperties },
    { "vkGetPhysicalDeviceFeatures", (void *)vkGetPhysicalDeviceFeatures },
    { "vkGetPhysicalDeviceFormatProperties", (void *)vkGetPhysicalDeviceFormatProperties },
    { "vkGetPhysicalDeviceImageFormatProperties", (void *)vkGetPhysicalDeviceImageFormatProperties },
    { "vkEnumerateDeviceLayerProperties", (void *)vkEnumerateDeviceLayerProperties },
    { "vkFlushMappedMemoryRanges", (void *)vkFlushMappedMemoryRanges },
    { "vkInvalidateMappedMemoryRanges", (void *)vkInvalidateMappedMemoryRanges },
    { "vkGetDeviceMemoryCommitment", (void *)vkGetDeviceMemoryCommitment },
    { "vkGetBufferMemoryRequirements", (void *)vkGetBufferMemoryRequirements },
    { "vkBindBufferMemory", (void *)vkBindBufferMemory },
    { "vkGetImageSparseMemoryRequirements", (void *)vkGetImageSparseMemoryRequirements },
    { "vkGetPhysicalDeviceSparseImageFormatProperties", (void *)vkGetPhysicalDeviceSparseImageFormatProperties },
    { "vkQueueBindSparse", (void *)vkQueueBindSparse },
    { "vkGetFenceStatus", (void *)vkGetFenceStatus },
    { "vkCreateSemaphore", (void *)vkCreateSemaphore },
    { "vkDestroySemaphore", (void *)vkDestroySemaphore },
    { "vkCreateEvent", (void *)vkCreateEvent },
    { "vkDestroyEvent", (void *)vkDestroyEvent },
    { "vkGetEventStatus", (void *)vkGetEventStatus },
    { "vkSetEvent", (void *)vkSetEvent },
    { "vkResetEvent", (void *)vkResetEvent },
    { "vkCreateQueryPool", (void *)vkCreateQueryPool },
    { "vkDestroyQueryPool", (void *)vkDestroyQueryPool },
    { "vkGetQueryPoolResults", (void *)vkGetQueryPoolResults },
    { "vkResetQueryPool", (void *)vkResetQueryPool },
    { "vkCreateBuffer", (void *)vkCreateBuffer },
    { "vkDestroyBuffer", (void *)vkDestroyBuffer },
    { "vkCreateBufferView", (void *)vkCreateBufferView },
    { "vkDestroyBufferView", (void *)vkDestroyBufferView },
    { "vkGetImageSubresourceLayout", (void *)vkGetImageSubresourceLayout },
    { "vkCreateImageView", (void *)vkCreateImageView },
    { "vkDestroyImageView", (void *)vkDestroyImageView },
    { "vkCreateShaderModule", (void *)vkCreateShaderModule },
    { "vkDestroyShaderModule", (void *)vkDestroyShaderModule },
    { "vkCreatePipelineCache", (void *)vkCreatePipelineCache },
    { "vkDestroyPipelineCache", (void *)vkDestroyPipelineCache },
    { "vkGetPipelineCacheData", (void *)vkGetPipelineCacheData },
    { "vkMergePipelineCaches", (void *)vkMergePipelineCaches },
    { "vkCreatePipelineBinariesKHR", (void *)vkCreatePipelineBinariesKHR },
    { "vkDestroyPipelineBinaryKHR", (void *)vkDestroyPipelineBinaryKHR },
    { "vkGetPipelineKeyKHR", (void *)vkGetPipelineKeyKHR },
    { "vkGetPipelineBinaryDataKHR", (void *)vkGetPipelineBinaryDataKHR },
    { "vkReleaseCapturedPipelineDataKHR", (void *)vkReleaseCapturedPipelineDataKHR },
    { "vkCreateGraphicsPipelines", (void *)vkCreateGraphicsPipelines },
    { "vkCreateComputePipelines", (void *)vkCreateComputePipelines },
    { "vkDestroyPipeline", (void *)vkDestroyPipeline },
    { "vkCreatePipelineLayout", (void *)vkCreatePipelineLayout },
    { "vkDestroyPipelineLayout", (void *)vkDestroyPipelineLayout },
    { "vkCreateSampler", (void *)vkCreateSampler },
    { "vkDestroySampler", (void *)vkDestroySampler },
    { "vkCreateDescriptorSetLayout", (void *)vkCreateDescriptorSetLayout },
    { "vkDestroyDescriptorSetLayout", (void *)vkDestroyDescriptorSetLayout },
    { "vkCreateDescriptorPool", (void *)vkCreateDescriptorPool },
    { "vkDestroyDescriptorPool", (void *)vkDestroyDescriptorPool },
    { "vkResetDescriptorPool", (void *)vkResetDescriptorPool },
    { "vkAllocateDescriptorSets", (void *)vkAllocateDescriptorSets },
    { "vkFreeDescriptorSets", (void *)vkFreeDescriptorSets },
    { "vkUpdateDescriptorSets", (void *)vkUpdateDescriptorSets },
    { "vkCreateFramebuffer", (void *)vkCreateFramebuffer },
    { "vkDestroyFramebuffer", (void *)vkDestroyFramebuffer },
    { "vkCreateRenderPass", (void *)vkCreateRenderPass },
    { "vkDestroyRenderPass", (void *)vkDestroyRenderPass },
    { "vkGetRenderAreaGranularity", (void *)vkGetRenderAreaGranularity },
    { "vkGetRenderingAreaGranularity", (void *)vkGetRenderingAreaGranularity },
    { "vkCreateCommandPool", (void *)vkCreateCommandPool },
    { "vkResetCommandPool", (void *)vkResetCommandPool },
    { "vkResetCommandBuffer", (void *)vkResetCommandBuffer },
    { "vkCmdBindPipeline", (void *)vkCmdBindPipeline },
    { "vkCmdSetAttachmentFeedbackLoopEnableEXT", (void *)vkCmdSetAttachmentFeedbackLoopEnableEXT },
    { "vkCmdSetViewport", (void *)vkCmdSetViewport },
    { "vkCmdSetScissor", (void *)vkCmdSetScissor },
    { "vkCmdSetLineWidth", (void *)vkCmdSetLineWidth },
    { "vkCmdSetDepthBias", (void *)vkCmdSetDepthBias },
    { "vkCmdSetBlendConstants", (void *)vkCmdSetBlendConstants },
    { "vkCmdSetDepthBounds", (void *)vkCmdSetDepthBounds },
    { "vkCmdSetStencilCompareMask", (void *)vkCmdSetStencilCompareMask },
    { "vkCmdSetStencilWriteMask", (void *)vkCmdSetStencilWriteMask },
    { "vkCmdSetStencilReference", (void *)vkCmdSetStencilReference },
    { "vkCmdBindDescriptorSets", (void *)vkCmdBindDescriptorSets },
    { "vkCmdBindIndexBuffer", (void *)vkCmdBindIndexBuffer },
    { "vkCmdBindVertexBuffers", (void *)vkCmdBindVertexBuffers },
    { "vkCmdDraw", (void *)vkCmdDraw },
    { "vkCmdDrawIndexed", (void *)vkCmdDrawIndexed },
    { "vkCmdDrawMultiEXT", (void *)vkCmdDrawMultiEXT },
    { "vkCmdDrawMultiIndexedEXT", (void *)vkCmdDrawMultiIndexedEXT },
    { "vkCmdDrawIndirect", (void *)vkCmdDrawIndirect },
    { "vkCmdDrawIndexedIndirect", (void *)vkCmdDrawIndexedIndirect },
    { "vkCmdDispatch", (void *)vkCmdDispatch },
    { "vkCmdDispatchIndirect", (void *)vkCmdDispatchIndirect },
    { "vkCmdCopyBuffer", (void *)vkCmdCopyBuffer },
    { "vkCmdCopyImage", (void *)vkCmdCopyImage },
    { "vkCmdBlitImage", (void *)vkCmdBlitImage },
    { "vkCmdCopyBufferToImage", (void *)vkCmdCopyBufferToImage },
    { "vkCmdCopyImageToBuffer", (void *)vkCmdCopyImageToBuffer },
    { "vkCmdCopyMemoryIndirectKHR", (void *)vkCmdCopyMemoryIndirectKHR },
    { "vkCmdCopyMemoryToImageIndirectKHR", (void *)vkCmdCopyMemoryToImageIndirectKHR },
    { "vkCmdUpdateBuffer", (void *)vkCmdUpdateBuffer },
    { "vkCmdFillBuffer", (void *)vkCmdFillBuffer },
    { "vkCmdClearDepthStencilImage", (void *)vkCmdClearDepthStencilImage },
    { "vkCmdClearAttachments", (void *)vkCmdClearAttachments },
    { "vkCmdResolveImage", (void *)vkCmdResolveImage },
    { "vkCmdSetEvent", (void *)vkCmdSetEvent },
    { "vkCmdResetEvent", (void *)vkCmdResetEvent },
    { "vkCmdWaitEvents", (void *)vkCmdWaitEvents },
    { "vkCmdBeginQuery", (void *)vkCmdBeginQuery },
    { "vkCmdEndQuery", (void *)vkCmdEndQuery },
    { "vkCmdBeginConditionalRenderingEXT", (void *)vkCmdBeginConditionalRenderingEXT },
    { "vkCmdEndConditionalRenderingEXT", (void *)vkCmdEndConditionalRenderingEXT },
    { "vkCmdResetQueryPool", (void *)vkCmdResetQueryPool },
    { "vkCmdWriteTimestamp", (void *)vkCmdWriteTimestamp },
    { "vkCmdCopyQueryPoolResults", (void *)vkCmdCopyQueryPoolResults },
    { "vkCmdPushConstants", (void *)vkCmdPushConstants },
    { "vkCmdBeginRenderPass", (void *)vkCmdBeginRenderPass },
    { "vkCmdNextSubpass", (void *)vkCmdNextSubpass },
    { "vkCmdEndRenderPass", (void *)vkCmdEndRenderPass },
    { "vkCmdExecuteCommands", (void *)vkCmdExecuteCommands },
    { "vkGetPhysicalDeviceDisplayPropertiesKHR", (void *)vkGetPhysicalDeviceDisplayPropertiesKHR },
    { "vkGetPhysicalDeviceDisplayPlanePropertiesKHR", (void *)vkGetPhysicalDeviceDisplayPlanePropertiesKHR },
    { "vkGetDisplayPlaneSupportedDisplaysKHR", (void *)vkGetDisplayPlaneSupportedDisplaysKHR },
    { "vkGetDisplayModePropertiesKHR", (void *)vkGetDisplayModePropertiesKHR },
    { "vkCreateDisplayModeKHR", (void *)vkCreateDisplayModeKHR },
    { "vkGetDisplayPlaneCapabilitiesKHR", (void *)vkGetDisplayPlaneCapabilitiesKHR },
    { "vkCreateDisplayPlaneSurfaceKHR", (void *)vkCreateDisplayPlaneSurfaceKHR },
    { "vkCreateSharedSwapchainsKHR", (void *)vkCreateSharedSwapchainsKHR },
    { "vkDestroySurfaceKHR", (void *)vkDestroySurfaceKHR },
    { "vkGetPhysicalDeviceSurfaceSupportKHR", (void *)vkGetPhysicalDeviceSurfaceSupportKHR },
    { "vkGetPhysicalDeviceSurfaceCapabilitiesKHR", (void *)vkGetPhysicalDeviceSurfaceCapabilitiesKHR },
    { "vkGetPhysicalDeviceSurfaceFormatsKHR", (void *)vkGetPhysicalDeviceSurfaceFormatsKHR },
    { "vkGetPhysicalDeviceSurfacePresentModesKHR", (void *)vkGetPhysicalDeviceSurfacePresentModesKHR },
    { "vkCreateSwapchainKHR", (void *)vkCreateSwapchainKHR },
    { "vkDestroySwapchainKHR", (void *)vkDestroySwapchainKHR },
    { "vkGetSwapchainImagesKHR", (void *)vkGetSwapchainImagesKHR },
    { "vkAcquireNextImageKHR", (void *)vkAcquireNextImageKHR },
    { "vkQueuePresentKHR", (void *)vkQueuePresentKHR },
    { "vkGetPhysicalDeviceWin32PresentationSupportKHR", (void *)vkGetPhysicalDeviceWin32PresentationSupportKHR },
    { "vkGetPhysicalDeviceFeatures2", (void *)vkGetPhysicalDeviceFeatures2 },
    { "vkGetPhysicalDeviceProperties2", (void *)vkGetPhysicalDeviceProperties2 },
    { "vkGetPhysicalDeviceFormatProperties2", (void *)vkGetPhysicalDeviceFormatProperties2 },
    { "vkGetPhysicalDeviceImageFormatProperties2", (void *)vkGetPhysicalDeviceImageFormatProperties2 },
    { "vkGetPhysicalDeviceQueueFamilyProperties2", (void *)vkGetPhysicalDeviceQueueFamilyProperties2 },
    { "vkGetPhysicalDeviceMemoryProperties2", (void *)vkGetPhysicalDeviceMemoryProperties2 },
    { "vkGetPhysicalDeviceSparseImageFormatProperties2", (void *)vkGetPhysicalDeviceSparseImageFormatProperties2 },
    { "vkCmdPushDescriptorSet", (void *)vkCmdPushDescriptorSet },
    { "vkTrimCommandPool", (void *)vkTrimCommandPool },
    { "vkGetPhysicalDeviceExternalBufferProperties", (void *)vkGetPhysicalDeviceExternalBufferProperties },
    { "vkGetMemoryFdKHR", (void *)vkGetMemoryFdKHR },
    { "vkGetMemoryFdPropertiesKHR", (void *)vkGetMemoryFdPropertiesKHR },
    { "vkGetPhysicalDeviceExternalSemaphoreProperties", (void *)vkGetPhysicalDeviceExternalSemaphoreProperties },
    { "vkGetSemaphoreFdKHR", (void *)vkGetSemaphoreFdKHR },
    { "vkImportSemaphoreFdKHR", (void *)vkImportSemaphoreFdKHR },
    { "vkGetPhysicalDeviceExternalFenceProperties", (void *)vkGetPhysicalDeviceExternalFenceProperties },
    { "vkGetFenceFdKHR", (void *)vkGetFenceFdKHR },
    { "vkImportFenceFdKHR", (void *)vkImportFenceFdKHR },
    { "vkEnumeratePhysicalDeviceGroups", (void *)vkEnumeratePhysicalDeviceGroups },
    { "vkGetDeviceGroupPeerMemoryFeatures", (void *)vkGetDeviceGroupPeerMemoryFeatures },
    { "vkBindBufferMemory2", (void *)vkBindBufferMemory2 },
    { "vkBindImageMemory2", (void *)vkBindImageMemory2 },
    { "vkCmdSetDeviceMask", (void *)vkCmdSetDeviceMask },
    { "vkGetDeviceGroupPresentCapabilitiesKHR", (void *)vkGetDeviceGroupPresentCapabilitiesKHR },
    { "vkGetDeviceGroupSurfacePresentModesKHR", (void *)vkGetDeviceGroupSurfacePresentModesKHR },
    { "vkAcquireNextImage2KHR", (void *)vkAcquireNextImage2KHR },
    { "vkCmdDispatchBase", (void *)vkCmdDispatchBase },
    { "vkGetPhysicalDevicePresentRectanglesKHR", (void *)vkGetPhysicalDevicePresentRectanglesKHR },
    { "vkCreateDescriptorUpdateTemplate", (void *)vkCreateDescriptorUpdateTemplate },
    { "vkDestroyDescriptorUpdateTemplate", (void *)vkDestroyDescriptorUpdateTemplate },
    { "vkUpdateDescriptorSetWithTemplate", (void *)vkUpdateDescriptorSetWithTemplate },
    { "vkCmdPushDescriptorSetWithTemplate", (void *)vkCmdPushDescriptorSetWithTemplate },
    { "vkGetSwapchainStatusKHR", (void *)vkGetSwapchainStatusKHR },
    { "vkCmdSetSampleLocationsEXT", (void *)vkCmdSetSampleLocationsEXT },
    { "vkGetPhysicalDeviceMultisamplePropertiesEXT", (void *)vkGetPhysicalDeviceMultisamplePropertiesEXT },
    { "vkGetPhysicalDeviceSurfaceCapabilities2KHR", (void *)vkGetPhysicalDeviceSurfaceCapabilities2KHR },
    { "vkGetPhysicalDeviceSurfaceFormats2KHR", (void *)vkGetPhysicalDeviceSurfaceFormats2KHR },
    { "vkGetPhysicalDeviceDisplayProperties2KHR", (void *)vkGetPhysicalDeviceDisplayProperties2KHR },
    { "vkGetPhysicalDeviceDisplayPlaneProperties2KHR", (void *)vkGetPhysicalDeviceDisplayPlaneProperties2KHR },
    { "vkGetDisplayModeProperties2KHR", (void *)vkGetDisplayModeProperties2KHR },
    { "vkGetDisplayPlaneCapabilities2KHR", (void *)vkGetDisplayPlaneCapabilities2KHR },
    { "vkGetBufferMemoryRequirements2", (void *)vkGetBufferMemoryRequirements2 },
    { "vkGetImageMemoryRequirements2", (void *)vkGetImageMemoryRequirements2 },
    { "vkGetImageSparseMemoryRequirements2", (void *)vkGetImageSparseMemoryRequirements2 },
    { "vkGetDeviceBufferMemoryRequirements", (void *)vkGetDeviceBufferMemoryRequirements },
    { "vkGetDeviceImageMemoryRequirements", (void *)vkGetDeviceImageMemoryRequirements },
    { "vkGetDeviceImageSparseMemoryRequirements", (void *)vkGetDeviceImageSparseMemoryRequirements },
    { "vkCreateSamplerYcbcrConversion", (void *)vkCreateSamplerYcbcrConversion },
    { "vkDestroySamplerYcbcrConversion", (void *)vkDestroySamplerYcbcrConversion },
    { "vkGetDeviceQueue2", (void *)vkGetDeviceQueue2 },
    { "vkGetDescriptorSetLayoutSupport", (void *)vkGetDescriptorSetLayoutSupport },
    { "vkGetPhysicalDeviceCalibrateableTimeDomainsKHR", (void *)vkGetPhysicalDeviceCalibrateableTimeDomainsKHR },
    { "vkGetCalibratedTimestampsKHR", (void *)vkGetCalibratedTimestampsKHR },
    { "vkGetMemoryHostPointerPropertiesEXT", (void *)vkGetMemoryHostPointerPropertiesEXT },
    { "vkCreateRenderPass2", (void *)vkCreateRenderPass2 },
    { "vkCmdBeginRenderPass2", (void *)vkCmdBeginRenderPass2 },
    { "vkCmdNextSubpass2", (void *)vkCmdNextSubpass2 },
    { "vkCmdEndRenderPass2", (void *)vkCmdEndRenderPass2 },
    { "vkGetSemaphoreCounterValue", (void *)vkGetSemaphoreCounterValue },
    { "vkWaitSemaphores", (void *)vkWaitSemaphores },
    { "vkSignalSemaphore", (void *)vkSignalSemaphore },
    { "vkCmdDrawIndirectCount", (void *)vkCmdDrawIndirectCount },
    { "vkCmdDrawIndexedIndirectCount", (void *)vkCmdDrawIndexedIndirectCount },
    { "vkCmdBindTransformFeedbackBuffersEXT", (void *)vkCmdBindTransformFeedbackBuffersEXT },
    { "vkCmdBeginTransformFeedbackEXT", (void *)vkCmdBeginTransformFeedbackEXT },
    { "vkCmdEndTransformFeedbackEXT", (void *)vkCmdEndTransformFeedbackEXT },
    { "vkCmdBeginQueryIndexedEXT", (void *)vkCmdBeginQueryIndexedEXT },
    { "vkCmdEndQueryIndexedEXT", (void *)vkCmdEndQueryIndexedEXT },
    { "vkCmdDrawIndirectByteCountEXT", (void *)vkCmdDrawIndirectByteCountEXT },
    { "vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR", (void *)vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR },
    { "vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR", (void *)vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR },
    { "vkAcquireProfilingLockKHR", (void *)vkAcquireProfilingLockKHR },
    { "vkReleaseProfilingLockKHR", (void *)vkReleaseProfilingLockKHR },
    { "vkGetImageDrmFormatModifierPropertiesEXT", (void *)vkGetImageDrmFormatModifierPropertiesEXT },
    { "vkGetBufferOpaqueCaptureAddress", (void *)vkGetBufferOpaqueCaptureAddress },
    { "vkGetBufferDeviceAddress", (void *)vkGetBufferDeviceAddress },
    { "vkGetDeviceMemoryOpaqueCaptureAddress", (void *)vkGetDeviceMemoryOpaqueCaptureAddress },
    { "vkGetPipelineExecutablePropertiesKHR", (void *)vkGetPipelineExecutablePropertiesKHR },
    { "vkGetPipelineExecutableStatisticsKHR", (void *)vkGetPipelineExecutableStatisticsKHR },
    { "vkGetPipelineExecutableInternalRepresentationsKHR", (void *)vkGetPipelineExecutableInternalRepresentationsKHR },
    { "vkCmdSetLineStipple", (void *)vkCmdSetLineStipple },
    { "vkGetPhysicalDeviceToolProperties", (void *)vkGetPhysicalDeviceToolProperties },
    { "vkCreateDeferredOperationKHR", (void *)vkCreateDeferredOperationKHR },
    { "vkDestroyDeferredOperationKHR", (void *)vkDestroyDeferredOperationKHR },
    { "vkGetDeferredOperationMaxConcurrencyKHR", (void *)vkGetDeferredOperationMaxConcurrencyKHR },
    { "vkGetDeferredOperationResultKHR", (void *)vkGetDeferredOperationResultKHR },
    { "vkDeferredOperationJoinKHR", (void *)vkDeferredOperationJoinKHR },
    { "vkCmdSetCullMode", (void *)vkCmdSetCullMode },
    { "vkCmdSetFrontFace", (void *)vkCmdSetFrontFace },
    { "vkCmdSetPrimitiveTopology", (void *)vkCmdSetPrimitiveTopology },
    { "vkCmdSetViewportWithCount", (void *)vkCmdSetViewportWithCount },
    { "vkCmdSetScissorWithCount", (void *)vkCmdSetScissorWithCount },
    { "vkCmdBindIndexBuffer2", (void *)vkCmdBindIndexBuffer2 },
    { "vkCmdBindVertexBuffers2", (void *)vkCmdBindVertexBuffers2 },
    { "vkCmdSetDepthTestEnable", (void *)vkCmdSetDepthTestEnable },
    { "vkCmdSetDepthWriteEnable", (void *)vkCmdSetDepthWriteEnable },
    { "vkCmdSetDepthCompareOp", (void *)vkCmdSetDepthCompareOp },
    { "vkCmdSetDepthBoundsTestEnable", (void *)vkCmdSetDepthBoundsTestEnable },
    { "vkCmdSetStencilTestEnable", (void *)vkCmdSetStencilTestEnable },
    { "vkCmdSetStencilOp", (void *)vkCmdSetStencilOp },
    { "vkCmdSetPatchControlPointsEXT", (void *)vkCmdSetPatchControlPointsEXT },
    { "vkCmdSetRasterizerDiscardEnable", (void *)vkCmdSetRasterizerDiscardEnable },
    { "vkCmdSetDepthBiasEnable", (void *)vkCmdSetDepthBiasEnable },
    { "vkCmdSetLogicOpEXT", (void *)vkCmdSetLogicOpEXT },
    { "vkCmdSetPrimitiveRestartEnable", (void *)vkCmdSetPrimitiveRestartEnable },
    { "vkCmdSetTessellationDomainOriginEXT", (void *)vkCmdSetTessellationDomainOriginEXT },
    { "vkCmdSetDepthClampEnableEXT", (void *)vkCmdSetDepthClampEnableEXT },
    { "vkCmdSetPolygonModeEXT", (void *)vkCmdSetPolygonModeEXT },
    { "vkCmdSetRasterizationSamplesEXT", (void *)vkCmdSetRasterizationSamplesEXT },
    { "vkCmdSetSampleMaskEXT", (void *)vkCmdSetSampleMaskEXT },
    { "vkCmdSetAlphaToCoverageEnableEXT", (void *)vkCmdSetAlphaToCoverageEnableEXT },
    { "vkCmdSetAlphaToOneEnableEXT", (void *)vkCmdSetAlphaToOneEnableEXT },
    { "vkCmdSetLogicOpEnableEXT", (void *)vkCmdSetLogicOpEnableEXT },
    { "vkCmdSetColorBlendEnableEXT", (void *)vkCmdSetColorBlendEnableEXT },
    { "vkCmdSetColorBlendEquationEXT", (void *)vkCmdSetColorBlendEquationEXT },
    { "vkCmdSetColorWriteMaskEXT", (void *)vkCmdSetColorWriteMaskEXT },
    { "vkCmdSetRasterizationStreamEXT", (void *)vkCmdSetRasterizationStreamEXT },
    { "vkCmdSetConservativeRasterizationModeEXT", (void *)vkCmdSetConservativeRasterizationModeEXT },
    { "vkCmdSetExtraPrimitiveOverestimationSizeEXT", (void *)vkCmdSetExtraPrimitiveOverestimationSizeEXT },
    { "vkCmdSetDepthClipEnableEXT", (void *)vkCmdSetDepthClipEnableEXT },
    { "vkCmdSetSampleLocationsEnableEXT", (void *)vkCmdSetSampleLocationsEnableEXT },
    { "vkCmdSetColorBlendAdvancedEXT", (void *)vkCmdSetColorBlendAdvancedEXT },
    { "vkCmdSetProvokingVertexModeEXT", (void *)vkCmdSetProvokingVertexModeEXT },
    { "vkCmdSetLineRasterizationModeEXT", (void *)vkCmdSetLineRasterizationModeEXT },
    { "vkCmdSetLineStippleEnableEXT", (void *)vkCmdSetLineStippleEnableEXT },
    { "vkCmdSetDepthClipNegativeOneToOneEXT", (void *)vkCmdSetDepthClipNegativeOneToOneEXT },
    { "vkCmdSetViewportWScalingEnableNV", (void *)vkCmdSetViewportWScalingEnableNV },
    { "vkCmdSetViewportSwizzleNV", (void *)vkCmdSetViewportSwizzleNV },
    { "vkCmdSetCoverageToColorEnableNV", (void *)vkCmdSetCoverageToColorEnableNV },
    { "vkCmdSetCoverageToColorLocationNV", (void *)vkCmdSetCoverageToColorLocationNV },
    { "vkCmdSetCoverageModulationModeNV", (void *)vkCmdSetCoverageModulationModeNV },
    { "vkCmdSetCoverageModulationTableEnableNV", (void *)vkCmdSetCoverageModulationTableEnableNV },
    { "vkCmdSetCoverageModulationTableNV", (void *)vkCmdSetCoverageModulationTableNV },
    { "vkCmdSetShadingRateImageEnableNV", (void *)vkCmdSetShadingRateImageEnableNV },
    { "vkCmdSetCoverageReductionModeNV", (void *)vkCmdSetCoverageReductionModeNV },
    { "vkCmdSetRepresentativeFragmentTestEnableNV", (void *)vkCmdSetRepresentativeFragmentTestEnableNV },
    { "vkCreatePrivateDataSlot", (void *)vkCreatePrivateDataSlot },
    { "vkDestroyPrivateDataSlot", (void *)vkDestroyPrivateDataSlot },
    { "vkSetPrivateData", (void *)vkSetPrivateData },
    { "vkGetPrivateData", (void *)vkGetPrivateData },
    { "vkCmdCopyBuffer2", (void *)vkCmdCopyBuffer2 },
    { "vkCmdCopyImage2", (void *)vkCmdCopyImage2 },
    { "vkCmdBlitImage2", (void *)vkCmdBlitImage2 },
    { "vkCmdCopyBufferToImage2", (void *)vkCmdCopyBufferToImage2 },
    { "vkCmdCopyImageToBuffer2", (void *)vkCmdCopyImageToBuffer2 },
    { "vkCmdResolveImage2", (void *)vkCmdResolveImage2 },
    { "vkGetPhysicalDeviceRefreshableObjectTypesKHR", (void *)vkGetPhysicalDeviceRefreshableObjectTypesKHR },
    { "vkCmdSetFragmentShadingRateKHR", (void *)vkCmdSetFragmentShadingRateKHR },
    { "vkGetPhysicalDeviceFragmentShadingRatesKHR", (void *)vkGetPhysicalDeviceFragmentShadingRatesKHR },
    { "vkCmdSetVertexInputEXT", (void *)vkCmdSetVertexInputEXT },
    { "vkCmdSetColorWriteEnableEXT", (void *)vkCmdSetColorWriteEnableEXT },
    { "vkCmdSetEvent2", (void *)vkCmdSetEvent2 },
    { "vkCmdResetEvent2", (void *)vkCmdResetEvent2 },
    { "vkCmdWaitEvents2", (void *)vkCmdWaitEvents2 },
    { "vkCmdPipelineBarrier2", (void *)vkCmdPipelineBarrier2 },
    { "vkQueueSubmit2", (void *)vkQueueSubmit2 },
    { "vkCmdWriteTimestamp2", (void *)vkCmdWriteTimestamp2 },
    { "vkCopyMemoryToImage", (void *)vkCopyMemoryToImage },
    { "vkCopyImageToMemory", (void *)vkCopyImageToMemory },
    { "vkCopyImageToImage", (void *)vkCopyImageToImage },
    { "vkTransitionImageLayout", (void *)vkTransitionImageLayout },
    { "vkGetPhysicalDeviceVideoCapabilitiesKHR", (void *)vkGetPhysicalDeviceVideoCapabilitiesKHR },
    { "vkGetPhysicalDeviceVideoFormatPropertiesKHR", (void *)vkGetPhysicalDeviceVideoFormatPropertiesKHR },
    { "vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR", (void *)vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR },
    { "vkCreateVideoSessionKHR", (void *)vkCreateVideoSessionKHR },
    { "vkDestroyVideoSessionKHR", (void *)vkDestroyVideoSessionKHR },
    { "vkCreateVideoSessionParametersKHR", (void *)vkCreateVideoSessionParametersKHR },
    { "vkUpdateVideoSessionParametersKHR", (void *)vkUpdateVideoSessionParametersKHR },
    { "vkGetEncodedVideoSessionParametersKHR", (void *)vkGetEncodedVideoSessionParametersKHR },
    { "vkDestroyVideoSessionParametersKHR", (void *)vkDestroyVideoSessionParametersKHR },
    { "vkGetVideoSessionMemoryRequirementsKHR", (void *)vkGetVideoSessionMemoryRequirementsKHR },
    { "vkBindVideoSessionMemoryKHR", (void *)vkBindVideoSessionMemoryKHR },
    { "vkCmdDecodeVideoKHR", (void *)vkCmdDecodeVideoKHR },
    { "vkCmdBeginVideoCodingKHR", (void *)vkCmdBeginVideoCodingKHR },
    { "vkCmdControlVideoCodingKHR", (void *)vkCmdControlVideoCodingKHR },
    { "vkCmdEndVideoCodingKHR", (void *)vkCmdEndVideoCodingKHR },
    { "vkCmdEncodeVideoKHR", (void *)vkCmdEncodeVideoKHR },
    { "vkGetDescriptorSetLayoutSizeEXT", (void *)vkGetDescriptorSetLayoutSizeEXT },
    { "vkGetDescriptorSetLayoutBindingOffsetEXT", (void *)vkGetDescriptorSetLayoutBindingOffsetEXT },
    { "vkGetDescriptorEXT", (void *)vkGetDescriptorEXT },
    { "vkCmdBindDescriptorBuffersEXT", (void *)vkCmdBindDescriptorBuffersEXT },
    { "vkCmdSetDescriptorBufferOffsetsEXT", (void *)vkCmdSetDescriptorBufferOffsetsEXT },
    { "vkCmdBindDescriptorBufferEmbeddedSamplersEXT", (void *)vkCmdBindDescriptorBufferEmbeddedSamplersEXT },
    { "vkGetBufferOpaqueCaptureDescriptorDataEXT", (void *)vkGetBufferOpaqueCaptureDescriptorDataEXT },
    { "vkGetImageOpaqueCaptureDescriptorDataEXT", (void *)vkGetImageOpaqueCaptureDescriptorDataEXT },
    { "vkGetImageViewOpaqueCaptureDescriptorDataEXT", (void *)vkGetImageViewOpaqueCaptureDescriptorDataEXT },
    { "vkGetSamplerOpaqueCaptureDescriptorDataEXT", (void *)vkGetSamplerOpaqueCaptureDescriptorDataEXT },
    { "vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT", (void *)vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT },
    { "vkSetDeviceMemoryPriorityEXT", (void *)vkSetDeviceMemoryPriorityEXT },
    { "vkWaitForPresent2KHR", (void *)vkWaitForPresent2KHR },
    { "vkWaitForPresentKHR", (void *)vkWaitForPresentKHR },
    { "vkCmdBeginRendering", (void *)vkCmdBeginRendering },
    { "vkCmdEndRendering", (void *)vkCmdEndRendering },
    { "vkCmdEndRendering2KHR", (void *)vkCmdEndRendering2KHR },
    { "vkGetImageSubresourceLayout2", (void *)vkGetImageSubresourceLayout2 },
    { "vkGetDeviceFaultReportsKHR", (void *)vkGetDeviceFaultReportsKHR },
    { "vkGetDeviceFaultDebugInfoKHR", (void *)vkGetDeviceFaultDebugInfoKHR },
    { "vkReleaseSwapchainImagesKHR", (void *)vkReleaseSwapchainImagesKHR },
    { "vkGetDeviceImageSubresourceLayout", (void *)vkGetDeviceImageSubresourceLayout },
    { "vkMapMemory2", (void *)vkMapMemory2 },
    { "vkUnmapMemory2", (void *)vkUnmapMemory2 },
    { "vkCreateShadersEXT", (void *)vkCreateShadersEXT },
    { "vkDestroyShaderEXT", (void *)vkDestroyShaderEXT },
    { "vkGetShaderBinaryDataEXT", (void *)vkGetShaderBinaryDataEXT },
    { "vkCmdBindShadersEXT", (void *)vkCmdBindShadersEXT },
    { "vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR", (void *)vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR },
    { "vkCmdBindDescriptorSets2", (void *)vkCmdBindDescriptorSets2 },
    { "vkCmdPushConstants2", (void *)vkCmdPushConstants2 },
    { "vkCmdPushDescriptorSet2", (void *)vkCmdPushDescriptorSet2 },
    { "vkCmdPushDescriptorSetWithTemplate2", (void *)vkCmdPushDescriptorSetWithTemplate2 },
    { "vkCmdSetDescriptorBufferOffsets2EXT", (void *)vkCmdSetDescriptorBufferOffsets2EXT },
    { "vkCmdBindDescriptorBufferEmbeddedSamplers2EXT", (void *)vkCmdBindDescriptorBufferEmbeddedSamplers2EXT },
    { "vkCmdSetRenderingAttachmentLocations", (void *)vkCmdSetRenderingAttachmentLocations },
    { "vkCmdSetRenderingInputAttachmentIndices", (void *)vkCmdSetRenderingInputAttachmentIndices },
    { "vkCmdSetDepthClampRangeEXT", (void *)vkCmdSetDepthClampRangeEXT },
    { "vkCmdCopyMemoryKHR", (void *)vkCmdCopyMemoryKHR },
    { "vkCmdCopyMemoryToImageKHR", (void *)vkCmdCopyMemoryToImageKHR },
    { "vkCmdCopyImageToMemoryKHR", (void *)vkCmdCopyImageToMemoryKHR },
    { "vkCmdUpdateMemoryKHR", (void *)vkCmdUpdateMemoryKHR },
    { "vkCmdFillMemoryKHR", (void *)vkCmdFillMemoryKHR },
    { "vkCmdCopyQueryPoolResultsToMemoryKHR", (void *)vkCmdCopyQueryPoolResultsToMemoryKHR },
    { "vkCmdBeginConditionalRendering2EXT", (void *)vkCmdBeginConditionalRendering2EXT },
    { "vkCmdBindTransformFeedbackBuffers2EXT", (void *)vkCmdBindTransformFeedbackBuffers2EXT },
    { "vkCmdBeginTransformFeedback2EXT", (void *)vkCmdBeginTransformFeedback2EXT },
    { "vkCmdEndTransformFeedback2EXT", (void *)vkCmdEndTransformFeedback2EXT },
    { "vkCmdDrawIndirectByteCount2EXT", (void *)vkCmdDrawIndirectByteCount2EXT },
    { "vkCmdWriteMarkerToMemoryAMD", (void *)vkCmdWriteMarkerToMemoryAMD },
    { "vkCmdBindIndexBuffer3KHR", (void *)vkCmdBindIndexBuffer3KHR },
    { "vkCmdBindVertexBuffers3KHR", (void *)vkCmdBindVertexBuffers3KHR },
    { "vkCmdDrawIndirect2KHR", (void *)vkCmdDrawIndirect2KHR },
    { "vkCmdDrawIndexedIndirect2KHR", (void *)vkCmdDrawIndexedIndirect2KHR },
    { "vkCmdDrawIndirectCount2KHR", (void *)vkCmdDrawIndirectCount2KHR },
    { "vkCmdDrawIndexedIndirectCount2KHR", (void *)vkCmdDrawIndexedIndirectCount2KHR },
    { "vkCmdDrawMeshTasksIndirect2EXT", (void *)vkCmdDrawMeshTasksIndirect2EXT },
    { "vkCmdDrawMeshTasksIndirectCount2EXT", (void *)vkCmdDrawMeshTasksIndirectCount2EXT },
    { "vkCmdDispatchIndirect2KHR", (void *)vkCmdDispatchIndirect2KHR },
    { "vkCreateAccelerationStructure2KHR", (void *)vkCreateAccelerationStructure2KHR },
};
const uint32_t g_vk_gen_entry_count = sizeof(g_vk_gen_entries) / sizeof(g_vk_gen_entries[0]);
