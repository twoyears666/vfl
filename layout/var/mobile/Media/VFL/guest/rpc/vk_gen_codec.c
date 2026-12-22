/* Auto-generated Vulkan struct codec - DO NOT EDIT */
#include "vk_marshal.h"
#include "vulkan_core.h"

/* pNext 链 */
static void vfl_vk_pack_pnext(VflVkWriter *w, const void *pnext);
static void *vfl_vk_unpack_pnext(VflVkReader *r);

static void vfl_vk_pack_VkOffset2D(VflVkWriter *w, const VkOffset2D *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkOffset2D(VflVkReader *r, VkOffset2D *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkOffset3D(VflVkWriter *w, const VkOffset3D *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkOffset3D(VflVkReader *r, VkOffset3D *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExtent2D(VflVkWriter *w, const VkExtent2D *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExtent2D(VflVkReader *r, VkExtent2D *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExtent3D(VflVkWriter *w, const VkExtent3D *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExtent3D(VflVkReader *r, VkExtent3D *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkViewport(VflVkWriter *w, const VkViewport *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkViewport(VflVkReader *r, VkViewport *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRect2D(VflVkWriter *w, const VkRect2D *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRect2D(VflVkReader *r, VkRect2D *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClearRect(VflVkWriter *w, const VkClearRect *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClearRect(VflVkReader *r, VkClearRect *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkComponentMapping(VflVkWriter *w, const VkComponentMapping *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkComponentMapping(VflVkReader *r, VkComponentMapping *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceProperties(VflVkWriter *w, const VkPhysicalDeviceProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceProperties(VflVkReader *r, VkPhysicalDeviceProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExtensionProperties(VflVkWriter *w, const VkExtensionProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExtensionProperties(VflVkReader *r, VkExtensionProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkLayerProperties(VflVkWriter *w, const VkLayerProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkLayerProperties(VflVkReader *r, VkLayerProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkApplicationInfo(VflVkWriter *w, const VkApplicationInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pApplicationName ? (uint32_t)strlen((const char*)s->pApplicationName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pApplicationName, _n); }
    { uint32_t _n = s->pEngineName ? (uint32_t)strlen((const char*)s->pEngineName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pEngineName, _n); }
}

static void vfl_vk_unpack_VkApplicationInfo(VflVkReader *r, VkApplicationInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pApplicationName = _p; } else s->pApplicationName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pEngineName = _p; } else s->pEngineName = NULL; }
}
static void vfl_vk_pack_VkAllocationCallbacks(VflVkWriter *w, const VkAllocationCallbacks *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkAllocationCallbacks(VflVkReader *r, VkAllocationCallbacks *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDeviceQueueCreateInfo(VflVkWriter *w, const VkDeviceQueueCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->queueCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueuePriorities) vfl_vk_w_bytes(w, s->pQueuePriorities, _n * (uint32_t)sizeof(*s->pQueuePriorities)); }
}

static void vfl_vk_unpack_VkDeviceQueueCreateInfo(VflVkReader *r, VkDeviceQueueCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueuePriorities)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueuePriorities)); s->pQueuePriorities = _p; } else s->pQueuePriorities = NULL; }
}
static void vfl_vk_pack_VkDeviceCreateInfo(VflVkWriter *w, const VkDeviceCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->queueCreateInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueueCreateInfos) vfl_vk_w_bytes(w, s->pQueueCreateInfos, _n * (uint32_t)sizeof(*s->pQueueCreateInfos)); }
    { uint32_t _n = (uint32_t)(s->enabledLayerCount); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) { const char *_s = s->ppEnabledLayerNames ? s->ppEnabledLayerNames[_i] : NULL; uint32_t _l = _s ? (uint32_t)strlen(_s) + 1 : 0; vfl_vk_w_u32(w, _l); if (_l) vfl_vk_w_bytes(w, _s, _l); } }
    { uint32_t _n = (uint32_t)(s->enabledExtensionCount); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) { const char *_s = s->ppEnabledExtensionNames ? s->ppEnabledExtensionNames[_i] : NULL; uint32_t _l = _s ? (uint32_t)strlen(_s) + 1 : 0; vfl_vk_w_u32(w, _l); if (_l) vfl_vk_w_bytes(w, _s, _l); } }
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDeviceCreateInfo(VflVkReader *r, VkDeviceCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueueCreateInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueueCreateInfos)); s->pQueueCreateInfos = _p; } else s->pQueueCreateInfos = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char **_arr = calloc(_n, sizeof(char *)); for (uint32_t _i = 0; _i < _n; ++_i) { uint32_t _l; vfl_vk_r_u32(r, &_l); if (_l) { char *_s = malloc(_l); vfl_vk_r_bytes(r, _s, _l); _arr[_i] = _s; } } s->ppEnabledLayerNames = (const char *const *)_arr; } else s->ppEnabledLayerNames = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char **_arr = calloc(_n, sizeof(char *)); for (uint32_t _i = 0; _i < _n; ++_i) { uint32_t _l; vfl_vk_r_u32(r, &_l); if (_l) { char *_s = malloc(_l); vfl_vk_r_bytes(r, _s, _l); _arr[_i] = _s; } } s->ppEnabledExtensionNames = (const char *const *)_arr; } else s->ppEnabledExtensionNames = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkInstanceCreateInfo(VflVkWriter *w, const VkInstanceCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->enabledLayerCount); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) { const char *_s = s->ppEnabledLayerNames ? s->ppEnabledLayerNames[_i] : NULL; uint32_t _l = _s ? (uint32_t)strlen(_s) + 1 : 0; vfl_vk_w_u32(w, _l); if (_l) vfl_vk_w_bytes(w, _s, _l); } }
    { uint32_t _n = (uint32_t)(s->enabledExtensionCount); vfl_vk_w_u32(w, _n); for (uint32_t _i = 0; _i < _n; ++_i) { const char *_s = s->ppEnabledExtensionNames ? s->ppEnabledExtensionNames[_i] : NULL; uint32_t _l = _s ? (uint32_t)strlen(_s) + 1 : 0; vfl_vk_w_u32(w, _l); if (_l) vfl_vk_w_bytes(w, _s, _l); } }
}

static void vfl_vk_unpack_VkInstanceCreateInfo(VflVkReader *r, VkInstanceCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char **_arr = calloc(_n, sizeof(char *)); for (uint32_t _i = 0; _i < _n; ++_i) { uint32_t _l; vfl_vk_r_u32(r, &_l); if (_l) { char *_s = malloc(_l); vfl_vk_r_bytes(r, _s, _l); _arr[_i] = _s; } } s->ppEnabledLayerNames = (const char *const *)_arr; } else s->ppEnabledLayerNames = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char **_arr = calloc(_n, sizeof(char *)); for (uint32_t _i = 0; _i < _n; ++_i) { uint32_t _l; vfl_vk_r_u32(r, &_l); if (_l) { char *_s = malloc(_l); vfl_vk_r_bytes(r, _s, _l); _arr[_i] = _s; } } s->ppEnabledExtensionNames = (const char *const *)_arr; } else s->ppEnabledExtensionNames = NULL; }
}
static void vfl_vk_pack_VkQueueFamilyProperties(VflVkWriter *w, const VkQueueFamilyProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkQueueFamilyProperties(VflVkReader *r, VkQueueFamilyProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryProperties(VflVkWriter *w, const VkPhysicalDeviceMemoryProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryProperties(VflVkReader *r, VkPhysicalDeviceMemoryProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryAllocateInfo(VflVkWriter *w, const VkMemoryAllocateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryAllocateInfo(VflVkReader *r, VkMemoryAllocateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryRequirements(VflVkWriter *w, const VkMemoryRequirements *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryRequirements(VflVkReader *r, VkMemoryRequirements *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSparseImageFormatProperties(VflVkWriter *w, const VkSparseImageFormatProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSparseImageFormatProperties(VflVkReader *r, VkSparseImageFormatProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSparseImageMemoryRequirements(VflVkWriter *w, const VkSparseImageMemoryRequirements *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSparseImageMemoryRequirements(VflVkReader *r, VkSparseImageMemoryRequirements *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryType(VflVkWriter *w, const VkMemoryType *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryType(VflVkReader *r, VkMemoryType *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryHeap(VflVkWriter *w, const VkMemoryHeap *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryHeap(VflVkReader *r, VkMemoryHeap *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMappedMemoryRange(VflVkWriter *w, const VkMappedMemoryRange *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMappedMemoryRange(VflVkReader *r, VkMappedMemoryRange *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFormatProperties(VflVkWriter *w, const VkFormatProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkFormatProperties(VflVkReader *r, VkFormatProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageFormatProperties(VflVkWriter *w, const VkImageFormatProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageFormatProperties(VflVkReader *r, VkImageFormatProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorBufferInfo(VflVkWriter *w, const VkDescriptorBufferInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorBufferInfo(VflVkReader *r, VkDescriptorBufferInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorImageInfo(VflVkWriter *w, const VkDescriptorImageInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorImageInfo(VflVkReader *r, VkDescriptorImageInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkWriteDescriptorSet(VflVkWriter *w, const VkWriteDescriptorSet *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->descriptorCount); vfl_vk_w_u32(w, _n); if (_n && s->pImageInfo) vfl_vk_w_bytes(w, s->pImageInfo, _n * (uint32_t)sizeof(*s->pImageInfo)); }
    { uint32_t _n = (uint32_t)(s->descriptorCount); vfl_vk_w_u32(w, _n); if (_n && s->pBufferInfo) vfl_vk_w_bytes(w, s->pBufferInfo, _n * (uint32_t)sizeof(*s->pBufferInfo)); }
    { uint32_t _n = (uint32_t)(s->descriptorCount); vfl_vk_w_u32(w, _n); if (_n && s->pTexelBufferView) vfl_vk_w_bytes(w, s->pTexelBufferView, _n * (uint32_t)sizeof(*s->pTexelBufferView)); }
}

static void vfl_vk_unpack_VkWriteDescriptorSet(VflVkReader *r, VkWriteDescriptorSet *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImageInfo)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImageInfo)); s->pImageInfo = _p; } else s->pImageInfo = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBufferInfo)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBufferInfo)); s->pBufferInfo = _p; } else s->pBufferInfo = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTexelBufferView)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTexelBufferView)); s->pTexelBufferView = _p; } else s->pTexelBufferView = NULL; }
}
static void vfl_vk_pack_VkCopyDescriptorSet(VflVkWriter *w, const VkCopyDescriptorSet *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyDescriptorSet(VflVkReader *r, VkCopyDescriptorSet *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferCreateInfo(VflVkWriter *w, const VkBufferCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->queueFamilyIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueueFamilyIndices) vfl_vk_w_bytes(w, s->pQueueFamilyIndices, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); }
}

static void vfl_vk_unpack_VkBufferCreateInfo(VflVkReader *r, VkBufferCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueueFamilyIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); s->pQueueFamilyIndices = _p; } else s->pQueueFamilyIndices = NULL; }
}
static void vfl_vk_pack_VkBufferViewCreateInfo(VflVkWriter *w, const VkBufferViewCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferViewCreateInfo(VflVkReader *r, VkBufferViewCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageSubresource(VflVkWriter *w, const VkImageSubresource *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageSubresource(VflVkReader *r, VkImageSubresource *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageSubresourceLayers(VflVkWriter *w, const VkImageSubresourceLayers *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageSubresourceLayers(VflVkReader *r, VkImageSubresourceLayers *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageSubresourceRange(VflVkWriter *w, const VkImageSubresourceRange *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageSubresourceRange(VflVkReader *r, VkImageSubresourceRange *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryBarrier(VflVkWriter *w, const VkMemoryBarrier *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryBarrier(VflVkReader *r, VkMemoryBarrier *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferMemoryBarrier(VflVkWriter *w, const VkBufferMemoryBarrier *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferMemoryBarrier(VflVkReader *r, VkBufferMemoryBarrier *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageMemoryBarrier(VflVkWriter *w, const VkImageMemoryBarrier *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageMemoryBarrier(VflVkReader *r, VkImageMemoryBarrier *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageCreateInfo(VflVkWriter *w, const VkImageCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->queueFamilyIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueueFamilyIndices) vfl_vk_w_bytes(w, s->pQueueFamilyIndices, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); }
}

static void vfl_vk_unpack_VkImageCreateInfo(VflVkReader *r, VkImageCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueueFamilyIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); s->pQueueFamilyIndices = _p; } else s->pQueueFamilyIndices = NULL; }
}
static void vfl_vk_pack_VkSubresourceLayout(VflVkWriter *w, const VkSubresourceLayout *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubresourceLayout(VflVkReader *r, VkSubresourceLayout *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageViewCreateInfo(VflVkWriter *w, const VkImageViewCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewCreateInfo(VflVkReader *r, VkImageViewCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferCopy(VflVkWriter *w, const VkBufferCopy *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferCopy(VflVkReader *r, VkBufferCopy *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSparseMemoryBind(VflVkWriter *w, const VkSparseMemoryBind *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSparseMemoryBind(VflVkReader *r, VkSparseMemoryBind *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSparseImageMemoryBind(VflVkWriter *w, const VkSparseImageMemoryBind *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSparseImageMemoryBind(VflVkReader *r, VkSparseImageMemoryBind *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSparseBufferMemoryBindInfo(VflVkWriter *w, const VkSparseBufferMemoryBindInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->bindCount); vfl_vk_w_u32(w, _n); if (_n && s->pBinds) vfl_vk_w_bytes(w, s->pBinds, _n * (uint32_t)sizeof(*s->pBinds)); }
}

static void vfl_vk_unpack_VkSparseBufferMemoryBindInfo(VflVkReader *r, VkSparseBufferMemoryBindInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBinds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBinds)); s->pBinds = _p; } else s->pBinds = NULL; }
}
static void vfl_vk_pack_VkSparseImageOpaqueMemoryBindInfo(VflVkWriter *w, const VkSparseImageOpaqueMemoryBindInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->bindCount); vfl_vk_w_u32(w, _n); if (_n && s->pBinds) vfl_vk_w_bytes(w, s->pBinds, _n * (uint32_t)sizeof(*s->pBinds)); }
}

static void vfl_vk_unpack_VkSparseImageOpaqueMemoryBindInfo(VflVkReader *r, VkSparseImageOpaqueMemoryBindInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBinds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBinds)); s->pBinds = _p; } else s->pBinds = NULL; }
}
static void vfl_vk_pack_VkSparseImageMemoryBindInfo(VflVkWriter *w, const VkSparseImageMemoryBindInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->bindCount); vfl_vk_w_u32(w, _n); if (_n && s->pBinds) vfl_vk_w_bytes(w, s->pBinds, _n * (uint32_t)sizeof(*s->pBinds)); }
}

static void vfl_vk_unpack_VkSparseImageMemoryBindInfo(VflVkReader *r, VkSparseImageMemoryBindInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBinds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBinds)); s->pBinds = _p; } else s->pBinds = NULL; }
}
static void vfl_vk_pack_VkBindSparseInfo(VflVkWriter *w, const VkBindSparseInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->waitSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pWaitSemaphores) vfl_vk_w_bytes(w, s->pWaitSemaphores, _n * (uint32_t)sizeof(*s->pWaitSemaphores)); }
    { uint32_t _n = (uint32_t)(s->bufferBindCount); vfl_vk_w_u32(w, _n); if (_n && s->pBufferBinds) vfl_vk_w_bytes(w, s->pBufferBinds, _n * (uint32_t)sizeof(*s->pBufferBinds)); }
    { uint32_t _n = (uint32_t)(s->imageOpaqueBindCount); vfl_vk_w_u32(w, _n); if (_n && s->pImageOpaqueBinds) vfl_vk_w_bytes(w, s->pImageOpaqueBinds, _n * (uint32_t)sizeof(*s->pImageOpaqueBinds)); }
    { uint32_t _n = (uint32_t)(s->imageBindCount); vfl_vk_w_u32(w, _n); if (_n && s->pImageBinds) vfl_vk_w_bytes(w, s->pImageBinds, _n * (uint32_t)sizeof(*s->pImageBinds)); }
    { uint32_t _n = (uint32_t)(s->signalSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pSignalSemaphores) vfl_vk_w_bytes(w, s->pSignalSemaphores, _n * (uint32_t)sizeof(*s->pSignalSemaphores)); }
}

static void vfl_vk_unpack_VkBindSparseInfo(VflVkReader *r, VkBindSparseInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pWaitSemaphores)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pWaitSemaphores)); s->pWaitSemaphores = _p; } else s->pWaitSemaphores = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBufferBinds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBufferBinds)); s->pBufferBinds = _p; } else s->pBufferBinds = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImageOpaqueBinds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImageOpaqueBinds)); s->pImageOpaqueBinds = _p; } else s->pImageOpaqueBinds = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImageBinds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImageBinds)); s->pImageBinds = _p; } else s->pImageBinds = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSignalSemaphores)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSignalSemaphores)); s->pSignalSemaphores = _p; } else s->pSignalSemaphores = NULL; }
}
static void vfl_vk_pack_VkImageCopy(VflVkWriter *w, const VkImageCopy *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageCopy(VflVkReader *r, VkImageCopy *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageBlit(VflVkWriter *w, const VkImageBlit *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageBlit(VflVkReader *r, VkImageBlit *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferImageCopy(VflVkWriter *w, const VkBufferImageCopy *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferImageCopy(VflVkReader *r, VkBufferImageCopy *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageResolve(VflVkWriter *w, const VkImageResolve *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageResolve(VflVkReader *r, VkImageResolve *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkShaderModuleCreateInfo(VflVkWriter *w, const VkShaderModuleCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkShaderModuleCreateInfo(VflVkReader *r, VkShaderModuleCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDescriptorSetLayoutBinding(VflVkWriter *w, const VkDescriptorSetLayoutBinding *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->descriptorCount); vfl_vk_w_u32(w, _n); if (_n && s->pImmutableSamplers) vfl_vk_w_bytes(w, s->pImmutableSamplers, _n * (uint32_t)sizeof(*s->pImmutableSamplers)); }
}

static void vfl_vk_unpack_VkDescriptorSetLayoutBinding(VflVkReader *r, VkDescriptorSetLayoutBinding *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImmutableSamplers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImmutableSamplers)); s->pImmutableSamplers = _p; } else s->pImmutableSamplers = NULL; }
}
static void vfl_vk_pack_VkDescriptorSetLayoutCreateInfo(VflVkWriter *w, const VkDescriptorSetLayoutCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->bindingCount); vfl_vk_w_u32(w, _n); if (_n && s->pBindings) vfl_vk_w_bytes(w, s->pBindings, _n * (uint32_t)sizeof(*s->pBindings)); }
}

static void vfl_vk_unpack_VkDescriptorSetLayoutCreateInfo(VflVkReader *r, VkDescriptorSetLayoutCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBindings)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBindings)); s->pBindings = _p; } else s->pBindings = NULL; }
}
static void vfl_vk_pack_VkDescriptorPoolSize(VflVkWriter *w, const VkDescriptorPoolSize *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorPoolSize(VflVkReader *r, VkDescriptorPoolSize *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorPoolCreateInfo(VflVkWriter *w, const VkDescriptorPoolCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->poolSizeCount); vfl_vk_w_u32(w, _n); if (_n && s->pPoolSizes) vfl_vk_w_bytes(w, s->pPoolSizes, _n * (uint32_t)sizeof(*s->pPoolSizes)); }
}

static void vfl_vk_unpack_VkDescriptorPoolCreateInfo(VflVkReader *r, VkDescriptorPoolCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPoolSizes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPoolSizes)); s->pPoolSizes = _p; } else s->pPoolSizes = NULL; }
}
static void vfl_vk_pack_VkDescriptorSetAllocateInfo(VflVkWriter *w, const VkDescriptorSetAllocateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->descriptorSetCount); vfl_vk_w_u32(w, _n); if (_n && s->pSetLayouts) vfl_vk_w_bytes(w, s->pSetLayouts, _n * (uint32_t)sizeof(*s->pSetLayouts)); }
}

static void vfl_vk_unpack_VkDescriptorSetAllocateInfo(VflVkReader *r, VkDescriptorSetAllocateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSetLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSetLayouts)); s->pSetLayouts = _p; } else s->pSetLayouts = NULL; }
}
static void vfl_vk_pack_VkSpecializationMapEntry(VflVkWriter *w, const VkSpecializationMapEntry *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSpecializationMapEntry(VflVkReader *r, VkSpecializationMapEntry *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSpecializationInfo(VflVkWriter *w, const VkSpecializationInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->mapEntryCount); vfl_vk_w_u32(w, _n); if (_n && s->pMapEntries) vfl_vk_w_bytes(w, s->pMapEntries, _n * (uint32_t)sizeof(*s->pMapEntries)); }
    { uint32_t _n = (uint32_t)(s->dataSize); vfl_vk_w_u32(w, _n); if (_n && s->pData) vfl_vk_w_bytes(w, s->pData, _n * (uint32_t)sizeof(*s->pData)); }
}

static void vfl_vk_unpack_VkSpecializationInfo(VflVkReader *r, VkSpecializationInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pMapEntries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pMapEntries)); s->pMapEntries = _p; } else s->pMapEntries = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pData)); s->pData = _p; } else s->pData = NULL; }
}
static void vfl_vk_pack_VkPipelineShaderStageCreateInfo(VflVkWriter *w, const VkPipelineShaderStageCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pName ? (uint32_t)strlen((const char*)s->pName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pName, _n); }
    { uint32_t _n = s->pName ? (uint32_t)strlen((const char*)s->pName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pName, _n); }
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkPipelineShaderStageCreateInfo(VflVkReader *r, VkPipelineShaderStageCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pName = _p; } else s->pName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pName = _p; } else s->pName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkComputePipelineCreateInfo(VflVkWriter *w, const VkComputePipelineCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkComputePipelineCreateInfo(VflVkReader *r, VkComputePipelineCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVertexInputBindingDescription(VflVkWriter *w, const VkVertexInputBindingDescription *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVertexInputBindingDescription(VflVkReader *r, VkVertexInputBindingDescription *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVertexInputAttributeDescription(VflVkWriter *w, const VkVertexInputAttributeDescription *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVertexInputAttributeDescription(VflVkReader *r, VkVertexInputAttributeDescription *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineVertexInputStateCreateInfo(VflVkWriter *w, const VkPipelineVertexInputStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->vertexBindingDescriptionCount); vfl_vk_w_u32(w, _n); if (_n && s->pVertexBindingDescriptions) vfl_vk_w_bytes(w, s->pVertexBindingDescriptions, _n * (uint32_t)sizeof(*s->pVertexBindingDescriptions)); }
    { uint32_t _n = (uint32_t)(s->vertexAttributeDescriptionCount); vfl_vk_w_u32(w, _n); if (_n && s->pVertexAttributeDescriptions) vfl_vk_w_bytes(w, s->pVertexAttributeDescriptions, _n * (uint32_t)sizeof(*s->pVertexAttributeDescriptions)); }
}

static void vfl_vk_unpack_VkPipelineVertexInputStateCreateInfo(VflVkReader *r, VkPipelineVertexInputStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pVertexBindingDescriptions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pVertexBindingDescriptions)); s->pVertexBindingDescriptions = _p; } else s->pVertexBindingDescriptions = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pVertexAttributeDescriptions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pVertexAttributeDescriptions)); s->pVertexAttributeDescriptions = _p; } else s->pVertexAttributeDescriptions = NULL; }
}
static void vfl_vk_pack_VkPipelineInputAssemblyStateCreateInfo(VflVkWriter *w, const VkPipelineInputAssemblyStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineInputAssemblyStateCreateInfo(VflVkReader *r, VkPipelineInputAssemblyStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineTessellationStateCreateInfo(VflVkWriter *w, const VkPipelineTessellationStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineTessellationStateCreateInfo(VflVkReader *r, VkPipelineTessellationStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineViewportStateCreateInfo(VflVkWriter *w, const VkPipelineViewportStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->viewportCount); vfl_vk_w_u32(w, _n); if (_n && s->pViewports) vfl_vk_w_bytes(w, s->pViewports, _n * (uint32_t)sizeof(*s->pViewports)); }
    { uint32_t _n = (uint32_t)(s->scissorCount); vfl_vk_w_u32(w, _n); if (_n && s->pScissors) vfl_vk_w_bytes(w, s->pScissors, _n * (uint32_t)sizeof(*s->pScissors)); }
}

static void vfl_vk_unpack_VkPipelineViewportStateCreateInfo(VflVkReader *r, VkPipelineViewportStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pViewports)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pViewports)); s->pViewports = _p; } else s->pViewports = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pScissors)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pScissors)); s->pScissors = _p; } else s->pScissors = NULL; }
}
static void vfl_vk_pack_VkPipelineRasterizationStateCreateInfo(VflVkWriter *w, const VkPipelineRasterizationStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRasterizationStateCreateInfo(VflVkReader *r, VkPipelineRasterizationStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineMultisampleStateCreateInfo(VflVkWriter *w, const VkPipelineMultisampleStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkPipelineMultisampleStateCreateInfo(VflVkReader *r, VkPipelineMultisampleStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPipelineColorBlendAttachmentState(VflVkWriter *w, const VkPipelineColorBlendAttachmentState *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineColorBlendAttachmentState(VflVkReader *r, VkPipelineColorBlendAttachmentState *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineColorBlendStateCreateInfo(VflVkWriter *w, const VkPipelineColorBlendStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pAttachments) vfl_vk_w_bytes(w, s->pAttachments, _n * (uint32_t)sizeof(*s->pAttachments)); }
}

static void vfl_vk_unpack_VkPipelineColorBlendStateCreateInfo(VflVkReader *r, VkPipelineColorBlendStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAttachments)); s->pAttachments = _p; } else s->pAttachments = NULL; }
}
static void vfl_vk_pack_VkPipelineDynamicStateCreateInfo(VflVkWriter *w, const VkPipelineDynamicStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dynamicStateCount); vfl_vk_w_u32(w, _n); if (_n && s->pDynamicStates) vfl_vk_w_bytes(w, s->pDynamicStates, _n * (uint32_t)sizeof(*s->pDynamicStates)); }
}

static void vfl_vk_unpack_VkPipelineDynamicStateCreateInfo(VflVkReader *r, VkPipelineDynamicStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDynamicStates)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDynamicStates)); s->pDynamicStates = _p; } else s->pDynamicStates = NULL; }
}
static void vfl_vk_pack_VkStencilOpState(VflVkWriter *w, const VkStencilOpState *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkStencilOpState(VflVkReader *r, VkStencilOpState *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineDepthStencilStateCreateInfo(VflVkWriter *w, const VkPipelineDepthStencilStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineDepthStencilStateCreateInfo(VflVkReader *r, VkPipelineDepthStencilStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGraphicsPipelineCreateInfo(VflVkWriter *w, const VkGraphicsPipelineCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stageCount); vfl_vk_w_u32(w, _n); if (_n && s->pStages) vfl_vk_w_bytes(w, s->pStages, _n * (uint32_t)sizeof(*s->pStages)); }
    { uint32_t _n = (uint32_t)(s->stageCount); vfl_vk_w_u32(w, _n); if (_n && s->pStages) vfl_vk_w_bytes(w, s->pStages, _n * (uint32_t)sizeof(*s->pStages)); }
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkGraphicsPipelineCreateInfo(VflVkReader *r, VkGraphicsPipelineCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStages)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStages)); s->pStages = _p; } else s->pStages = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStages)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStages)); s->pStages = _p; } else s->pStages = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPipelineCacheCreateInfo(VflVkWriter *w, const VkPipelineCacheCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->initialDataSize); vfl_vk_w_u32(w, _n); if (_n && s->pInitialData) vfl_vk_w_bytes(w, s->pInitialData, _n * (uint32_t)sizeof(*s->pInitialData)); }
}

static void vfl_vk_unpack_VkPipelineCacheCreateInfo(VflVkReader *r, VkPipelineCacheCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pInitialData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pInitialData)); s->pInitialData = _p; } else s->pInitialData = NULL; }
}
static void vfl_vk_pack_VkPushConstantRange(VflVkWriter *w, const VkPushConstantRange *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPushConstantRange(VflVkReader *r, VkPushConstantRange *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineLayoutCreateInfo(VflVkWriter *w, const VkPipelineLayoutCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->setLayoutCount); vfl_vk_w_u32(w, _n); if (_n && s->pSetLayouts) vfl_vk_w_bytes(w, s->pSetLayouts, _n * (uint32_t)sizeof(*s->pSetLayouts)); }
    { uint32_t _n = (uint32_t)(s->pushConstantRangeCount); vfl_vk_w_u32(w, _n); if (_n && s->pPushConstantRanges) vfl_vk_w_bytes(w, s->pPushConstantRanges, _n * (uint32_t)sizeof(*s->pPushConstantRanges)); }
}

static void vfl_vk_unpack_VkPipelineLayoutCreateInfo(VflVkReader *r, VkPipelineLayoutCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSetLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSetLayouts)); s->pSetLayouts = _p; } else s->pSetLayouts = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPushConstantRanges)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPushConstantRanges)); s->pPushConstantRanges = _p; } else s->pPushConstantRanges = NULL; }
}
static void vfl_vk_pack_VkSamplerCreateInfo(VflVkWriter *w, const VkSamplerCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerCreateInfo(VflVkReader *r, VkSamplerCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandPoolCreateInfo(VflVkWriter *w, const VkCommandPoolCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCommandPoolCreateInfo(VflVkReader *r, VkCommandPoolCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferAllocateInfo(VflVkWriter *w, const VkCommandBufferAllocateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCommandBufferAllocateInfo(VflVkReader *r, VkCommandBufferAllocateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferInheritanceInfo(VflVkWriter *w, const VkCommandBufferInheritanceInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCommandBufferInheritanceInfo(VflVkReader *r, VkCommandBufferInheritanceInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferBeginInfo(VflVkWriter *w, const VkCommandBufferBeginInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkCommandBufferBeginInfo(VflVkReader *r, VkCommandBufferBeginInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkRenderPassBeginInfo(VflVkWriter *w, const VkRenderPassBeginInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->clearValueCount); vfl_vk_w_u32(w, _n); if (_n && s->pClearValues) vfl_vk_w_bytes(w, s->pClearValues, _n * (uint32_t)sizeof(*s->pClearValues)); }
}

static void vfl_vk_unpack_VkRenderPassBeginInfo(VflVkReader *r, VkRenderPassBeginInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pClearValues)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pClearValues)); s->pClearValues = _p; } else s->pClearValues = NULL; }
}
static void vfl_vk_pack_VkClearDepthStencilValue(VflVkWriter *w, const VkClearDepthStencilValue *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClearDepthStencilValue(VflVkReader *r, VkClearDepthStencilValue *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClearAttachment(VflVkWriter *w, const VkClearAttachment *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClearAttachment(VflVkReader *r, VkClearAttachment *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentDescription(VflVkWriter *w, const VkAttachmentDescription *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentDescription(VflVkReader *r, VkAttachmentDescription *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentReference(VflVkWriter *w, const VkAttachmentReference *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentReference(VflVkReader *r, VkAttachmentReference *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassDescription(VflVkWriter *w, const VkSubpassDescription *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->inputAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pInputAttachments) vfl_vk_w_bytes(w, s->pInputAttachments, _n * (uint32_t)sizeof(*s->pInputAttachments)); }
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachments) vfl_vk_w_bytes(w, s->pColorAttachments, _n * (uint32_t)sizeof(*s->pColorAttachments)); }
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pResolveAttachments) vfl_vk_w_bytes(w, s->pResolveAttachments, _n * (uint32_t)sizeof(*s->pResolveAttachments)); }
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->preserveAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pPreserveAttachments) vfl_vk_w_bytes(w, s->pPreserveAttachments, _n * (uint32_t)sizeof(*s->pPreserveAttachments)); }
}

static void vfl_vk_unpack_VkSubpassDescription(VflVkReader *r, VkSubpassDescription *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pInputAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pInputAttachments)); s->pInputAttachments = _p; } else s->pInputAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachments)); s->pColorAttachments = _p; } else s->pColorAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pResolveAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pResolveAttachments)); s->pResolveAttachments = _p; } else s->pResolveAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPreserveAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPreserveAttachments)); s->pPreserveAttachments = _p; } else s->pPreserveAttachments = NULL; }
}
static void vfl_vk_pack_VkSubpassDependency(VflVkWriter *w, const VkSubpassDependency *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassDependency(VflVkReader *r, VkSubpassDependency *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassCreateInfo(VflVkWriter *w, const VkRenderPassCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pAttachments) vfl_vk_w_bytes(w, s->pAttachments, _n * (uint32_t)sizeof(*s->pAttachments)); }
    { uint32_t _n = (uint32_t)(s->subpassCount); vfl_vk_w_u32(w, _n); if (_n && s->pSubpasses) vfl_vk_w_bytes(w, s->pSubpasses, _n * (uint32_t)sizeof(*s->pSubpasses)); }
    { uint32_t _n = (uint32_t)(s->dependencyCount); vfl_vk_w_u32(w, _n); if (_n && s->pDependencies) vfl_vk_w_bytes(w, s->pDependencies, _n * (uint32_t)sizeof(*s->pDependencies)); }
}

static void vfl_vk_unpack_VkRenderPassCreateInfo(VflVkReader *r, VkRenderPassCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAttachments)); s->pAttachments = _p; } else s->pAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSubpasses)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSubpasses)); s->pSubpasses = _p; } else s->pSubpasses = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDependencies)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDependencies)); s->pDependencies = _p; } else s->pDependencies = NULL; }
}
static void vfl_vk_pack_VkEventCreateInfo(VflVkWriter *w, const VkEventCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkEventCreateInfo(VflVkReader *r, VkEventCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFenceCreateInfo(VflVkWriter *w, const VkFenceCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkFenceCreateInfo(VflVkReader *r, VkFenceCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFeatures(VflVkWriter *w, const VkPhysicalDeviceFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceFeatures(VflVkReader *r, VkPhysicalDeviceFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSparseProperties(VflVkWriter *w, const VkPhysicalDeviceSparseProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSparseProperties(VflVkReader *r, VkPhysicalDeviceSparseProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceLimits(VflVkWriter *w, const VkPhysicalDeviceLimits *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceLimits(VflVkReader *r, VkPhysicalDeviceLimits *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSemaphoreCreateInfo(VflVkWriter *w, const VkSemaphoreCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSemaphoreCreateInfo(VflVkReader *r, VkSemaphoreCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueryPoolCreateInfo(VflVkWriter *w, const VkQueryPoolCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueryPoolCreateInfo(VflVkReader *r, VkQueryPoolCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFramebufferCreateInfo(VflVkWriter *w, const VkFramebufferCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pAttachments) vfl_vk_w_bytes(w, s->pAttachments, _n * (uint32_t)sizeof(*s->pAttachments)); }
}

static void vfl_vk_unpack_VkFramebufferCreateInfo(VflVkReader *r, VkFramebufferCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAttachments)); s->pAttachments = _p; } else s->pAttachments = NULL; }
}
static void vfl_vk_pack_VkSubmitInfo(VflVkWriter *w, const VkSubmitInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->waitSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pWaitSemaphores) vfl_vk_w_bytes(w, s->pWaitSemaphores, _n * (uint32_t)sizeof(*s->pWaitSemaphores)); }
    { uint32_t _n = (uint32_t)(s->waitSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pWaitDstStageMask) vfl_vk_w_bytes(w, s->pWaitDstStageMask, _n * (uint32_t)sizeof(*s->pWaitDstStageMask)); }
    { uint32_t _n = (uint32_t)(s->commandBufferCount); vfl_vk_w_u32(w, _n); if (_n && s->pCommandBuffers) vfl_vk_w_bytes(w, s->pCommandBuffers, _n * (uint32_t)sizeof(*s->pCommandBuffers)); }
    { uint32_t _n = (uint32_t)(s->signalSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pSignalSemaphores) vfl_vk_w_bytes(w, s->pSignalSemaphores, _n * (uint32_t)sizeof(*s->pSignalSemaphores)); }
}

static void vfl_vk_unpack_VkSubmitInfo(VflVkReader *r, VkSubmitInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pWaitSemaphores)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pWaitSemaphores)); s->pWaitSemaphores = _p; } else s->pWaitSemaphores = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pWaitDstStageMask)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pWaitDstStageMask)); s->pWaitDstStageMask = _p; } else s->pWaitDstStageMask = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCommandBuffers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCommandBuffers)); s->pCommandBuffers = _p; } else s->pCommandBuffers = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSignalSemaphores)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSignalSemaphores)); s->pSignalSemaphores = _p; } else s->pSignalSemaphores = NULL; }
}
static void vfl_vk_pack_VkPrivateDataSlotCreateInfo(VflVkWriter *w, const VkPrivateDataSlotCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPrivateDataSlotCreateInfo(VflVkReader *r, VkPrivateDataSlotCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFeatures2(VflVkWriter *w, const VkPhysicalDeviceFeatures2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFeatures2(VflVkReader *r, VkPhysicalDeviceFeatures2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceProperties2(VflVkWriter *w, const VkPhysicalDeviceProperties2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceProperties2(VflVkReader *r, VkPhysicalDeviceProperties2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFormatProperties2(VflVkWriter *w, const VkFormatProperties2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkFormatProperties2(VflVkReader *r, VkFormatProperties2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageFormatProperties2(VflVkWriter *w, const VkImageFormatProperties2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageFormatProperties2(VflVkReader *r, VkImageFormatProperties2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageFormatInfo2(VflVkWriter *w, const VkPhysicalDeviceImageFormatInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageFormatInfo2(VflVkReader *r, VkPhysicalDeviceImageFormatInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueueFamilyProperties2(VflVkWriter *w, const VkQueueFamilyProperties2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyProperties2(VflVkReader *r, VkQueueFamilyProperties2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryProperties2(VflVkWriter *w, const VkPhysicalDeviceMemoryProperties2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryProperties2(VflVkReader *r, VkPhysicalDeviceMemoryProperties2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSparseImageFormatProperties2(VflVkWriter *w, const VkSparseImageFormatProperties2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSparseImageFormatProperties2(VflVkReader *r, VkSparseImageFormatProperties2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSparseImageFormatInfo2(VflVkWriter *w, const VkPhysicalDeviceSparseImageFormatInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSparseImageFormatInfo2(VflVkReader *r, VkPhysicalDeviceSparseImageFormatInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalMemoryProperties(VflVkWriter *w, const VkExternalMemoryProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalMemoryProperties(VflVkReader *r, VkExternalMemoryProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceExternalBufferInfo(VflVkWriter *w, const VkPhysicalDeviceExternalBufferInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalBufferInfo(VflVkReader *r, VkPhysicalDeviceExternalBufferInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalBufferProperties(VflVkWriter *w, const VkExternalBufferProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalBufferProperties(VflVkReader *r, VkExternalBufferProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalSemaphoreInfo(VflVkWriter *w, const VkPhysicalDeviceExternalSemaphoreInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalSemaphoreInfo(VflVkReader *r, VkPhysicalDeviceExternalSemaphoreInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalSemaphoreProperties(VflVkWriter *w, const VkExternalSemaphoreProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalSemaphoreProperties(VflVkReader *r, VkExternalSemaphoreProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalFenceInfo(VflVkWriter *w, const VkPhysicalDeviceExternalFenceInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalFenceInfo(VflVkReader *r, VkPhysicalDeviceExternalFenceInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalFenceProperties(VflVkWriter *w, const VkExternalFenceProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalFenceProperties(VflVkReader *r, VkExternalFenceProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceGroupProperties(VflVkWriter *w, const VkPhysicalDeviceGroupProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceGroupProperties(VflVkReader *r, VkPhysicalDeviceGroupProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindBufferMemoryInfo(VflVkWriter *w, const VkBindBufferMemoryInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindBufferMemoryInfo(VflVkReader *r, VkBindBufferMemoryInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindImageMemoryInfo(VflVkWriter *w, const VkBindImageMemoryInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindImageMemoryInfo(VflVkReader *r, VkBindImageMemoryInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceGroupPresentCapabilitiesKHR(VflVkWriter *w, const VkDeviceGroupPresentCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceGroupPresentCapabilitiesKHR(VflVkReader *r, VkDeviceGroupPresentCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAcquireNextImageInfoKHR(VflVkWriter *w, const VkAcquireNextImageInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAcquireNextImageInfoKHR(VflVkReader *r, VkAcquireNextImageInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorUpdateTemplateEntry(VflVkWriter *w, const VkDescriptorUpdateTemplateEntry *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorUpdateTemplateEntry(VflVkReader *r, VkDescriptorUpdateTemplateEntry *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorUpdateTemplateCreateInfo(VflVkWriter *w, const VkDescriptorUpdateTemplateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->descriptorUpdateEntryCount); vfl_vk_w_u32(w, _n); if (_n && s->pDescriptorUpdateEntries) vfl_vk_w_bytes(w, s->pDescriptorUpdateEntries, _n * (uint32_t)sizeof(*s->pDescriptorUpdateEntries)); }
}

static void vfl_vk_unpack_VkDescriptorUpdateTemplateCreateInfo(VflVkReader *r, VkDescriptorUpdateTemplateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDescriptorUpdateEntries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDescriptorUpdateEntries)); s->pDescriptorUpdateEntries = _p; } else s->pDescriptorUpdateEntries = NULL; }
}
static void vfl_vk_pack_VkBufferMemoryRequirementsInfo2(VflVkWriter *w, const VkBufferMemoryRequirementsInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferMemoryRequirementsInfo2(VflVkReader *r, VkBufferMemoryRequirementsInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceBufferMemoryRequirements(VflVkWriter *w, const VkDeviceBufferMemoryRequirements *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDeviceBufferMemoryRequirements(VflVkReader *r, VkDeviceBufferMemoryRequirements *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkImageMemoryRequirementsInfo2(VflVkWriter *w, const VkImageMemoryRequirementsInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageMemoryRequirementsInfo2(VflVkReader *r, VkImageMemoryRequirementsInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageSparseMemoryRequirementsInfo2(VflVkWriter *w, const VkImageSparseMemoryRequirementsInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageSparseMemoryRequirementsInfo2(VflVkReader *r, VkImageSparseMemoryRequirementsInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceImageMemoryRequirements(VflVkWriter *w, const VkDeviceImageMemoryRequirements *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDeviceImageMemoryRequirements(VflVkReader *r, VkDeviceImageMemoryRequirements *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkMemoryRequirements2(VflVkWriter *w, const VkMemoryRequirements2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryRequirements2(VflVkReader *r, VkMemoryRequirements2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSparseImageMemoryRequirements2(VflVkWriter *w, const VkSparseImageMemoryRequirements2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSparseImageMemoryRequirements2(VflVkReader *r, VkSparseImageMemoryRequirements2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerYcbcrConversionCreateInfo(VflVkWriter *w, const VkSamplerYcbcrConversionCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerYcbcrConversionCreateInfo(VflVkReader *r, VkSamplerYcbcrConversionCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkConditionalRenderingBeginInfoEXT(VflVkWriter *w, const VkConditionalRenderingBeginInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkConditionalRenderingBeginInfoEXT(VflVkReader *r, VkConditionalRenderingBeginInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceQueueInfo2(VflVkWriter *w, const VkDeviceQueueInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceQueueInfo2(VflVkReader *r, VkDeviceQueueInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorSetLayoutSupport(VflVkWriter *w, const VkDescriptorSetLayoutSupport *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorSetLayoutSupport(VflVkReader *r, VkDescriptorSetLayoutSupport *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCalibratedTimestampInfoKHR(VflVkWriter *w, const VkCalibratedTimestampInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCalibratedTimestampInfoKHR(VflVkReader *r, VkCalibratedTimestampInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAttachmentDescription2(VflVkWriter *w, const VkAttachmentDescription2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAttachmentDescription2(VflVkReader *r, VkAttachmentDescription2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAttachmentReference2(VflVkWriter *w, const VkAttachmentReference2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAttachmentReference2(VflVkReader *r, VkAttachmentReference2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSubpassDescription2(VflVkWriter *w, const VkSubpassDescription2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->inputAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pInputAttachments) vfl_vk_w_bytes(w, s->pInputAttachments, _n * (uint32_t)sizeof(*s->pInputAttachments)); }
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachments) vfl_vk_w_bytes(w, s->pColorAttachments, _n * (uint32_t)sizeof(*s->pColorAttachments)); }
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pResolveAttachments) vfl_vk_w_bytes(w, s->pResolveAttachments, _n * (uint32_t)sizeof(*s->pResolveAttachments)); }
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->preserveAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pPreserveAttachments) vfl_vk_w_bytes(w, s->pPreserveAttachments, _n * (uint32_t)sizeof(*s->pPreserveAttachments)); }
}

static void vfl_vk_unpack_VkSubpassDescription2(VflVkReader *r, VkSubpassDescription2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pInputAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pInputAttachments)); s->pInputAttachments = _p; } else s->pInputAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachments)); s->pColorAttachments = _p; } else s->pColorAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pResolveAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pResolveAttachments)); s->pResolveAttachments = _p; } else s->pResolveAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPreserveAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPreserveAttachments)); s->pPreserveAttachments = _p; } else s->pPreserveAttachments = NULL; }
}
static void vfl_vk_pack_VkSubpassDependency2(VflVkWriter *w, const VkSubpassDependency2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubpassDependency2(VflVkReader *r, VkSubpassDependency2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderPassCreateInfo2(VflVkWriter *w, const VkRenderPassCreateInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pAttachments) vfl_vk_w_bytes(w, s->pAttachments, _n * (uint32_t)sizeof(*s->pAttachments)); }
    { uint32_t _n = (uint32_t)(s->subpassCount); vfl_vk_w_u32(w, _n); if (_n && s->pSubpasses) vfl_vk_w_bytes(w, s->pSubpasses, _n * (uint32_t)sizeof(*s->pSubpasses)); }
    { uint32_t _n = (uint32_t)(s->dependencyCount); vfl_vk_w_u32(w, _n); if (_n && s->pDependencies) vfl_vk_w_bytes(w, s->pDependencies, _n * (uint32_t)sizeof(*s->pDependencies)); }
    { uint32_t _n = (uint32_t)(s->correlatedViewMaskCount); vfl_vk_w_u32(w, _n); if (_n && s->pCorrelatedViewMasks) vfl_vk_w_bytes(w, s->pCorrelatedViewMasks, _n * (uint32_t)sizeof(*s->pCorrelatedViewMasks)); }
}

static void vfl_vk_unpack_VkRenderPassCreateInfo2(VflVkReader *r, VkRenderPassCreateInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAttachments)); s->pAttachments = _p; } else s->pAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSubpasses)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSubpasses)); s->pSubpasses = _p; } else s->pSubpasses = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDependencies)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDependencies)); s->pDependencies = _p; } else s->pDependencies = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCorrelatedViewMasks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCorrelatedViewMasks)); s->pCorrelatedViewMasks = _p; } else s->pCorrelatedViewMasks = NULL; }
}
static void vfl_vk_pack_VkSubpassBeginInfo(VflVkWriter *w, const VkSubpassBeginInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubpassBeginInfo(VflVkReader *r, VkSubpassBeginInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSubpassEndInfo(VflVkWriter *w, const VkSubpassEndInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubpassEndInfo(VflVkReader *r, VkSubpassEndInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSemaphoreWaitInfo(VflVkWriter *w, const VkSemaphoreWaitInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->semaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pSemaphores) vfl_vk_w_bytes(w, s->pSemaphores, _n * (uint32_t)sizeof(*s->pSemaphores)); }
    { uint32_t _n = (uint32_t)(s->semaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pValues) vfl_vk_w_bytes(w, s->pValues, _n * (uint32_t)sizeof(*s->pValues)); }
}

static void vfl_vk_unpack_VkSemaphoreWaitInfo(VflVkReader *r, VkSemaphoreWaitInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSemaphores)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSemaphores)); s->pSemaphores = _p; } else s->pSemaphores = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pValues)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pValues)); s->pValues = _p; } else s->pValues = NULL; }
}
static void vfl_vk_pack_VkSemaphoreSignalInfo(VflVkWriter *w, const VkSemaphoreSignalInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSemaphoreSignalInfo(VflVkReader *r, VkSemaphoreSignalInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferDeviceAddressInfo(VflVkWriter *w, const VkBufferDeviceAddressInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferDeviceAddressInfo(VflVkReader *r, VkBufferDeviceAddressInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceMemoryOpaqueCaptureAddressInfo(VflVkWriter *w, const VkDeviceMemoryOpaqueCaptureAddressInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceMemoryOpaqueCaptureAddressInfo(VflVkReader *r, VkDeviceMemoryOpaqueCaptureAddressInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceToolProperties(VflVkWriter *w, const VkPhysicalDeviceToolProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceToolProperties(VflVkReader *r, VkPhysicalDeviceToolProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferCopy2(VflVkWriter *w, const VkBufferCopy2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferCopy2(VflVkReader *r, VkBufferCopy2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageCopy2(VflVkWriter *w, const VkImageCopy2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageCopy2(VflVkReader *r, VkImageCopy2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageBlit2(VflVkWriter *w, const VkImageBlit2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageBlit2(VflVkReader *r, VkImageBlit2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferImageCopy2(VflVkWriter *w, const VkBufferImageCopy2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferImageCopy2(VflVkReader *r, VkBufferImageCopy2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageResolve2(VflVkWriter *w, const VkImageResolve2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageResolve2(VflVkReader *r, VkImageResolve2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyBufferInfo2(VflVkWriter *w, const VkCopyBufferInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyBufferInfo2(VflVkReader *r, VkCopyBufferInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkCopyImageInfo2(VflVkWriter *w, const VkCopyImageInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyImageInfo2(VflVkReader *r, VkCopyImageInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkBlitImageInfo2(VflVkWriter *w, const VkBlitImageInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkBlitImageInfo2(VflVkReader *r, VkBlitImageInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkCopyBufferToImageInfo2(VflVkWriter *w, const VkCopyBufferToImageInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyBufferToImageInfo2(VflVkReader *r, VkCopyBufferToImageInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkCopyImageToBufferInfo2(VflVkWriter *w, const VkCopyImageToBufferInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyImageToBufferInfo2(VflVkReader *r, VkCopyImageToBufferInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkResolveImageInfo2(VflVkWriter *w, const VkResolveImageInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkResolveImageInfo2(VflVkReader *r, VkResolveImageInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkVertexInputBindingDescription2EXT(VflVkWriter *w, const VkVertexInputBindingDescription2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVertexInputBindingDescription2EXT(VflVkReader *r, VkVertexInputBindingDescription2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVertexInputAttributeDescription2EXT(VflVkWriter *w, const VkVertexInputAttributeDescription2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVertexInputAttributeDescription2EXT(VflVkReader *r, VkVertexInputAttributeDescription2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryBarrier2(VflVkWriter *w, const VkMemoryBarrier2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryBarrier2(VflVkReader *r, VkMemoryBarrier2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageMemoryBarrier2(VflVkWriter *w, const VkImageMemoryBarrier2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageMemoryBarrier2(VflVkReader *r, VkImageMemoryBarrier2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferMemoryBarrier2(VflVkWriter *w, const VkBufferMemoryBarrier2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferMemoryBarrier2(VflVkReader *r, VkBufferMemoryBarrier2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDependencyInfo(VflVkWriter *w, const VkDependencyInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->memoryBarrierCount); vfl_vk_w_u32(w, _n); if (_n && s->pMemoryBarriers) vfl_vk_w_bytes(w, s->pMemoryBarriers, _n * (uint32_t)sizeof(*s->pMemoryBarriers)); }
    { uint32_t _n = (uint32_t)(s->bufferMemoryBarrierCount); vfl_vk_w_u32(w, _n); if (_n && s->pBufferMemoryBarriers) vfl_vk_w_bytes(w, s->pBufferMemoryBarriers, _n * (uint32_t)sizeof(*s->pBufferMemoryBarriers)); }
    { uint32_t _n = (uint32_t)(s->imageMemoryBarrierCount); vfl_vk_w_u32(w, _n); if (_n && s->pImageMemoryBarriers) vfl_vk_w_bytes(w, s->pImageMemoryBarriers, _n * (uint32_t)sizeof(*s->pImageMemoryBarriers)); }
}

static void vfl_vk_unpack_VkDependencyInfo(VflVkReader *r, VkDependencyInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pMemoryBarriers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pMemoryBarriers)); s->pMemoryBarriers = _p; } else s->pMemoryBarriers = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBufferMemoryBarriers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBufferMemoryBarriers)); s->pBufferMemoryBarriers = _p; } else s->pBufferMemoryBarriers = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImageMemoryBarriers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImageMemoryBarriers)); s->pImageMemoryBarriers = _p; } else s->pImageMemoryBarriers = NULL; }
}
static void vfl_vk_pack_VkSemaphoreSubmitInfo(VflVkWriter *w, const VkSemaphoreSubmitInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSemaphoreSubmitInfo(VflVkReader *r, VkSemaphoreSubmitInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferSubmitInfo(VflVkWriter *w, const VkCommandBufferSubmitInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCommandBufferSubmitInfo(VflVkReader *r, VkCommandBufferSubmitInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSubmitInfo2(VflVkWriter *w, const VkSubmitInfo2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->waitSemaphoreInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pWaitSemaphoreInfos) vfl_vk_w_bytes(w, s->pWaitSemaphoreInfos, _n * (uint32_t)sizeof(*s->pWaitSemaphoreInfos)); }
    { uint32_t _n = (uint32_t)(s->commandBufferInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pCommandBufferInfos) vfl_vk_w_bytes(w, s->pCommandBufferInfos, _n * (uint32_t)sizeof(*s->pCommandBufferInfos)); }
    { uint32_t _n = (uint32_t)(s->signalSemaphoreInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pSignalSemaphoreInfos) vfl_vk_w_bytes(w, s->pSignalSemaphoreInfos, _n * (uint32_t)sizeof(*s->pSignalSemaphoreInfos)); }
}

static void vfl_vk_unpack_VkSubmitInfo2(VflVkReader *r, VkSubmitInfo2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pWaitSemaphoreInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pWaitSemaphoreInfos)); s->pWaitSemaphoreInfos = _p; } else s->pWaitSemaphoreInfos = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCommandBufferInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCommandBufferInfos)); s->pCommandBufferInfos = _p; } else s->pCommandBufferInfos = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSignalSemaphoreInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSignalSemaphoreInfos)); s->pSignalSemaphoreInfos = _p; } else s->pSignalSemaphoreInfos = NULL; }
}
static void vfl_vk_pack_VkRenderingInfo(VflVkWriter *w, const VkRenderingInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachments) vfl_vk_w_bytes(w, s->pColorAttachments, _n * (uint32_t)sizeof(*s->pColorAttachments)); }
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkRenderingInfo(VflVkReader *r, VkRenderingInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachments)); s->pColorAttachments = _p; } else s->pColorAttachments = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkRenderingAttachmentInfo(VflVkWriter *w, const VkRenderingAttachmentInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderingAttachmentInfo(VflVkReader *r, VkRenderingAttachmentInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkShaderModuleIdentifierEXT(VflVkWriter *w, const VkShaderModuleIdentifierEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkShaderModuleIdentifierEXT(VflVkReader *r, VkShaderModuleIdentifierEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
typedef struct { uint32_t sType; uint32_t size; void (*pack)(VflVkWriter*, const void*); void (*unpack)(VflVkReader*, void*); } VflVkStructInfo;
static const VflVkStructInfo g_vk_structs[] = {
};
static const VflVkStructInfo *vfl_vk_struct_find(uint32_t st) {
    for (uint32_t i = 0; i < sizeof(g_vk_structs)/sizeof(g_vk_structs[0]); ++i)
        if (g_vk_structs[i].sType == st) return &g_vk_structs[i];
    return NULL;
}
static void vfl_vk_pack_pnext(VflVkWriter *w, const void *pnext) {
    if (!pnext) { vfl_vk_w_u32(w, 0); return; }
    uint32_t st; memcpy(&st, pnext, 4);
    const VflVkStructInfo *info = vfl_vk_struct_find(st);
    if (!info) { vfl_vk_w_u32(w, 0); return; }
    vfl_vk_w_u32(w, 1); vfl_vk_w_u32(w, st);
    info->pack(w, pnext);
}
static void *vfl_vk_unpack_pnext(VflVkReader *r) {
    uint32_t present; vfl_vk_r_u32(r, &present);
    if (!present) return NULL;
    uint32_t st; vfl_vk_r_u32(r, &st);
    const VflVkStructInfo *info = vfl_vk_struct_find(st);
    if (!info) return NULL;
    void *s = calloc(1, info->size);
    info->unpack(r, s);
    return s;
}
