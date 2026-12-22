/* Auto-generated Vulkan host dispatch - DO NOT EDIT */
#include "vk_marshal.h"
#include "vulkan_core.h"
#include "vfl_rpc_protocol.h"
#include "vk_gen_opcodes.h"
#include "vk_gen_handles.h"
#include "vk_gen_codec.c"

uint64_t VFLVkMirrorGet(uint64_t id);
void *VFLVkGenLookup(const char *name);
void VFLVkLogMissing(const char *name);
void VFLVkLogError(const char *name, int result);
void VFLVkPatchDrmProps(void *pNext);

static void vfl_vk_disp_vkEnumerateDeviceLayerProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pPropertyCount_v; vfl_vk_r_bytes(r, &_pPropertyCount_v, (uint32_t)sizeof(_pPropertyCount_v));
    uint32_t *pPropertyCount = &_pPropertyCount_v;
    uint32_t _pProperties_n; vfl_vk_r_u32(r, &_pProperties_n);
    VkLayerProperties *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkLayerProperties));
    void *_fn = VFLVkGenLookup("vkEnumerateDeviceLayerProperties");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkLayerProperties*))_fn)(physicalDevice, pPropertyCount, pProperties); else VFLVkLogMissing("vkEnumerateDeviceLayerProperties");
    if ((int)_ret < 0) VFLVkLogError("vkEnumerateDeviceLayerProperties", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkLayerProperties(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkMapMemory(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _memory_id; vfl_vk_r_u64(r, &_memory_id);
    VkDeviceMemory memory = (VkDeviceMemory)VFLVkMirrorGet(_memory_id);
    VkDeviceSize offset; vfl_vk_r_bytes(r, &offset, (uint32_t)sizeof(offset));
    VkDeviceSize size; vfl_vk_r_bytes(r, &size, (uint32_t)sizeof(size));
    VkMemoryMapFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *ppData = NULL;
    void *_fn = VFLVkGenLookup("vkMapMemory");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDeviceMemory, VkDeviceSize, VkDeviceSize, VkMemoryMapFlags, void**))_fn)(device, memory, offset, size, flags, ppData); else VFLVkLogMissing("vkMapMemory");
    if ((int)_ret < 0) VFLVkLogError("vkMapMemory", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkUnmapMemory(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _memory_id; vfl_vk_r_u64(r, &_memory_id);
    VkDeviceMemory memory = (VkDeviceMemory)VFLVkMirrorGet(_memory_id);
    void *_fn = VFLVkGenLookup("vkUnmapMemory");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDeviceMemory))_fn)(device, memory); else VFLVkLogMissing("vkUnmapMemory");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkFlushMappedMemoryRanges(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t memoryRangeCount; vfl_vk_r_bytes(r, &memoryRangeCount, (uint32_t)sizeof(memoryRangeCount));
    uint32_t _pMemoryRanges_n; vfl_vk_r_u32(r, &_pMemoryRanges_n);
    VkMappedMemoryRange *pMemoryRanges = NULL;
    if (_pMemoryRanges_n) { pMemoryRanges = calloc(_pMemoryRanges_n, sizeof(VkMappedMemoryRange)); for (uint32_t _i = 0; _i < _pMemoryRanges_n; ++_i) vfl_vk_unpack_VkMappedMemoryRange(r, &pMemoryRanges[_i]); }
    void *_fn = VFLVkGenLookup("vkFlushMappedMemoryRanges");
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
    VkMappedMemoryRange *pMemoryRanges = NULL;
    if (_pMemoryRanges_n) { pMemoryRanges = calloc(_pMemoryRanges_n, sizeof(VkMappedMemoryRange)); for (uint32_t _i = 0; _i < _pMemoryRanges_n; ++_i) vfl_vk_unpack_VkMappedMemoryRange(r, &pMemoryRanges[_i]); }
    void *_fn = VFLVkGenLookup("vkInvalidateMappedMemoryRanges");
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
    VkSparseImageMemoryRequirements *pSparseMemoryRequirements = NULL;
    if (_pSparseMemoryRequirements_n) pSparseMemoryRequirements = calloc(_pSparseMemoryRequirements_n, sizeof(VkSparseImageMemoryRequirements));
    void *_fn = VFLVkGenLookup("vkGetImageSparseMemoryRequirements");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkImage, uint32_t*, VkSparseImageMemoryRequirements*))_fn)(device, image, pSparseMemoryRequirementCount, pSparseMemoryRequirements); else VFLVkLogMissing("vkGetImageSparseMemoryRequirements");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_w_bytes(w, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageMemoryRequirements(w, &pSparseMemoryRequirements[_i]); }
}
static void vfl_vk_disp_vkQueueBindSparse(VflVkReader *r, VflVkWriter *w) {
    uint64_t _queue_id; vfl_vk_r_u64(r, &_queue_id);
    VkQueue queue = (VkQueue)VFLVkMirrorGet(_queue_id);
    uint32_t bindInfoCount; vfl_vk_r_bytes(r, &bindInfoCount, (uint32_t)sizeof(bindInfoCount));
    uint32_t _pBindInfo_n; vfl_vk_r_u32(r, &_pBindInfo_n);
    VkBindSparseInfo *pBindInfo = NULL;
    if (_pBindInfo_n) { pBindInfo = calloc(_pBindInfo_n, sizeof(VkBindSparseInfo)); for (uint32_t _i = 0; _i < _pBindInfo_n; ++_i) vfl_vk_unpack_VkBindSparseInfo(r, &pBindInfo[_i]); }
    uint64_t _fence_id; vfl_vk_r_u64(r, &_fence_id);
    VkFence fence = (VkFence)VFLVkMirrorGet(_fence_id);
    void *_fn = VFLVkGenLookup("vkQueueBindSparse");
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
    VkSemaphore pSemaphore = (VkSemaphore)VFLVkMirrorGet(_pSemaphore_id);
    void *_fn = VFLVkGenLookup("vkCreateSemaphore");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSemaphoreCreateInfo*, const VkAllocationCallbacks*, VkSemaphore*))_fn)(device, &pCreateInfo, &pAllocator, &pSemaphore); else VFLVkLogMissing("vkCreateSemaphore");
    if ((int)_ret < 0) VFLVkLogError("vkCreateSemaphore", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkSemaphore, const VkAllocationCallbacks*))_fn)(device, semaphore, &pAllocator); else VFLVkLogMissing("vkDestroySemaphore");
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
    VkEvent pEvent = (VkEvent)VFLVkMirrorGet(_pEvent_id);
    void *_fn = VFLVkGenLookup("vkCreateEvent");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkEventCreateInfo*, const VkAllocationCallbacks*, VkEvent*))_fn)(device, &pCreateInfo, &pAllocator, &pEvent); else VFLVkLogMissing("vkCreateEvent");
    if ((int)_ret < 0) VFLVkLogError("vkCreateEvent", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkEvent, const VkAllocationCallbacks*))_fn)(device, event, &pAllocator); else VFLVkLogMissing("vkDestroyEvent");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetEventStatus(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _event_id; vfl_vk_r_u64(r, &_event_id);
    VkEvent event = (VkEvent)VFLVkMirrorGet(_event_id);
    void *_fn = VFLVkGenLookup("vkGetEventStatus");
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
    VkQueryPool pQueryPool = (VkQueryPool)VFLVkMirrorGet(_pQueryPool_id);
    void *_fn = VFLVkGenLookup("vkCreateQueryPool");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkQueryPoolCreateInfo*, const VkAllocationCallbacks*, VkQueryPool*))_fn)(device, &pCreateInfo, &pAllocator, &pQueryPool); else VFLVkLogMissing("vkCreateQueryPool");
    if ((int)_ret < 0) VFLVkLogError("vkCreateQueryPool", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkQueryPool, const VkAllocationCallbacks*))_fn)(device, queryPool, &pAllocator); else VFLVkLogMissing("vkDestroyQueryPool");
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
    VkBuffer pBuffer = (VkBuffer)VFLVkMirrorGet(_pBuffer_id);
    void *_fn = VFLVkGenLookup("vkCreateBuffer");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkBufferCreateInfo*, const VkAllocationCallbacks*, VkBuffer*))_fn)(device, &pCreateInfo, &pAllocator, &pBuffer); else VFLVkLogMissing("vkCreateBuffer");
    if ((int)_ret < 0) VFLVkLogError("vkCreateBuffer", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkBuffer, const VkAllocationCallbacks*))_fn)(device, buffer, &pAllocator); else VFLVkLogMissing("vkDestroyBuffer");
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
    VkBufferView pView = (VkBufferView)VFLVkMirrorGet(_pView_id);
    void *_fn = VFLVkGenLookup("vkCreateBufferView");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkBufferViewCreateInfo*, const VkAllocationCallbacks*, VkBufferView*))_fn)(device, &pCreateInfo, &pAllocator, &pView); else VFLVkLogMissing("vkCreateBufferView");
    if ((int)_ret < 0) VFLVkLogError("vkCreateBufferView", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkBufferView, const VkAllocationCallbacks*))_fn)(device, bufferView, &pAllocator); else VFLVkLogMissing("vkDestroyBufferView");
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
    VkImageView pView = (VkImageView)VFLVkMirrorGet(_pView_id);
    void *_fn = VFLVkGenLookup("vkCreateImageView");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkImageViewCreateInfo*, const VkAllocationCallbacks*, VkImageView*))_fn)(device, &pCreateInfo, &pAllocator, &pView); else VFLVkLogMissing("vkCreateImageView");
    if ((int)_ret < 0) VFLVkLogError("vkCreateImageView", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkImageView, const VkAllocationCallbacks*))_fn)(device, imageView, &pAllocator); else VFLVkLogMissing("vkDestroyImageView");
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
    VkShaderModule pShaderModule = (VkShaderModule)VFLVkMirrorGet(_pShaderModule_id);
    void *_fn = VFLVkGenLookup("vkCreateShaderModule");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkShaderModuleCreateInfo*, const VkAllocationCallbacks*, VkShaderModule*))_fn)(device, &pCreateInfo, &pAllocator, &pShaderModule); else VFLVkLogMissing("vkCreateShaderModule");
    if ((int)_ret < 0) VFLVkLogError("vkCreateShaderModule", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkShaderModule, const VkAllocationCallbacks*))_fn)(device, shaderModule, &pAllocator); else VFLVkLogMissing("vkDestroyShaderModule");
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
    VkPipelineCache pPipelineCache = (VkPipelineCache)VFLVkMirrorGet(_pPipelineCache_id);
    void *_fn = VFLVkGenLookup("vkCreatePipelineCache");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineCacheCreateInfo*, const VkAllocationCallbacks*, VkPipelineCache*))_fn)(device, &pCreateInfo, &pAllocator, &pPipelineCache); else VFLVkLogMissing("vkCreatePipelineCache");
    if ((int)_ret < 0) VFLVkLogError("vkCreatePipelineCache", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPipelineCache, const VkAllocationCallbacks*))_fn)(device, pipelineCache, &pAllocator); else VFLVkLogMissing("vkDestroyPipelineCache");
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
    uint64_t _pSrcCaches_ids[64]; VkPipelineCache _pSrcCaches_arr[64];
    if (_pSrcCaches_n > 64) _pSrcCaches_n = 64;
    for (uint32_t _i = 0; _i < _pSrcCaches_n; ++_i) { vfl_vk_r_u64(r, &_pSrcCaches_ids[_i]); _pSrcCaches_arr[_i] = (VkPipelineCache)VFLVkMirrorGet(_pSrcCaches_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkMergePipelineCaches");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkPipelineCache, uint32_t, const VkPipelineCache*))_fn)(device, dstCache, srcCacheCount, _pSrcCaches_arr); else VFLVkLogMissing("vkMergePipelineCaches");
    if ((int)_ret < 0) VFLVkLogError("vkMergePipelineCaches", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCreateGraphicsPipelines(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _pipelineCache_id; vfl_vk_r_u64(r, &_pipelineCache_id);
    VkPipelineCache pipelineCache = (VkPipelineCache)VFLVkMirrorGet(_pipelineCache_id);
    uint32_t createInfoCount; vfl_vk_r_bytes(r, &createInfoCount, (uint32_t)sizeof(createInfoCount));
    uint32_t _pCreateInfos_n; vfl_vk_r_u32(r, &_pCreateInfos_n);
    VkGraphicsPipelineCreateInfo *pCreateInfos = NULL;
    if (_pCreateInfos_n) { pCreateInfos = calloc(_pCreateInfos_n, sizeof(VkGraphicsPipelineCreateInfo)); for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) vfl_vk_unpack_VkGraphicsPipelineCreateInfo(r, &pCreateInfos[_i]); }
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint32_t _pPipelines_n; vfl_vk_r_u32(r, &_pPipelines_n);
    uint64_t _pPipelines_ids[64]; VkPipeline _pPipelines_arr[64];
    if (_pPipelines_n > 64) _pPipelines_n = 64;
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) { vfl_vk_r_u64(r, &_pPipelines_ids[_i]); _pPipelines_arr[_i] = (VkPipeline)VFLVkMirrorGet(_pPipelines_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCreateGraphicsPipelines");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkPipelineCache, uint32_t, const VkGraphicsPipelineCreateInfo*, const VkAllocationCallbacks*, VkPipeline*))_fn)(device, pipelineCache, createInfoCount, pCreateInfos, &pAllocator, _pPipelines_arr); else VFLVkLogMissing("vkCreateGraphicsPipelines");
    if ((int)_ret < 0) VFLVkLogError("vkCreateGraphicsPipelines", (int)_ret);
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
    VkComputePipelineCreateInfo *pCreateInfos = NULL;
    if (_pCreateInfos_n) { pCreateInfos = calloc(_pCreateInfos_n, sizeof(VkComputePipelineCreateInfo)); for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) vfl_vk_unpack_VkComputePipelineCreateInfo(r, &pCreateInfos[_i]); }
    uint32_t _pAllocator_present; vfl_vk_r_u32(r, &_pAllocator_present);
    VkAllocationCallbacks pAllocator; memset(&pAllocator, 0, sizeof(pAllocator));
    if (_pAllocator_present) vfl_vk_unpack_VkAllocationCallbacks(r, &pAllocator);
    uint32_t _pPipelines_n; vfl_vk_r_u32(r, &_pPipelines_n);
    uint64_t _pPipelines_ids[64]; VkPipeline _pPipelines_arr[64];
    if (_pPipelines_n > 64) _pPipelines_n = 64;
    for (uint32_t _i = 0; _i < _pPipelines_n; ++_i) { vfl_vk_r_u64(r, &_pPipelines_ids[_i]); _pPipelines_arr[_i] = (VkPipeline)VFLVkMirrorGet(_pPipelines_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCreateComputePipelines");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkPipelineCache, uint32_t, const VkComputePipelineCreateInfo*, const VkAllocationCallbacks*, VkPipeline*))_fn)(device, pipelineCache, createInfoCount, pCreateInfos, &pAllocator, _pPipelines_arr); else VFLVkLogMissing("vkCreateComputePipelines");
    if ((int)_ret < 0) VFLVkLogError("vkCreateComputePipelines", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPipeline, const VkAllocationCallbacks*))_fn)(device, pipeline, &pAllocator); else VFLVkLogMissing("vkDestroyPipeline");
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
    VkPipelineLayout pPipelineLayout = (VkPipelineLayout)VFLVkMirrorGet(_pPipelineLayout_id);
    void *_fn = VFLVkGenLookup("vkCreatePipelineLayout");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPipelineLayoutCreateInfo*, const VkAllocationCallbacks*, VkPipelineLayout*))_fn)(device, &pCreateInfo, &pAllocator, &pPipelineLayout); else VFLVkLogMissing("vkCreatePipelineLayout");
    if ((int)_ret < 0) VFLVkLogError("vkCreatePipelineLayout", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPipelineLayout, const VkAllocationCallbacks*))_fn)(device, pipelineLayout, &pAllocator); else VFLVkLogMissing("vkDestroyPipelineLayout");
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
    VkSampler pSampler = (VkSampler)VFLVkMirrorGet(_pSampler_id);
    void *_fn = VFLVkGenLookup("vkCreateSampler");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSamplerCreateInfo*, const VkAllocationCallbacks*, VkSampler*))_fn)(device, &pCreateInfo, &pAllocator, &pSampler); else VFLVkLogMissing("vkCreateSampler");
    if ((int)_ret < 0) VFLVkLogError("vkCreateSampler", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkSampler, const VkAllocationCallbacks*))_fn)(device, sampler, &pAllocator); else VFLVkLogMissing("vkDestroySampler");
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
    VkDescriptorSetLayout pSetLayout = (VkDescriptorSetLayout)VFLVkMirrorGet(_pSetLayout_id);
    void *_fn = VFLVkGenLookup("vkCreateDescriptorSetLayout");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorSetLayoutCreateInfo*, const VkAllocationCallbacks*, VkDescriptorSetLayout*))_fn)(device, &pCreateInfo, &pAllocator, &pSetLayout); else VFLVkLogMissing("vkCreateDescriptorSetLayout");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDescriptorSetLayout", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorSetLayout, const VkAllocationCallbacks*))_fn)(device, descriptorSetLayout, &pAllocator); else VFLVkLogMissing("vkDestroyDescriptorSetLayout");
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
    VkDescriptorPool pDescriptorPool = (VkDescriptorPool)VFLVkMirrorGet(_pDescriptorPool_id);
    void *_fn = VFLVkGenLookup("vkCreateDescriptorPool");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorPoolCreateInfo*, const VkAllocationCallbacks*, VkDescriptorPool*))_fn)(device, &pCreateInfo, &pAllocator, &pDescriptorPool); else VFLVkLogMissing("vkCreateDescriptorPool");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDescriptorPool", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorPool, const VkAllocationCallbacks*))_fn)(device, descriptorPool, &pAllocator); else VFLVkLogMissing("vkDestroyDescriptorPool");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkResetDescriptorPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorPool_id; vfl_vk_r_u64(r, &_descriptorPool_id);
    VkDescriptorPool descriptorPool = (VkDescriptorPool)VFLVkMirrorGet(_descriptorPool_id);
    VkDescriptorPoolResetFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkResetDescriptorPool");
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
    uint64_t _pDescriptorSets_id = 0; vfl_vk_r_u64(r, &_pDescriptorSets_id);
    VkDescriptorSet pDescriptorSets = (VkDescriptorSet)VFLVkMirrorGet(_pDescriptorSets_id);
    void *_fn = VFLVkGenLookup("vkAllocateDescriptorSets");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorSetAllocateInfo*, VkDescriptorSet*))_fn)(device, &pAllocateInfo, &pDescriptorSets); else VFLVkLogMissing("vkAllocateDescriptorSets");
    if ((int)_ret < 0) VFLVkLogError("vkAllocateDescriptorSets", (int)_ret);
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
    uint64_t _pDescriptorSets_ids[64]; VkDescriptorSet _pDescriptorSets_arr[64];
    if (_pDescriptorSets_n > 64) _pDescriptorSets_n = 64;
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) { vfl_vk_r_u64(r, &_pDescriptorSets_ids[_i]); _pDescriptorSets_arr[_i] = (VkDescriptorSet)VFLVkMirrorGet(_pDescriptorSets_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkFreeDescriptorSets");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, VkDescriptorPool, uint32_t, const VkDescriptorSet*))_fn)(device, descriptorPool, descriptorSetCount, _pDescriptorSets_arr); else VFLVkLogMissing("vkFreeDescriptorSets");
    if ((int)_ret < 0) VFLVkLogError("vkFreeDescriptorSets", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkUpdateDescriptorSets(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t descriptorWriteCount; vfl_vk_r_bytes(r, &descriptorWriteCount, (uint32_t)sizeof(descriptorWriteCount));
    uint32_t _pDescriptorWrites_n; vfl_vk_r_u32(r, &_pDescriptorWrites_n);
    VkWriteDescriptorSet *pDescriptorWrites = NULL;
    if (_pDescriptorWrites_n) { pDescriptorWrites = calloc(_pDescriptorWrites_n, sizeof(VkWriteDescriptorSet)); for (uint32_t _i = 0; _i < _pDescriptorWrites_n; ++_i) vfl_vk_unpack_VkWriteDescriptorSet(r, &pDescriptorWrites[_i]); }
    uint32_t descriptorCopyCount; vfl_vk_r_bytes(r, &descriptorCopyCount, (uint32_t)sizeof(descriptorCopyCount));
    uint32_t _pDescriptorCopies_n; vfl_vk_r_u32(r, &_pDescriptorCopies_n);
    VkCopyDescriptorSet *pDescriptorCopies = NULL;
    if (_pDescriptorCopies_n) { pDescriptorCopies = calloc(_pDescriptorCopies_n, sizeof(VkCopyDescriptorSet)); for (uint32_t _i = 0; _i < _pDescriptorCopies_n; ++_i) vfl_vk_unpack_VkCopyDescriptorSet(r, &pDescriptorCopies[_i]); }
    void *_fn = VFLVkGenLookup("vkUpdateDescriptorSets");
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
    VkFramebuffer pFramebuffer = (VkFramebuffer)VFLVkMirrorGet(_pFramebuffer_id);
    void *_fn = VFLVkGenLookup("vkCreateFramebuffer");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkFramebufferCreateInfo*, const VkAllocationCallbacks*, VkFramebuffer*))_fn)(device, &pCreateInfo, &pAllocator, &pFramebuffer); else VFLVkLogMissing("vkCreateFramebuffer");
    if ((int)_ret < 0) VFLVkLogError("vkCreateFramebuffer", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkFramebuffer, const VkAllocationCallbacks*))_fn)(device, framebuffer, &pAllocator); else VFLVkLogMissing("vkDestroyFramebuffer");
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
    VkRenderPass pRenderPass = (VkRenderPass)VFLVkMirrorGet(_pRenderPass_id);
    void *_fn = VFLVkGenLookup("vkCreateRenderPass");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkRenderPassCreateInfo*, const VkAllocationCallbacks*, VkRenderPass*))_fn)(device, &pCreateInfo, &pAllocator, &pRenderPass); else VFLVkLogMissing("vkCreateRenderPass");
    if ((int)_ret < 0) VFLVkLogError("vkCreateRenderPass", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkRenderPass, const VkAllocationCallbacks*))_fn)(device, renderPass, &pAllocator); else VFLVkLogMissing("vkDestroyRenderPass");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkRenderPass, VkExtent2D*))_fn)(device, renderPass, &pGranularity); else VFLVkLogMissing("vkGetRenderAreaGranularity");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkExtent2D(w, &pGranularity);
}
static void vfl_vk_disp_vkResetCommandPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _commandPool_id; vfl_vk_r_u64(r, &_commandPool_id);
    VkCommandPool commandPool = (VkCommandPool)VFLVkMirrorGet(_commandPool_id);
    VkCommandPoolResetFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkResetCommandPool");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineBindPoint, VkPipeline))_fn)(commandBuffer, pipelineBindPoint, pipeline); else VFLVkLogMissing("vkCmdBindPipeline");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetViewport(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstViewport; vfl_vk_r_bytes(r, &firstViewport, (uint32_t)sizeof(firstViewport));
    uint32_t viewportCount; vfl_vk_r_bytes(r, &viewportCount, (uint32_t)sizeof(viewportCount));
    uint32_t _pViewports_n; vfl_vk_r_u32(r, &_pViewports_n);
    VkViewport *pViewports = NULL;
    if (_pViewports_n) { pViewports = calloc(_pViewports_n, sizeof(VkViewport)); for (uint32_t _i = 0; _i < _pViewports_n; ++_i) vfl_vk_unpack_VkViewport(r, &pViewports[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetViewport");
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
    VkRect2D *pScissors = NULL;
    if (_pScissors_n) { pScissors = calloc(_pScissors_n, sizeof(VkRect2D)); for (uint32_t _i = 0; _i < _pScissors_n; ++_i) vfl_vk_unpack_VkRect2D(r, &pScissors[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetScissor");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkRect2D*))_fn)(commandBuffer, firstScissor, scissorCount, pScissors); else VFLVkLogMissing("vkCmdSetScissor");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetLineWidth(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    float lineWidth; vfl_vk_r_bytes(r, &lineWidth, (uint32_t)sizeof(lineWidth));
    void *_fn = VFLVkGenLookup("vkCmdSetLineWidth");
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
    uint64_t _pDescriptorSets_ids[64]; VkDescriptorSet _pDescriptorSets_arr[64];
    if (_pDescriptorSets_n > 64) _pDescriptorSets_n = 64;
    for (uint32_t _i = 0; _i < _pDescriptorSets_n; ++_i) { vfl_vk_r_u64(r, &_pDescriptorSets_ids[_i]); _pDescriptorSets_arr[_i] = (VkDescriptorSet)VFLVkMirrorGet(_pDescriptorSets_ids[_i]); }
    uint32_t dynamicOffsetCount; vfl_vk_r_bytes(r, &dynamicOffsetCount, (uint32_t)sizeof(dynamicOffsetCount));
    uint32_t _pDynamicOffsets_n; vfl_vk_r_u32(r, &_pDynamicOffsets_n);
    uint32_t *pDynamicOffsets = NULL;
    if (_pDynamicOffsets_n) { pDynamicOffsets = malloc(_pDynamicOffsets_n * sizeof(uint32_t)); vfl_vk_r_bytes(r, pDynamicOffsets, _pDynamicOffsets_n * (uint32_t)sizeof(uint32_t)); }
    void *_fn = VFLVkGenLookup("vkCmdBindDescriptorSets");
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
    uint64_t _pBuffers_ids[64]; VkBuffer _pBuffers_arr[64];
    if (_pBuffers_n > 64) _pBuffers_n = 64;
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pBuffers_ids[_i]); _pBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pBuffers_ids[_i]); }
    uint32_t _pOffsets_n; vfl_vk_r_u32(r, &_pOffsets_n);
    VkDeviceSize *pOffsets = NULL;
    if (_pOffsets_n) { pOffsets = malloc(_pOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pOffsets, _pOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdBindVertexBuffers");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, uint32_t, int32_t, uint32_t))_fn)(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance); else VFLVkLogMissing("vkCmdDrawIndexed");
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
    VkBufferCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkBufferCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkBufferCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyBuffer");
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
    VkImageCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkImageCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkImageCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyImage");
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
    VkImageBlit *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkImageBlit)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkImageBlit(r, &pRegions[_i]); }
    VkFilter filter; vfl_vk_r_bytes(r, &filter, (uint32_t)sizeof(filter));
    void *_fn = VFLVkGenLookup("vkCmdBlitImage");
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
    VkBufferImageCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkBufferImageCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkBufferImageCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyBufferToImage");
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
    VkBufferImageCopy *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkBufferImageCopy)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkBufferImageCopy(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdCopyImageToBuffer");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImage, VkImageLayout, VkBuffer, uint32_t, const VkBufferImageCopy*))_fn)(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions); else VFLVkLogMissing("vkCmdCopyImageToBuffer");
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
    VkImageSubresourceRange *pRanges = NULL;
    if (_pRanges_n) { pRanges = calloc(_pRanges_n, sizeof(VkImageSubresourceRange)); for (uint32_t _i = 0; _i < _pRanges_n; ++_i) vfl_vk_unpack_VkImageSubresourceRange(r, &pRanges[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdClearDepthStencilImage");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkImage, VkImageLayout, const VkClearDepthStencilValue*, uint32_t, const VkImageSubresourceRange*))_fn)(commandBuffer, image, imageLayout, &pDepthStencil, rangeCount, pRanges); else VFLVkLogMissing("vkCmdClearDepthStencilImage");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdClearAttachments(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t attachmentCount; vfl_vk_r_bytes(r, &attachmentCount, (uint32_t)sizeof(attachmentCount));
    uint32_t _pAttachments_n; vfl_vk_r_u32(r, &_pAttachments_n);
    VkClearAttachment *pAttachments = NULL;
    if (_pAttachments_n) { pAttachments = calloc(_pAttachments_n, sizeof(VkClearAttachment)); for (uint32_t _i = 0; _i < _pAttachments_n; ++_i) vfl_vk_unpack_VkClearAttachment(r, &pAttachments[_i]); }
    uint32_t rectCount; vfl_vk_r_bytes(r, &rectCount, (uint32_t)sizeof(rectCount));
    uint32_t _pRects_n; vfl_vk_r_u32(r, &_pRects_n);
    VkClearRect *pRects = NULL;
    if (_pRects_n) { pRects = calloc(_pRects_n, sizeof(VkClearRect)); for (uint32_t _i = 0; _i < _pRects_n; ++_i) vfl_vk_unpack_VkClearRect(r, &pRects[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdClearAttachments");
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
    VkImageResolve *pRegions = NULL;
    if (_pRegions_n) { pRegions = calloc(_pRegions_n, sizeof(VkImageResolve)); for (uint32_t _i = 0; _i < _pRegions_n; ++_i) vfl_vk_unpack_VkImageResolve(r, &pRegions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdResolveImage");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkEvent, VkPipelineStageFlags))_fn)(commandBuffer, event, stageMask); else VFLVkLogMissing("vkCmdResetEvent");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdWaitEvents(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t eventCount; vfl_vk_r_bytes(r, &eventCount, (uint32_t)sizeof(eventCount));
    uint32_t _pEvents_n; vfl_vk_r_u32(r, &_pEvents_n);
    uint64_t _pEvents_ids[64]; VkEvent _pEvents_arr[64];
    if (_pEvents_n > 64) _pEvents_n = 64;
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) { vfl_vk_r_u64(r, &_pEvents_ids[_i]); _pEvents_arr[_i] = (VkEvent)VFLVkMirrorGet(_pEvents_ids[_i]); }
    VkPipelineStageFlags srcStageMask; vfl_vk_r_bytes(r, &srcStageMask, (uint32_t)sizeof(srcStageMask));
    VkPipelineStageFlags dstStageMask; vfl_vk_r_bytes(r, &dstStageMask, (uint32_t)sizeof(dstStageMask));
    uint32_t memoryBarrierCount; vfl_vk_r_bytes(r, &memoryBarrierCount, (uint32_t)sizeof(memoryBarrierCount));
    uint32_t _pMemoryBarriers_n; vfl_vk_r_u32(r, &_pMemoryBarriers_n);
    VkMemoryBarrier *pMemoryBarriers = NULL;
    if (_pMemoryBarriers_n) { pMemoryBarriers = calloc(_pMemoryBarriers_n, sizeof(VkMemoryBarrier)); for (uint32_t _i = 0; _i < _pMemoryBarriers_n; ++_i) vfl_vk_unpack_VkMemoryBarrier(r, &pMemoryBarriers[_i]); }
    uint32_t bufferMemoryBarrierCount; vfl_vk_r_bytes(r, &bufferMemoryBarrierCount, (uint32_t)sizeof(bufferMemoryBarrierCount));
    uint32_t _pBufferMemoryBarriers_n; vfl_vk_r_u32(r, &_pBufferMemoryBarriers_n);
    VkBufferMemoryBarrier *pBufferMemoryBarriers = NULL;
    if (_pBufferMemoryBarriers_n) { pBufferMemoryBarriers = calloc(_pBufferMemoryBarriers_n, sizeof(VkBufferMemoryBarrier)); for (uint32_t _i = 0; _i < _pBufferMemoryBarriers_n; ++_i) vfl_vk_unpack_VkBufferMemoryBarrier(r, &pBufferMemoryBarriers[_i]); }
    uint32_t imageMemoryBarrierCount; vfl_vk_r_bytes(r, &imageMemoryBarrierCount, (uint32_t)sizeof(imageMemoryBarrierCount));
    uint32_t _pImageMemoryBarriers_n; vfl_vk_r_u32(r, &_pImageMemoryBarriers_n);
    VkImageMemoryBarrier *pImageMemoryBarriers = NULL;
    if (_pImageMemoryBarriers_n) { pImageMemoryBarriers = calloc(_pImageMemoryBarriers_n, sizeof(VkImageMemoryBarrier)); for (uint32_t _i = 0; _i < _pImageMemoryBarriers_n; ++_i) vfl_vk_unpack_VkImageMemoryBarrier(r, &pImageMemoryBarriers[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdWaitEvents");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkConditionalRenderingBeginInfoEXT*))_fn)(commandBuffer, &pConditionalRenderingBegin); else VFLVkLogMissing("vkCmdBeginConditionalRenderingEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndConditionalRenderingEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    void *_fn = VFLVkGenLookup("vkCmdEndConditionalRenderingEXT");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderPassBeginInfo*, VkSubpassContents))_fn)(commandBuffer, &pRenderPassBegin, contents); else VFLVkLogMissing("vkCmdBeginRenderPass");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdNextSubpass(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkSubpassContents contents; vfl_vk_r_bytes(r, &contents, (uint32_t)sizeof(contents));
    void *_fn = VFLVkGenLookup("vkCmdNextSubpass");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkSubpassContents))_fn)(commandBuffer, contents); else VFLVkLogMissing("vkCmdNextSubpass");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndRenderPass(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    void *_fn = VFLVkGenLookup("vkCmdEndRenderPass");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer))_fn)(commandBuffer); else VFLVkLogMissing("vkCmdEndRenderPass");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdExecuteCommands(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t commandBufferCount; vfl_vk_r_bytes(r, &commandBufferCount, (uint32_t)sizeof(commandBufferCount));
    uint32_t _pCommandBuffers_n; vfl_vk_r_u32(r, &_pCommandBuffers_n);
    uint64_t _pCommandBuffers_ids[64]; VkCommandBuffer _pCommandBuffers_arr[64];
    if (_pCommandBuffers_n > 64) _pCommandBuffers_n = 64;
    for (uint32_t _i = 0; _i < _pCommandBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pCommandBuffers_ids[_i]); _pCommandBuffers_arr[_i] = (VkCommandBuffer)VFLVkMirrorGet(_pCommandBuffers_ids[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdExecuteCommands");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkCommandBuffer*))_fn)(commandBuffer, commandBufferCount, _pCommandBuffers_arr); else VFLVkLogMissing("vkCmdExecuteCommands");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceFeatures2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pFeatures_present; vfl_vk_r_u32(r, &_pFeatures_present);
    VkPhysicalDeviceFeatures2 pFeatures; memset(&pFeatures, 0, sizeof(pFeatures));
    if (_pFeatures_present) vfl_vk_unpack_VkPhysicalDeviceFeatures2(r, &pFeatures);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceFeatures2");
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
    VkQueueFamilyProperties2 *pQueueFamilyProperties = NULL;
    if (_pQueueFamilyProperties_n) pQueueFamilyProperties = calloc(_pQueueFamilyProperties_n, sizeof(VkQueueFamilyProperties2));
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceQueueFamilyProperties2");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, uint32_t*, VkQueueFamilyProperties2*))_fn)(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); else VFLVkLogMissing("vkGetPhysicalDeviceQueueFamilyProperties2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pQueueFamilyPropertyCount) vfl_vk_w_bytes(w, pQueueFamilyPropertyCount, (uint32_t)sizeof(*pQueueFamilyPropertyCount));
    { uint32_t _n = (uint32_t)((*pQueueFamilyPropertyCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkQueueFamilyProperties2(w, &pQueueFamilyProperties[_i]); }
}
static void vfl_vk_disp_vkGetPhysicalDeviceMemoryProperties2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pMemoryProperties_present; vfl_vk_r_u32(r, &_pMemoryProperties_present);
    VkPhysicalDeviceMemoryProperties2 pMemoryProperties; memset(&pMemoryProperties, 0, sizeof(pMemoryProperties));
    if (_pMemoryProperties_present) vfl_vk_unpack_VkPhysicalDeviceMemoryProperties2(r, &pMemoryProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceMemoryProperties2");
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
    VkSparseImageFormatProperties2 *pProperties = NULL;
    if (_pProperties_n) pProperties = calloc(_pProperties_n, sizeof(VkSparseImageFormatProperties2));
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceSparseImageFormatProperties2");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, const VkPhysicalDeviceSparseImageFormatInfo2*, uint32_t*, VkSparseImageFormatProperties2*))_fn)(physicalDevice, &pFormatInfo, pPropertyCount, pProperties); else VFLVkLogMissing("vkGetPhysicalDeviceSparseImageFormatProperties2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPropertyCount) vfl_vk_w_bytes(w, pPropertyCount, (uint32_t)sizeof(*pPropertyCount));
    { uint32_t _n = (uint32_t)((*pPropertyCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageFormatProperties2(w, &pProperties[_i]); }
}
static void vfl_vk_disp_vkTrimCommandPool(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _commandPool_id; vfl_vk_r_u64(r, &_commandPool_id);
    VkCommandPool commandPool = (VkCommandPool)VFLVkMirrorGet(_commandPool_id);
    VkCommandPoolTrimFlags flags; vfl_vk_r_bytes(r, &flags, (uint32_t)sizeof(flags));
    void *_fn = VFLVkGenLookup("vkTrimCommandPool");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkCommandPool, VkCommandPoolTrimFlags))_fn)(device, commandPool, flags); else VFLVkLogMissing("vkTrimCommandPool");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetPhysicalDeviceExternalBufferProperties(VflVkReader *r, VflVkWriter *w) {
    uint64_t _physicalDevice_id; vfl_vk_r_u64(r, &_physicalDevice_id);
    VkPhysicalDevice physicalDevice = (VkPhysicalDevice)VFLVkMirrorGet(_physicalDevice_id);
    uint32_t _pExternalBufferInfo_present; vfl_vk_r_u32(r, &_pExternalBufferInfo_present);
    VkPhysicalDeviceExternalBufferInfo pExternalBufferInfo; memset(&pExternalBufferInfo, 0, sizeof(pExternalBufferInfo));
    if (_pExternalBufferInfo_present) vfl_vk_unpack_VkPhysicalDeviceExternalBufferInfo(r, &pExternalBufferInfo);
    uint32_t _pExternalBufferProperties_present; vfl_vk_r_u32(r, &_pExternalBufferProperties_present);
    VkExternalBufferProperties pExternalBufferProperties; memset(&pExternalBufferProperties, 0, sizeof(pExternalBufferProperties));
    if (_pExternalBufferProperties_present) vfl_vk_unpack_VkExternalBufferProperties(r, &pExternalBufferProperties);
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceExternalBufferProperties");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, const VkPhysicalDeviceExternalBufferInfo*, VkExternalBufferProperties*))_fn)(physicalDevice, &pExternalBufferInfo, &pExternalBufferProperties); else VFLVkLogMissing("vkGetPhysicalDeviceExternalBufferProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkExternalBufferProperties(w, &pExternalBufferProperties);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkPhysicalDevice, const VkPhysicalDeviceExternalFenceInfo*, VkExternalFenceProperties*))_fn)(physicalDevice, &pExternalFenceInfo, &pExternalFenceProperties); else VFLVkLogMissing("vkGetPhysicalDeviceExternalFenceProperties");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkExternalFenceProperties(w, &pExternalFenceProperties);
}
static void vfl_vk_disp_vkEnumeratePhysicalDeviceGroups(VflVkReader *r, VflVkWriter *w) {
    uint64_t _instance_id; vfl_vk_r_u64(r, &_instance_id);
    VkInstance instance = (VkInstance)VFLVkMirrorGet(_instance_id);
    uint32_t _pPhysicalDeviceGroupCount_v; vfl_vk_r_bytes(r, &_pPhysicalDeviceGroupCount_v, (uint32_t)sizeof(_pPhysicalDeviceGroupCount_v));
    uint32_t *pPhysicalDeviceGroupCount = &_pPhysicalDeviceGroupCount_v;
    uint32_t _pPhysicalDeviceGroupProperties_n; vfl_vk_r_u32(r, &_pPhysicalDeviceGroupProperties_n);
    VkPhysicalDeviceGroupProperties *pPhysicalDeviceGroupProperties = NULL;
    if (_pPhysicalDeviceGroupProperties_n) pPhysicalDeviceGroupProperties = calloc(_pPhysicalDeviceGroupProperties_n, sizeof(VkPhysicalDeviceGroupProperties));
    void *_fn = VFLVkGenLookup("vkEnumeratePhysicalDeviceGroups");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkInstance, uint32_t*, VkPhysicalDeviceGroupProperties*))_fn)(instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties); else VFLVkLogMissing("vkEnumeratePhysicalDeviceGroups");
    if ((int)_ret < 0) VFLVkLogError("vkEnumeratePhysicalDeviceGroups", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pPhysicalDeviceGroupCount) vfl_vk_w_bytes(w, pPhysicalDeviceGroupCount, (uint32_t)sizeof(*pPhysicalDeviceGroupCount));
    { uint32_t _n = (uint32_t)((*pPhysicalDeviceGroupCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPhysicalDeviceGroupProperties(w, &pPhysicalDeviceGroupProperties[_i]); }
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
    VkBindBufferMemoryInfo *pBindInfos = NULL;
    if (_pBindInfos_n) { pBindInfos = calloc(_pBindInfos_n, sizeof(VkBindBufferMemoryInfo)); for (uint32_t _i = 0; _i < _pBindInfos_n; ++_i) vfl_vk_unpack_VkBindBufferMemoryInfo(r, &pBindInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkBindBufferMemory2");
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
    VkBindImageMemoryInfo *pBindInfos = NULL;
    if (_pBindInfos_n) { pBindInfos = calloc(_pBindInfos_n, sizeof(VkBindImageMemoryInfo)); for (uint32_t _i = 0; _i < _pBindInfos_n; ++_i) vfl_vk_unpack_VkBindImageMemoryInfo(r, &pBindInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkBindImageMemory2");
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
    VkRect2D *pRects = NULL;
    if (_pRects_n) pRects = calloc(_pRects_n, sizeof(VkRect2D));
    void *_fn = VFLVkGenLookup("vkGetPhysicalDevicePresentRectanglesKHR");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, VkSurfaceKHR, uint32_t*, VkRect2D*))_fn)(physicalDevice, surface, pRectCount, pRects); else VFLVkLogMissing("vkGetPhysicalDevicePresentRectanglesKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDevicePresentRectanglesKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pRectCount) vfl_vk_w_bytes(w, pRectCount, (uint32_t)sizeof(*pRectCount));
    { uint32_t _n = (uint32_t)((*pRectCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkRect2D(w, &pRects[_i]); }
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
    VkDescriptorUpdateTemplate pDescriptorUpdateTemplate = (VkDescriptorUpdateTemplate)VFLVkMirrorGet(_pDescriptorUpdateTemplate_id);
    void *_fn = VFLVkGenLookup("vkCreateDescriptorUpdateTemplate");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkDescriptorUpdateTemplateCreateInfo*, const VkAllocationCallbacks*, VkDescriptorUpdateTemplate*))_fn)(device, &pCreateInfo, &pAllocator, &pDescriptorUpdateTemplate); else VFLVkLogMissing("vkCreateDescriptorUpdateTemplate");
    if ((int)_ret < 0) VFLVkLogError("vkCreateDescriptorUpdateTemplate", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorUpdateTemplate, const VkAllocationCallbacks*))_fn)(device, descriptorUpdateTemplate, &pAllocator); else VFLVkLogMissing("vkDestroyDescriptorUpdateTemplate");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkUpdateDescriptorSetWithTemplate(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _descriptorSet_id; vfl_vk_r_u64(r, &_descriptorSet_id);
    VkDescriptorSet descriptorSet = (VkDescriptorSet)VFLVkMirrorGet(_descriptorSet_id);
    uint64_t _descriptorUpdateTemplate_id; vfl_vk_r_u64(r, &_descriptorUpdateTemplate_id);
    VkDescriptorUpdateTemplate descriptorUpdateTemplate = (VkDescriptorUpdateTemplate)VFLVkMirrorGet(_descriptorUpdateTemplate_id);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkUpdateDescriptorSetWithTemplate");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkDescriptorSet, VkDescriptorUpdateTemplate, const void*))_fn)(device, descriptorSet, descriptorUpdateTemplate, pData); else VFLVkLogMissing("vkUpdateDescriptorSetWithTemplate");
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
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    void *pData = NULL;
    void *_fn = VFLVkGenLookup("vkCmdPushDescriptorSetWithTemplate");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkDescriptorUpdateTemplate, VkPipelineLayout, uint32_t, const void*))_fn)(commandBuffer, descriptorUpdateTemplate, layout, set, pData); else VFLVkLogMissing("vkCmdPushDescriptorSetWithTemplate");
    vfl_vk_w_u32(w, (uint32_t)_ret);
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
    VkSparseImageMemoryRequirements2 *pSparseMemoryRequirements = NULL;
    if (_pSparseMemoryRequirements_n) pSparseMemoryRequirements = calloc(_pSparseMemoryRequirements_n, sizeof(VkSparseImageMemoryRequirements2));
    void *_fn = VFLVkGenLookup("vkGetImageSparseMemoryRequirements2");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkImageSparseMemoryRequirementsInfo2*, uint32_t*, VkSparseImageMemoryRequirements2*))_fn)(device, &pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); else VFLVkLogMissing("vkGetImageSparseMemoryRequirements2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_w_bytes(w, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageMemoryRequirements2(w, &pSparseMemoryRequirements[_i]); }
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
    VkSparseImageMemoryRequirements2 *pSparseMemoryRequirements = NULL;
    if (_pSparseMemoryRequirements_n) pSparseMemoryRequirements = calloc(_pSparseMemoryRequirements_n, sizeof(VkSparseImageMemoryRequirements2));
    void *_fn = VFLVkGenLookup("vkGetDeviceImageSparseMemoryRequirements");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDeviceImageMemoryRequirements*, uint32_t*, VkSparseImageMemoryRequirements2*))_fn)(device, &pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); else VFLVkLogMissing("vkGetDeviceImageSparseMemoryRequirements");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pSparseMemoryRequirementCount) vfl_vk_w_bytes(w, pSparseMemoryRequirementCount, (uint32_t)sizeof(*pSparseMemoryRequirementCount));
    { uint32_t _n = (uint32_t)((*pSparseMemoryRequirementCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkSparseImageMemoryRequirements2(w, &pSparseMemoryRequirements[_i]); }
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
    VkSamplerYcbcrConversion pYcbcrConversion = (VkSamplerYcbcrConversion)VFLVkMirrorGet(_pYcbcrConversion_id);
    void *_fn = VFLVkGenLookup("vkCreateSamplerYcbcrConversion");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkSamplerYcbcrConversionCreateInfo*, const VkAllocationCallbacks*, VkSamplerYcbcrConversion*))_fn)(device, &pCreateInfo, &pAllocator, &pYcbcrConversion); else VFLVkLogMissing("vkCreateSamplerYcbcrConversion");
    if ((int)_ret < 0) VFLVkLogError("vkCreateSamplerYcbcrConversion", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkSamplerYcbcrConversion, const VkAllocationCallbacks*))_fn)(device, ycbcrConversion, &pAllocator); else VFLVkLogMissing("vkDestroySamplerYcbcrConversion");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetDeviceQueue2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pQueueInfo_present; vfl_vk_r_u32(r, &_pQueueInfo_present);
    VkDeviceQueueInfo2 pQueueInfo; memset(&pQueueInfo, 0, sizeof(pQueueInfo));
    if (_pQueueInfo_present) vfl_vk_unpack_VkDeviceQueueInfo2(r, &pQueueInfo);
    uint64_t _pQueue_id = 0; vfl_vk_r_u64(r, &_pQueue_id);
    VkQueue pQueue = (VkQueue)VFLVkMirrorGet(_pQueue_id);
    void *_fn = VFLVkGenLookup("vkGetDeviceQueue2");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkDeviceQueueInfo2*, VkQueue*))_fn)(device, &pQueueInfo, &pQueue); else VFLVkLogMissing("vkGetDeviceQueue2");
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
    VkCalibratedTimestampInfoKHR *pTimestampInfos = NULL;
    if (_pTimestampInfos_n) { pTimestampInfos = calloc(_pTimestampInfos_n, sizeof(VkCalibratedTimestampInfoKHR)); for (uint32_t _i = 0; _i < _pTimestampInfos_n; ++_i) vfl_vk_unpack_VkCalibratedTimestampInfoKHR(r, &pTimestampInfos[_i]); }
    uint32_t _pTimestamps_n; vfl_vk_r_u32(r, &_pTimestamps_n);
    uint64_t *pTimestamps = NULL;
    if (_pTimestamps_n) { pTimestamps = malloc(_pTimestamps_n * sizeof(uint64_t)); vfl_vk_r_bytes(r, pTimestamps, _pTimestamps_n * (uint32_t)sizeof(uint64_t)); }
    uint64_t _pMaxDeviation_v; vfl_vk_r_bytes(r, &_pMaxDeviation_v, (uint32_t)sizeof(_pMaxDeviation_v));
    uint64_t *pMaxDeviation = &_pMaxDeviation_v;
    void *_fn = VFLVkGenLookup("vkGetCalibratedTimestampsKHR");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, uint32_t, const VkCalibratedTimestampInfoKHR*, uint64_t*, uint64_t*))_fn)(device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation); else VFLVkLogMissing("vkGetCalibratedTimestampsKHR");
    if ((int)_ret < 0) VFLVkLogError("vkGetCalibratedTimestampsKHR", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pTimestamps) vfl_vk_w_bytes(w, pTimestamps, (uint32_t)sizeof(*pTimestamps));
    if (pMaxDeviation) vfl_vk_w_bytes(w, pMaxDeviation, (uint32_t)sizeof(*pMaxDeviation));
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
    VkRenderPass pRenderPass = (VkRenderPass)VFLVkMirrorGet(_pRenderPass_id);
    void *_fn = VFLVkGenLookup("vkCreateRenderPass2");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkRenderPassCreateInfo2*, const VkAllocationCallbacks*, VkRenderPass*))_fn)(device, &pCreateInfo, &pAllocator, &pRenderPass); else VFLVkLogMissing("vkCreateRenderPass2");
    if ((int)_ret < 0) VFLVkLogError("vkCreateRenderPass2", (int)_ret);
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
    uint64_t _pBuffers_ids[64]; VkBuffer _pBuffers_arr[64];
    if (_pBuffers_n > 64) _pBuffers_n = 64;
    for (uint32_t _i = 0; _i < _pBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pBuffers_ids[_i]); _pBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pBuffers_ids[_i]); }
    uint32_t _pOffsets_n; vfl_vk_r_u32(r, &_pOffsets_n);
    VkDeviceSize *pOffsets = NULL;
    if (_pOffsets_n) { pOffsets = malloc(_pOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pOffsets, _pOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    uint32_t _pSizes_n; vfl_vk_r_u32(r, &_pSizes_n);
    VkDeviceSize *pSizes = NULL;
    if (_pSizes_n) { pSizes = malloc(_pSizes_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pSizes, _pSizes_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdBindTransformFeedbackBuffersEXT");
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
    uint64_t _pCounterBuffers_ids[64]; VkBuffer _pCounterBuffers_arr[64];
    if (_pCounterBuffers_n > 64) _pCounterBuffers_n = 64;
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pCounterBuffers_ids[_i]); _pCounterBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pCounterBuffers_ids[_i]); }
    uint32_t _pCounterBufferOffsets_n; vfl_vk_r_u32(r, &_pCounterBufferOffsets_n);
    VkDeviceSize *pCounterBufferOffsets = NULL;
    if (_pCounterBufferOffsets_n) { pCounterBufferOffsets = malloc(_pCounterBufferOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pCounterBufferOffsets, _pCounterBufferOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdBeginTransformFeedbackEXT");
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
    uint64_t _pCounterBuffers_ids[64]; VkBuffer _pCounterBuffers_arr[64];
    if (_pCounterBuffers_n > 64) _pCounterBuffers_n = 64;
    for (uint32_t _i = 0; _i < _pCounterBuffers_n; ++_i) { vfl_vk_r_u64(r, &_pCounterBuffers_ids[_i]); _pCounterBuffers_arr[_i] = (VkBuffer)VFLVkMirrorGet(_pCounterBuffers_ids[_i]); }
    uint32_t _pCounterBufferOffsets_n; vfl_vk_r_u32(r, &_pCounterBufferOffsets_n);
    VkDeviceSize *pCounterBufferOffsets = NULL;
    if (_pCounterBufferOffsets_n) { pCounterBufferOffsets = malloc(_pCounterBufferOffsets_n * sizeof(VkDeviceSize)); vfl_vk_r_bytes(r, pCounterBufferOffsets, _pCounterBufferOffsets_n * (uint32_t)sizeof(VkDeviceSize)); }
    void *_fn = VFLVkGenLookup("vkCmdEndTransformFeedbackEXT");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, VkBuffer, VkDeviceSize, uint32_t, uint32_t))_fn)(commandBuffer, instanceCount, firstInstance, counterBuffer, counterBufferOffset, counterOffset, vertexStride); else VFLVkLogMissing("vkCmdDrawIndirectByteCountEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetBufferOpaqueCaptureAddress(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pInfo_present; vfl_vk_r_u32(r, &_pInfo_present);
    VkBufferDeviceAddressInfo pInfo; memset(&pInfo, 0, sizeof(pInfo));
    if (_pInfo_present) vfl_vk_unpack_VkBufferDeviceAddressInfo(r, &pInfo);
    void *_fn = VFLVkGenLookup("vkGetBufferOpaqueCaptureAddress");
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
    uint64_t _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((uint64_t(*)(VkDevice, const VkDeviceMemoryOpaqueCaptureAddressInfo*))_fn)(device, &pInfo); else VFLVkLogMissing("vkGetDeviceMemoryOpaqueCaptureAddress");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetLineStipple(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t lineStippleFactor; vfl_vk_r_bytes(r, &lineStippleFactor, (uint32_t)sizeof(lineStippleFactor));
    uint16_t lineStipplePattern; vfl_vk_r_bytes(r, &lineStipplePattern, (uint32_t)sizeof(lineStipplePattern));
    void *_fn = VFLVkGenLookup("vkCmdSetLineStipple");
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
    VkPhysicalDeviceToolProperties *pToolProperties = NULL;
    if (_pToolProperties_n) pToolProperties = calloc(_pToolProperties_n, sizeof(VkPhysicalDeviceToolProperties));
    void *_fn = VFLVkGenLookup("vkGetPhysicalDeviceToolProperties");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkPhysicalDevice, uint32_t*, VkPhysicalDeviceToolProperties*))_fn)(physicalDevice, pToolCount, pToolProperties); else VFLVkLogMissing("vkGetPhysicalDeviceToolProperties");
    if ((int)_ret < 0) VFLVkLogError("vkGetPhysicalDeviceToolProperties", (int)_ret);
    vfl_vk_w_u32(w, (uint32_t)_ret);
    if (pToolCount) vfl_vk_w_bytes(w, pToolCount, (uint32_t)sizeof(*pToolCount));
    { uint32_t _n = (uint32_t)((*pToolCount)); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_VkPhysicalDeviceToolProperties(w, &pToolProperties[_i]); }
}
static void vfl_vk_disp_vkCmdSetCullMode(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkCullModeFlags cullMode; vfl_vk_r_bytes(r, &cullMode, (uint32_t)sizeof(cullMode));
    void *_fn = VFLVkGenLookup("vkCmdSetCullMode");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkCullModeFlags))_fn)(commandBuffer, cullMode); else VFLVkLogMissing("vkCmdSetCullMode");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetFrontFace(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkFrontFace frontFace; vfl_vk_r_bytes(r, &frontFace, (uint32_t)sizeof(frontFace));
    void *_fn = VFLVkGenLookup("vkCmdSetFrontFace");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkFrontFace))_fn)(commandBuffer, frontFace); else VFLVkLogMissing("vkCmdSetFrontFace");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetPrimitiveTopology(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkPrimitiveTopology primitiveTopology; vfl_vk_r_bytes(r, &primitiveTopology, (uint32_t)sizeof(primitiveTopology));
    void *_fn = VFLVkGenLookup("vkCmdSetPrimitiveTopology");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPrimitiveTopology))_fn)(commandBuffer, primitiveTopology); else VFLVkLogMissing("vkCmdSetPrimitiveTopology");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetViewportWithCount(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t viewportCount; vfl_vk_r_bytes(r, &viewportCount, (uint32_t)sizeof(viewportCount));
    uint32_t _pViewports_n; vfl_vk_r_u32(r, &_pViewports_n);
    VkViewport *pViewports = NULL;
    if (_pViewports_n) { pViewports = calloc(_pViewports_n, sizeof(VkViewport)); for (uint32_t _i = 0; _i < _pViewports_n; ++_i) vfl_vk_unpack_VkViewport(r, &pViewports[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetViewportWithCount");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkViewport*))_fn)(commandBuffer, viewportCount, pViewports); else VFLVkLogMissing("vkCmdSetViewportWithCount");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetScissorWithCount(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t scissorCount; vfl_vk_r_bytes(r, &scissorCount, (uint32_t)sizeof(scissorCount));
    uint32_t _pScissors_n; vfl_vk_r_u32(r, &_pScissors_n);
    VkRect2D *pScissors = NULL;
    if (_pScissors_n) { pScissors = calloc(_pScissors_n, sizeof(VkRect2D)); for (uint32_t _i = 0; _i < _pScissors_n; ++_i) vfl_vk_unpack_VkRect2D(r, &pScissors[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetScissorWithCount");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkRect2D*))_fn)(commandBuffer, scissorCount, pScissors); else VFLVkLogMissing("vkCmdSetScissorWithCount");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBindVertexBuffers2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t firstBinding; vfl_vk_r_bytes(r, &firstBinding, (uint32_t)sizeof(firstBinding));
    uint32_t bindingCount; vfl_vk_r_bytes(r, &bindingCount, (uint32_t)sizeof(bindingCount));
    uint32_t _pBuffers_n; vfl_vk_r_u32(r, &_pBuffers_n);
    uint64_t _pBuffers_ids[64]; VkBuffer _pBuffers_arr[64];
    if (_pBuffers_n > 64) _pBuffers_n = 64;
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, uint32_t, const VkBuffer*, const VkDeviceSize*, const VkDeviceSize*, const VkDeviceSize*))_fn)(commandBuffer, firstBinding, bindingCount, _pBuffers_arr, pOffsets, pSizes, pStrides); else VFLVkLogMissing("vkCmdBindVertexBuffers2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthTestEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthTestEnable; vfl_vk_r_bytes(r, &depthTestEnable, (uint32_t)sizeof(depthTestEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthTestEnable");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthTestEnable); else VFLVkLogMissing("vkCmdSetDepthTestEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthWriteEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthWriteEnable; vfl_vk_r_bytes(r, &depthWriteEnable, (uint32_t)sizeof(depthWriteEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthWriteEnable");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthWriteEnable); else VFLVkLogMissing("vkCmdSetDepthWriteEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthCompareOp(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkCompareOp depthCompareOp; vfl_vk_r_bytes(r, &depthCompareOp, (uint32_t)sizeof(depthCompareOp));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthCompareOp");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkCompareOp))_fn)(commandBuffer, depthCompareOp); else VFLVkLogMissing("vkCmdSetDepthCompareOp");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthBoundsTestEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthBoundsTestEnable; vfl_vk_r_bytes(r, &depthBoundsTestEnable, (uint32_t)sizeof(depthBoundsTestEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthBoundsTestEnable");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthBoundsTestEnable); else VFLVkLogMissing("vkCmdSetDepthBoundsTestEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetStencilTestEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 stencilTestEnable; vfl_vk_r_bytes(r, &stencilTestEnable, (uint32_t)sizeof(stencilTestEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetStencilTestEnable");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkStencilFaceFlags, VkStencilOp, VkStencilOp, VkStencilOp, VkCompareOp))_fn)(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp); else VFLVkLogMissing("vkCmdSetStencilOp");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetRasterizerDiscardEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 rasterizerDiscardEnable; vfl_vk_r_bytes(r, &rasterizerDiscardEnable, (uint32_t)sizeof(rasterizerDiscardEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetRasterizerDiscardEnable");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, rasterizerDiscardEnable); else VFLVkLogMissing("vkCmdSetRasterizerDiscardEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetDepthBiasEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 depthBiasEnable; vfl_vk_r_bytes(r, &depthBiasEnable, (uint32_t)sizeof(depthBiasEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetDepthBiasEnable");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, depthBiasEnable); else VFLVkLogMissing("vkCmdSetDepthBiasEnable");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetPrimitiveRestartEnable(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    VkBool32 primitiveRestartEnable; vfl_vk_r_bytes(r, &primitiveRestartEnable, (uint32_t)sizeof(primitiveRestartEnable));
    void *_fn = VFLVkGenLookup("vkCmdSetPrimitiveRestartEnable");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkBool32))_fn)(commandBuffer, primitiveRestartEnable); else VFLVkLogMissing("vkCmdSetPrimitiveRestartEnable");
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
    VkPrivateDataSlot pPrivateDataSlot = (VkPrivateDataSlot)VFLVkMirrorGet(_pPrivateDataSlot_id);
    void *_fn = VFLVkGenLookup("vkCreatePrivateDataSlot");
    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;
    if (_fn) _ret = ((VkResult(*)(VkDevice, const VkPrivateDataSlotCreateInfo*, const VkAllocationCallbacks*, VkPrivateDataSlot*))_fn)(device, &pCreateInfo, &pAllocator, &pPrivateDataSlot); else VFLVkLogMissing("vkCreatePrivateDataSlot");
    if ((int)_ret < 0) VFLVkLogError("vkCreatePrivateDataSlot", (int)_ret);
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkPrivateDataSlot, const VkAllocationCallbacks*))_fn)(device, privateDataSlot, &pAllocator); else VFLVkLogMissing("vkDestroyPrivateDataSlot");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkResolveImageInfo2*))_fn)(commandBuffer, &pResolveImageInfo); else VFLVkLogMissing("vkCmdResolveImage2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdSetVertexInputEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t vertexBindingDescriptionCount; vfl_vk_r_bytes(r, &vertexBindingDescriptionCount, (uint32_t)sizeof(vertexBindingDescriptionCount));
    uint32_t _pVertexBindingDescriptions_n; vfl_vk_r_u32(r, &_pVertexBindingDescriptions_n);
    VkVertexInputBindingDescription2EXT *pVertexBindingDescriptions = NULL;
    if (_pVertexBindingDescriptions_n) { pVertexBindingDescriptions = calloc(_pVertexBindingDescriptions_n, sizeof(VkVertexInputBindingDescription2EXT)); for (uint32_t _i = 0; _i < _pVertexBindingDescriptions_n; ++_i) vfl_vk_unpack_VkVertexInputBindingDescription2EXT(r, &pVertexBindingDescriptions[_i]); }
    uint32_t vertexAttributeDescriptionCount; vfl_vk_r_bytes(r, &vertexAttributeDescriptionCount, (uint32_t)sizeof(vertexAttributeDescriptionCount));
    uint32_t _pVertexAttributeDescriptions_n; vfl_vk_r_u32(r, &_pVertexAttributeDescriptions_n);
    VkVertexInputAttributeDescription2EXT *pVertexAttributeDescriptions = NULL;
    if (_pVertexAttributeDescriptions_n) { pVertexAttributeDescriptions = calloc(_pVertexAttributeDescriptions_n, sizeof(VkVertexInputAttributeDescription2EXT)); for (uint32_t _i = 0; _i < _pVertexAttributeDescriptions_n; ++_i) vfl_vk_unpack_VkVertexInputAttributeDescription2EXT(r, &pVertexAttributeDescriptions[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdSetVertexInputEXT");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, uint32_t, const VkVertexInputBindingDescription2EXT*, uint32_t, const VkVertexInputAttributeDescription2EXT*))_fn)(commandBuffer, vertexBindingDescriptionCount, pVertexBindingDescriptions, vertexAttributeDescriptionCount, pVertexAttributeDescriptions); else VFLVkLogMissing("vkCmdSetVertexInputEXT");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkEvent, VkPipelineStageFlags2))_fn)(commandBuffer, event, stageMask); else VFLVkLogMissing("vkCmdResetEvent2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdWaitEvents2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t eventCount; vfl_vk_r_bytes(r, &eventCount, (uint32_t)sizeof(eventCount));
    uint32_t _pEvents_n; vfl_vk_r_u32(r, &_pEvents_n);
    uint64_t _pEvents_ids[64]; VkEvent _pEvents_arr[64];
    if (_pEvents_n > 64) _pEvents_n = 64;
    for (uint32_t _i = 0; _i < _pEvents_n; ++_i) { vfl_vk_r_u64(r, &_pEvents_ids[_i]); _pEvents_arr[_i] = (VkEvent)VFLVkMirrorGet(_pEvents_ids[_i]); }
    uint32_t _pDependencyInfos_n; vfl_vk_r_u32(r, &_pDependencyInfos_n);
    VkDependencyInfo *pDependencyInfos = NULL;
    if (_pDependencyInfos_n) { pDependencyInfos = calloc(_pDependencyInfos_n, sizeof(VkDependencyInfo)); for (uint32_t _i = 0; _i < _pDependencyInfos_n; ++_i) vfl_vk_unpack_VkDependencyInfo(r, &pDependencyInfos[_i]); }
    void *_fn = VFLVkGenLookup("vkCmdWaitEvents2");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkDependencyInfo*))_fn)(commandBuffer, &pDependencyInfo); else VFLVkLogMissing("vkCmdPipelineBarrier2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkQueueSubmit2(VflVkReader *r, VflVkWriter *w) {
    uint64_t _queue_id; vfl_vk_r_u64(r, &_queue_id);
    VkQueue queue = (VkQueue)VFLVkMirrorGet(_queue_id);
    uint32_t submitCount; vfl_vk_r_bytes(r, &submitCount, (uint32_t)sizeof(submitCount));
    uint32_t _pSubmits_n; vfl_vk_r_u32(r, &_pSubmits_n);
    VkSubmitInfo2 *pSubmits = NULL;
    if (_pSubmits_n) { pSubmits = calloc(_pSubmits_n, sizeof(VkSubmitInfo2)); for (uint32_t _i = 0; _i < _pSubmits_n; ++_i) vfl_vk_unpack_VkSubmitInfo2(r, &pSubmits[_i]); }
    uint64_t _fence_id; vfl_vk_r_u64(r, &_fence_id);
    VkFence fence = (VkFence)VFLVkMirrorGet(_fence_id);
    void *_fn = VFLVkGenLookup("vkQueueSubmit2");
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
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, VkPipelineStageFlags2, VkQueryPool, uint32_t))_fn)(commandBuffer, stage, queryPool, query); else VFLVkLogMissing("vkCmdWriteTimestamp2");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdBeginRendering(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    uint32_t _pRenderingInfo_present; vfl_vk_r_u32(r, &_pRenderingInfo_present);
    VkRenderingInfo pRenderingInfo; memset(&pRenderingInfo, 0, sizeof(pRenderingInfo));
    if (_pRenderingInfo_present) vfl_vk_unpack_VkRenderingInfo(r, &pRenderingInfo);
    void *_fn = VFLVkGenLookup("vkCmdBeginRendering");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer, const VkRenderingInfo*))_fn)(commandBuffer, &pRenderingInfo); else VFLVkLogMissing("vkCmdBeginRendering");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkCmdEndRendering(VflVkReader *r, VflVkWriter *w) {
    uint64_t _commandBuffer_id; vfl_vk_r_u64(r, &_commandBuffer_id);
    VkCommandBuffer commandBuffer = (VkCommandBuffer)VFLVkMirrorGet(_commandBuffer_id);
    void *_fn = VFLVkGenLookup("vkCmdEndRendering");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkCommandBuffer))_fn)(commandBuffer); else VFLVkLogMissing("vkCmdEndRendering");
    vfl_vk_w_u32(w, (uint32_t)_ret);
}
static void vfl_vk_disp_vkGetShaderModuleIdentifierEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint64_t _shaderModule_id; vfl_vk_r_u64(r, &_shaderModule_id);
    VkShaderModule shaderModule = (VkShaderModule)VFLVkMirrorGet(_shaderModule_id);
    uint32_t _pIdentifier_present; vfl_vk_r_u32(r, &_pIdentifier_present);
    VkShaderModuleIdentifierEXT pIdentifier; memset(&pIdentifier, 0, sizeof(pIdentifier));
    if (_pIdentifier_present) vfl_vk_unpack_VkShaderModuleIdentifierEXT(r, &pIdentifier);
    void *_fn = VFLVkGenLookup("vkGetShaderModuleIdentifierEXT");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, VkShaderModule, VkShaderModuleIdentifierEXT*))_fn)(device, shaderModule, &pIdentifier); else VFLVkLogMissing("vkGetShaderModuleIdentifierEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkShaderModuleIdentifierEXT(w, &pIdentifier);
}
static void vfl_vk_disp_vkGetShaderModuleCreateInfoIdentifierEXT(VflVkReader *r, VflVkWriter *w) {
    uint64_t _device_id; vfl_vk_r_u64(r, &_device_id);
    VkDevice device = (VkDevice)VFLVkMirrorGet(_device_id);
    uint32_t _pCreateInfo_present; vfl_vk_r_u32(r, &_pCreateInfo_present);
    VkShaderModuleCreateInfo pCreateInfo; memset(&pCreateInfo, 0, sizeof(pCreateInfo));
    if (_pCreateInfo_present) vfl_vk_unpack_VkShaderModuleCreateInfo(r, &pCreateInfo);
    uint32_t _pIdentifier_present; vfl_vk_r_u32(r, &_pIdentifier_present);
    VkShaderModuleIdentifierEXT pIdentifier; memset(&pIdentifier, 0, sizeof(pIdentifier));
    if (_pIdentifier_present) vfl_vk_unpack_VkShaderModuleIdentifierEXT(r, &pIdentifier);
    void *_fn = VFLVkGenLookup("vkGetShaderModuleCreateInfoIdentifierEXT");
    VkResult _ret = VK_SUCCESS;
    if (_fn) ((void(*)(VkDevice, const VkShaderModuleCreateInfo*, VkShaderModuleIdentifierEXT*))_fn)(device, &pCreateInfo, &pIdentifier); else VFLVkLogMissing("vkGetShaderModuleCreateInfoIdentifierEXT");
    vfl_vk_w_u32(w, (uint32_t)_ret);
    vfl_vk_w_u32(w, 1); vfl_vk_pack_VkShaderModuleIdentifierEXT(w, &pIdentifier);
}
typedef void (*VFLVkGenDispFn)(VflVkReader *, VflVkWriter *);
const VFLVkGenDispFn g_vk_gen_dispatch[] = {
    vfl_vk_disp_vkEnumerateDeviceLayerProperties,
    vfl_vk_disp_vkMapMemory,
    vfl_vk_disp_vkUnmapMemory,
    vfl_vk_disp_vkFlushMappedMemoryRanges,
    vfl_vk_disp_vkInvalidateMappedMemoryRanges,
    vfl_vk_disp_vkGetDeviceMemoryCommitment,
    vfl_vk_disp_vkGetBufferMemoryRequirements,
    vfl_vk_disp_vkBindBufferMemory,
    vfl_vk_disp_vkGetImageSparseMemoryRequirements,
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
    vfl_vk_disp_vkResetCommandPool,
    vfl_vk_disp_vkResetCommandBuffer,
    vfl_vk_disp_vkCmdBindPipeline,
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
    vfl_vk_disp_vkCmdDrawIndirect,
    vfl_vk_disp_vkCmdDrawIndexedIndirect,
    vfl_vk_disp_vkCmdDispatch,
    vfl_vk_disp_vkCmdDispatchIndirect,
    vfl_vk_disp_vkCmdCopyBuffer,
    vfl_vk_disp_vkCmdCopyImage,
    vfl_vk_disp_vkCmdBlitImage,
    vfl_vk_disp_vkCmdCopyBufferToImage,
    vfl_vk_disp_vkCmdCopyImageToBuffer,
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
    vfl_vk_disp_vkGetPhysicalDeviceFeatures2,
    vfl_vk_disp_vkGetPhysicalDeviceProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceFormatProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceImageFormatProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceQueueFamilyProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceMemoryProperties2,
    vfl_vk_disp_vkGetPhysicalDeviceSparseImageFormatProperties2,
    vfl_vk_disp_vkTrimCommandPool,
    vfl_vk_disp_vkGetPhysicalDeviceExternalBufferProperties,
    vfl_vk_disp_vkGetPhysicalDeviceExternalSemaphoreProperties,
    vfl_vk_disp_vkGetPhysicalDeviceExternalFenceProperties,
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
    vfl_vk_disp_vkGetBufferOpaqueCaptureAddress,
    vfl_vk_disp_vkGetBufferDeviceAddress,
    vfl_vk_disp_vkGetDeviceMemoryOpaqueCaptureAddress,
    vfl_vk_disp_vkCmdSetLineStipple,
    vfl_vk_disp_vkGetPhysicalDeviceToolProperties,
    vfl_vk_disp_vkCmdSetCullMode,
    vfl_vk_disp_vkCmdSetFrontFace,
    vfl_vk_disp_vkCmdSetPrimitiveTopology,
    vfl_vk_disp_vkCmdSetViewportWithCount,
    vfl_vk_disp_vkCmdSetScissorWithCount,
    vfl_vk_disp_vkCmdBindVertexBuffers2,
    vfl_vk_disp_vkCmdSetDepthTestEnable,
    vfl_vk_disp_vkCmdSetDepthWriteEnable,
    vfl_vk_disp_vkCmdSetDepthCompareOp,
    vfl_vk_disp_vkCmdSetDepthBoundsTestEnable,
    vfl_vk_disp_vkCmdSetStencilTestEnable,
    vfl_vk_disp_vkCmdSetStencilOp,
    vfl_vk_disp_vkCmdSetRasterizerDiscardEnable,
    vfl_vk_disp_vkCmdSetDepthBiasEnable,
    vfl_vk_disp_vkCmdSetPrimitiveRestartEnable,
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
    vfl_vk_disp_vkCmdSetVertexInputEXT,
    vfl_vk_disp_vkCmdSetEvent2,
    vfl_vk_disp_vkCmdResetEvent2,
    vfl_vk_disp_vkCmdWaitEvents2,
    vfl_vk_disp_vkCmdPipelineBarrier2,
    vfl_vk_disp_vkQueueSubmit2,
    vfl_vk_disp_vkCmdWriteTimestamp2,
    vfl_vk_disp_vkCmdBeginRendering,
    vfl_vk_disp_vkCmdEndRendering,
    vfl_vk_disp_vkGetShaderModuleIdentifierEXT,
    vfl_vk_disp_vkGetShaderModuleCreateInfoIdentifierEXT,
};
const uint32_t g_vk_gen_dispatch_count = sizeof(g_vk_gen_dispatch) / sizeof(g_vk_gen_dispatch[0]);
