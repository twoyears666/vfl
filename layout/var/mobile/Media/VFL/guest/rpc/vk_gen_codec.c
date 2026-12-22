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
static void vfl_vk_pack_VkBaseOutStructure(VflVkWriter *w, const VkBaseOutStructure *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBaseOutStructure(VflVkReader *r, VkBaseOutStructure *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBaseInStructure(VflVkWriter *w, const VkBaseInStructure *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBaseInStructure(VflVkReader *r, VkBaseInStructure *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferUsageFlags2CreateInfo(VflVkWriter *w, const VkBufferUsageFlags2CreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferUsageFlags2CreateInfo(VflVkReader *r, VkBufferUsageFlags2CreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferUsageFlags2CreateInfoKHR(VflVkWriter *w, const VkBufferUsageFlags2CreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferUsageFlags2CreateInfoKHR(VflVkReader *r, VkBufferUsageFlags2CreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageCreateFlags2CreateInfoKHR(VflVkWriter *w, const VkImageCreateFlags2CreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageCreateFlags2CreateInfoKHR(VflVkReader *r, VkImageCreateFlags2CreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageUsageFlags2CreateInfoKHR(VflVkWriter *w, const VkImageUsageFlags2CreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageUsageFlags2CreateInfoKHR(VflVkReader *r, VkImageUsageFlags2CreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkStridedDeviceAddressRangeKHR(VflVkWriter *w, const VkStridedDeviceAddressRangeKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkStridedDeviceAddressRangeKHR(VflVkReader *r, VkStridedDeviceAddressRangeKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyMemoryIndirectCommandKHR(VflVkWriter *w, const VkCopyMemoryIndirectCommandKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyMemoryIndirectCommandKHR(VflVkReader *r, VkCopyMemoryIndirectCommandKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyMemoryIndirectCommandNV(VflVkWriter *w, const VkCopyMemoryIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyMemoryIndirectCommandNV(VflVkReader *r, VkCopyMemoryIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyMemoryIndirectInfoKHR(VflVkWriter *w, const VkCopyMemoryIndirectInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyMemoryIndirectInfoKHR(VflVkReader *r, VkCopyMemoryIndirectInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyMemoryToImageIndirectCommandKHR(VflVkWriter *w, const VkCopyMemoryToImageIndirectCommandKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyMemoryToImageIndirectCommandKHR(VflVkReader *r, VkCopyMemoryToImageIndirectCommandKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyMemoryToImageIndirectCommandNV(VflVkWriter *w, const VkCopyMemoryToImageIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyMemoryToImageIndirectCommandNV(VflVkReader *r, VkCopyMemoryToImageIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyMemoryToImageIndirectInfoKHR(VflVkWriter *w, const VkCopyMemoryToImageIndirectInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->copyCount); vfl_vk_w_u32(w, _n); if (_n && s->pImageSubresources) vfl_vk_w_bytes(w, s->pImageSubresources, _n * (uint32_t)sizeof(*s->pImageSubresources)); }
}

static void vfl_vk_unpack_VkCopyMemoryToImageIndirectInfoKHR(VflVkReader *r, VkCopyMemoryToImageIndirectInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImageSubresources)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImageSubresources)); s->pImageSubresources = _p; } else s->pImageSubresources = NULL; }
}
static void vfl_vk_pack_VkComputePipelineIndirectBufferInfoNV(VflVkWriter *w, const VkComputePipelineIndirectBufferInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkComputePipelineIndirectBufferInfoNV(VflVkReader *r, VkComputePipelineIndirectBufferInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineCreateFlags2CreateInfo(VflVkWriter *w, const VkPipelineCreateFlags2CreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineCreateFlags2CreateInfo(VflVkReader *r, VkPipelineCreateFlags2CreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineCreateFlags2CreateInfoKHR(VflVkWriter *w, const VkPipelineCreateFlags2CreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineCreateFlags2CreateInfoKHR(VflVkReader *r, VkPipelineCreateFlags2CreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineCacheHeaderVersionOne(VflVkWriter *w, const VkPipelineCacheHeaderVersionOne *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineCacheHeaderVersionOne(VflVkReader *r, VkPipelineCacheHeaderVersionOne *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineCacheHeaderVersionDataGraphQCOM(VflVkWriter *w, const VkPipelineCacheHeaderVersionDataGraphQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineCacheHeaderVersionDataGraphQCOM(VflVkReader *r, VkPipelineCacheHeaderVersionDataGraphQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineBinaryCreateInfoKHR(VflVkWriter *w, const VkPipelineBinaryCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkPipelineBinaryCreateInfoKHR(VflVkReader *r, VkPipelineBinaryCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPipelineBinaryHandlesInfoKHR(VflVkWriter *w, const VkPipelineBinaryHandlesInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->pipelineBinaryCount); vfl_vk_w_u32(w, _n); if (_n && s->pPipelineBinaries) vfl_vk_w_bytes(w, s->pPipelineBinaries, _n * (uint32_t)sizeof(*s->pPipelineBinaries)); }
}

static void vfl_vk_unpack_VkPipelineBinaryHandlesInfoKHR(VflVkReader *r, VkPipelineBinaryHandlesInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPipelineBinaries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPipelineBinaries)); s->pPipelineBinaries = _p; } else s->pPipelineBinaries = NULL; }
}
static void vfl_vk_pack_VkPipelineBinaryDataKHR(VflVkWriter *w, const VkPipelineBinaryDataKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->dataSize); vfl_vk_w_u32(w, _n); if (_n && s->pData) vfl_vk_w_bytes(w, s->pData, _n * (uint32_t)sizeof(*s->pData)); }
}

static void vfl_vk_unpack_VkPipelineBinaryDataKHR(VflVkReader *r, VkPipelineBinaryDataKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pData)); s->pData = _p; } else s->pData = NULL; }
}
static void vfl_vk_pack_VkPipelineBinaryKeysAndDataKHR(VflVkWriter *w, const VkPipelineBinaryKeysAndDataKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->binaryCount); vfl_vk_w_u32(w, _n); if (_n && s->pPipelineBinaryKeys) vfl_vk_w_bytes(w, s->pPipelineBinaryKeys, _n * (uint32_t)sizeof(*s->pPipelineBinaryKeys)); }
    { uint32_t _n = (uint32_t)(s->binaryCount); vfl_vk_w_u32(w, _n); if (_n && s->pPipelineBinaryData) vfl_vk_w_bytes(w, s->pPipelineBinaryData, _n * (uint32_t)sizeof(*s->pPipelineBinaryData)); }
}

static void vfl_vk_unpack_VkPipelineBinaryKeysAndDataKHR(VflVkReader *r, VkPipelineBinaryKeysAndDataKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPipelineBinaryKeys)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPipelineBinaryKeys)); s->pPipelineBinaryKeys = _p; } else s->pPipelineBinaryKeys = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPipelineBinaryData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPipelineBinaryData)); s->pPipelineBinaryData = _p; } else s->pPipelineBinaryData = NULL; }
}
static void vfl_vk_pack_VkPipelineBinaryKeyKHR(VflVkWriter *w, const VkPipelineBinaryKeyKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineBinaryKeyKHR(VflVkReader *r, VkPipelineBinaryKeyKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineBinaryInfoKHR(VflVkWriter *w, const VkPipelineBinaryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->binaryCount); vfl_vk_w_u32(w, _n); if (_n && s->pPipelineBinaries) vfl_vk_w_bytes(w, s->pPipelineBinaries, _n * (uint32_t)sizeof(*s->pPipelineBinaries)); }
}

static void vfl_vk_unpack_VkPipelineBinaryInfoKHR(VflVkReader *r, VkPipelineBinaryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPipelineBinaries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPipelineBinaries)); s->pPipelineBinaries = _p; } else s->pPipelineBinaries = NULL; }
}
static void vfl_vk_pack_VkReleaseCapturedPipelineDataInfoKHR(VflVkWriter *w, const VkReleaseCapturedPipelineDataInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkReleaseCapturedPipelineDataInfoKHR(VflVkReader *r, VkReleaseCapturedPipelineDataInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineBinaryDataInfoKHR(VflVkWriter *w, const VkPipelineBinaryDataInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineBinaryDataInfoKHR(VflVkReader *r, VkPipelineBinaryDataInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineCreateInfoKHR(VflVkWriter *w, const VkPipelineCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineCreateInfoKHR(VflVkReader *r, VkPipelineCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrawIndirectCommand(VflVkWriter *w, const VkDrawIndirectCommand *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDrawIndirectCommand(VflVkReader *r, VkDrawIndirectCommand *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDrawIndexedIndirectCommand(VflVkWriter *w, const VkDrawIndexedIndirectCommand *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDrawIndexedIndirectCommand(VflVkReader *r, VkDrawIndexedIndirectCommand *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDispatchIndirectCommand(VflVkWriter *w, const VkDispatchIndirectCommand *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDispatchIndirectCommand(VflVkReader *r, VkDispatchIndirectCommand *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMultiDrawInfoEXT(VflVkWriter *w, const VkMultiDrawInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMultiDrawInfoEXT(VflVkReader *r, VkMultiDrawInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMultiDrawIndexedInfoEXT(VflVkWriter *w, const VkMultiDrawIndexedInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMultiDrawIndexedInfoEXT(VflVkReader *r, VkMultiDrawIndexedInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDisplayPropertiesKHR(VflVkWriter *w, const VkDisplayPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = s->displayName ? (uint32_t)strlen((const char*)s->displayName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->displayName, _n); }
}

static void vfl_vk_unpack_VkDisplayPropertiesKHR(VflVkReader *r, VkDisplayPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->displayName = _p; } else s->displayName = NULL; }
}
static void vfl_vk_pack_VkDisplayPlanePropertiesKHR(VflVkWriter *w, const VkDisplayPlanePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDisplayPlanePropertiesKHR(VflVkReader *r, VkDisplayPlanePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDisplayModeParametersKHR(VflVkWriter *w, const VkDisplayModeParametersKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDisplayModeParametersKHR(VflVkReader *r, VkDisplayModeParametersKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDisplayModePropertiesKHR(VflVkWriter *w, const VkDisplayModePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDisplayModePropertiesKHR(VflVkReader *r, VkDisplayModePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDisplayModeCreateInfoKHR(VflVkWriter *w, const VkDisplayModeCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayModeCreateInfoKHR(VflVkReader *r, VkDisplayModeCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayPlaneCapabilitiesKHR(VflVkWriter *w, const VkDisplayPlaneCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDisplayPlaneCapabilitiesKHR(VflVkReader *r, VkDisplayPlaneCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDisplaySurfaceCreateInfoKHR(VflVkWriter *w, const VkDisplaySurfaceCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplaySurfaceCreateInfoKHR(VflVkReader *r, VkDisplaySurfaceCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplaySurfaceStereoCreateInfoNV(VflVkWriter *w, const VkDisplaySurfaceStereoCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplaySurfaceStereoCreateInfoNV(VflVkReader *r, VkDisplaySurfaceStereoCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayPresentInfoKHR(VflVkWriter *w, const VkDisplayPresentInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayPresentInfoKHR(VflVkReader *r, VkDisplayPresentInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfaceCapabilitiesKHR(VflVkWriter *w, const VkSurfaceCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSurfaceCapabilitiesKHR(VflVkReader *r, VkSurfaceCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSurfaceFormatKHR(VflVkWriter *w, const VkSurfaceFormatKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSurfaceFormatKHR(VflVkReader *r, VkSurfaceFormatKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSwapchainCreateInfoKHR(VflVkWriter *w, const VkSwapchainCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->queueFamilyIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueueFamilyIndices) vfl_vk_w_bytes(w, s->pQueueFamilyIndices, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); }
}

static void vfl_vk_unpack_VkSwapchainCreateInfoKHR(VflVkReader *r, VkSwapchainCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueueFamilyIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); s->pQueueFamilyIndices = _p; } else s->pQueueFamilyIndices = NULL; }
}
static void vfl_vk_pack_VkPresentInfoKHR(VflVkWriter *w, const VkPresentInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->waitSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pWaitSemaphores) vfl_vk_w_bytes(w, s->pWaitSemaphores, _n * (uint32_t)sizeof(*s->pWaitSemaphores)); }
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pSwapchains) vfl_vk_w_bytes(w, s->pSwapchains, _n * (uint32_t)sizeof(*s->pSwapchains)); }
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pImageIndices) vfl_vk_w_bytes(w, s->pImageIndices, _n * (uint32_t)sizeof(*s->pImageIndices)); }
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pResults) vfl_vk_w_bytes(w, s->pResults, _n * (uint32_t)sizeof(*s->pResults)); }
}

static void vfl_vk_unpack_VkPresentInfoKHR(VflVkReader *r, VkPresentInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pWaitSemaphores)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pWaitSemaphores)); s->pWaitSemaphores = _p; } else s->pWaitSemaphores = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSwapchains)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSwapchains)); s->pSwapchains = _p; } else s->pSwapchains = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImageIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImageIndices)); s->pImageIndices = _p; } else s->pImageIndices = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pResults)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pResults)); s->pResults = _p; } else s->pResults = NULL; }
}
static void vfl_vk_pack_VkDebugReportCallbackCreateInfoEXT(VflVkWriter *w, const VkDebugReportCallbackCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDebugReportCallbackCreateInfoEXT(VflVkReader *r, VkDebugReportCallbackCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkValidationFlagsEXT(VflVkWriter *w, const VkValidationFlagsEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->disabledValidationCheckCount); vfl_vk_w_u32(w, _n); if (_n && s->pDisabledValidationChecks) vfl_vk_w_bytes(w, s->pDisabledValidationChecks, _n * (uint32_t)sizeof(*s->pDisabledValidationChecks)); }
}

static void vfl_vk_unpack_VkValidationFlagsEXT(VflVkReader *r, VkValidationFlagsEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDisabledValidationChecks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDisabledValidationChecks)); s->pDisabledValidationChecks = _p; } else s->pDisabledValidationChecks = NULL; }
}
static void vfl_vk_pack_VkValidationFeaturesEXT(VflVkWriter *w, const VkValidationFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->enabledValidationFeatureCount); vfl_vk_w_u32(w, _n); if (_n && s->pEnabledValidationFeatures) vfl_vk_w_bytes(w, s->pEnabledValidationFeatures, _n * (uint32_t)sizeof(*s->pEnabledValidationFeatures)); }
    { uint32_t _n = (uint32_t)(s->disabledValidationFeatureCount); vfl_vk_w_u32(w, _n); if (_n && s->pDisabledValidationFeatures) vfl_vk_w_bytes(w, s->pDisabledValidationFeatures, _n * (uint32_t)sizeof(*s->pDisabledValidationFeatures)); }
}

static void vfl_vk_unpack_VkValidationFeaturesEXT(VflVkReader *r, VkValidationFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pEnabledValidationFeatures)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pEnabledValidationFeatures)); s->pEnabledValidationFeatures = _p; } else s->pEnabledValidationFeatures = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDisabledValidationFeatures)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDisabledValidationFeatures)); s->pDisabledValidationFeatures = _p; } else s->pDisabledValidationFeatures = NULL; }
}
static void vfl_vk_pack_VkLayerSettingsCreateInfoEXT(VflVkWriter *w, const VkLayerSettingsCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->settingCount); vfl_vk_w_u32(w, _n); if (_n && s->pSettings) vfl_vk_w_bytes(w, s->pSettings, _n * (uint32_t)sizeof(*s->pSettings)); }
}

static void vfl_vk_unpack_VkLayerSettingsCreateInfoEXT(VflVkReader *r, VkLayerSettingsCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSettings)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSettings)); s->pSettings = _p; } else s->pSettings = NULL; }
}
static void vfl_vk_pack_VkLayerSettingEXT(VflVkWriter *w, const VkLayerSettingEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = s->pLayerName ? (uint32_t)strlen((const char*)s->pLayerName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pLayerName, _n); }
    { uint32_t _n = s->pSettingName ? (uint32_t)strlen((const char*)s->pSettingName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pSettingName, _n); }
    { uint32_t _n = (uint32_t)(s->valueCount); vfl_vk_w_u32(w, _n); if (_n && s->pValues) vfl_vk_w_bytes(w, s->pValues, _n * (uint32_t)sizeof(*s->pValues)); }
}

static void vfl_vk_unpack_VkLayerSettingEXT(VflVkReader *r, VkLayerSettingEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pLayerName = _p; } else s->pLayerName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pSettingName = _p; } else s->pSettingName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pValues)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pValues)); s->pValues = _p; } else s->pValues = NULL; }
}
static void vfl_vk_pack_VkPipelineRasterizationStateRasterizationOrderAMD(VflVkWriter *w, const VkPipelineRasterizationStateRasterizationOrderAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRasterizationStateRasterizationOrderAMD(VflVkReader *r, VkPipelineRasterizationStateRasterizationOrderAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDebugMarkerObjectNameInfoEXT(VflVkWriter *w, const VkDebugMarkerObjectNameInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pObjectName ? (uint32_t)strlen((const char*)s->pObjectName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pObjectName, _n); }
}

static void vfl_vk_unpack_VkDebugMarkerObjectNameInfoEXT(VflVkReader *r, VkDebugMarkerObjectNameInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pObjectName = _p; } else s->pObjectName = NULL; }
}
static void vfl_vk_pack_VkDebugMarkerObjectTagInfoEXT(VflVkWriter *w, const VkDebugMarkerObjectTagInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->tagSize); vfl_vk_w_u32(w, _n); if (_n && s->pTag) vfl_vk_w_bytes(w, s->pTag, _n * (uint32_t)sizeof(*s->pTag)); }
}

static void vfl_vk_unpack_VkDebugMarkerObjectTagInfoEXT(VflVkReader *r, VkDebugMarkerObjectTagInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTag)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTag)); s->pTag = _p; } else s->pTag = NULL; }
}
static void vfl_vk_pack_VkDebugMarkerMarkerInfoEXT(VflVkWriter *w, const VkDebugMarkerMarkerInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pMarkerName ? (uint32_t)strlen((const char*)s->pMarkerName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pMarkerName, _n); }
}

static void vfl_vk_unpack_VkDebugMarkerMarkerInfoEXT(VflVkReader *r, VkDebugMarkerMarkerInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pMarkerName = _p; } else s->pMarkerName = NULL; }
}
static void vfl_vk_pack_VkDedicatedAllocationImageCreateInfoNV(VflVkWriter *w, const VkDedicatedAllocationImageCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDedicatedAllocationImageCreateInfoNV(VflVkReader *r, VkDedicatedAllocationImageCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDedicatedAllocationBufferCreateInfoNV(VflVkWriter *w, const VkDedicatedAllocationBufferCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDedicatedAllocationBufferCreateInfoNV(VflVkReader *r, VkDedicatedAllocationBufferCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDedicatedAllocationMemoryAllocateInfoNV(VflVkWriter *w, const VkDedicatedAllocationMemoryAllocateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDedicatedAllocationMemoryAllocateInfoNV(VflVkReader *r, VkDedicatedAllocationMemoryAllocateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalImageFormatPropertiesNV(VflVkWriter *w, const VkExternalImageFormatPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalImageFormatPropertiesNV(VflVkReader *r, VkExternalImageFormatPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalMemoryImageCreateInfoNV(VflVkWriter *w, const VkExternalMemoryImageCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalMemoryImageCreateInfoNV(VflVkReader *r, VkExternalMemoryImageCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExportMemoryAllocateInfoNV(VflVkWriter *w, const VkExportMemoryAllocateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExportMemoryAllocateInfoNV(VflVkReader *r, VkExportMemoryAllocateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV(VflVkReader *r, VkPhysicalDeviceDeviceGeneratedCommandsFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPushConstantBankInfoNV(VflVkWriter *w, const VkPushConstantBankInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPushConstantBankInfoNV(VflVkReader *r, VkPushConstantBankInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePushConstantBankFeaturesNV(VflVkWriter *w, const VkPhysicalDevicePushConstantBankFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePushConstantBankFeaturesNV(VflVkReader *r, VkPhysicalDevicePushConstantBankFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePushConstantBankPropertiesNV(VflVkWriter *w, const VkPhysicalDevicePushConstantBankPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePushConstantBankPropertiesNV(VflVkReader *r, VkPhysicalDevicePushConstantBankPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV(VflVkReader *r, VkPhysicalDeviceDeviceGeneratedCommandsComputeFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDevicePrivateDataCreateInfo(VflVkWriter *w, const VkDevicePrivateDataCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDevicePrivateDataCreateInfo(VflVkReader *r, VkDevicePrivateDataCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDevicePrivateDataCreateInfoEXT(VflVkWriter *w, const VkDevicePrivateDataCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDevicePrivateDataCreateInfoEXT(VflVkReader *r, VkDevicePrivateDataCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPrivateDataSlotCreateInfoEXT(VflVkWriter *w, const VkPrivateDataSlotCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPrivateDataSlotCreateInfoEXT(VflVkReader *r, VkPrivateDataSlotCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePrivateDataFeatures(VflVkWriter *w, const VkPhysicalDevicePrivateDataFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePrivateDataFeatures(VflVkReader *r, VkPhysicalDevicePrivateDataFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePrivateDataFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePrivateDataFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePrivateDataFeaturesEXT(VflVkReader *r, VkPhysicalDevicePrivateDataFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePrivateDataBaseHandleFeaturesNV(VflVkWriter *w, const VkPhysicalDevicePrivateDataBaseHandleFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePrivateDataBaseHandleFeaturesNV(VflVkReader *r, VkPhysicalDevicePrivateDataBaseHandleFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV(VflVkReader *r, VkPhysicalDeviceDeviceGeneratedCommandsPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceClusterAccelerationStructureFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceClusterAccelerationStructureFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceClusterAccelerationStructureFeaturesNV(VflVkReader *r, VkPhysicalDeviceClusterAccelerationStructureFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceClusterAccelerationStructurePropertiesNV(VflVkWriter *w, const VkPhysicalDeviceClusterAccelerationStructurePropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceClusterAccelerationStructurePropertiesNV(VflVkReader *r, VkPhysicalDeviceClusterAccelerationStructurePropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkStridedDeviceAddressNV(VflVkWriter *w, const VkStridedDeviceAddressNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkStridedDeviceAddressNV(VflVkReader *r, VkStridedDeviceAddressNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRayTracingPipelineClusterAccelerationStructureCreateInfoNV(VflVkWriter *w, const VkRayTracingPipelineClusterAccelerationStructureCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRayTracingPipelineClusterAccelerationStructureCreateInfoNV(VflVkReader *r, VkRayTracingPipelineClusterAccelerationStructureCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkClusterAccelerationStructureGeometryIndexAndGeometryFlagsNV(VflVkWriter *w, const VkClusterAccelerationStructureGeometryIndexAndGeometryFlagsNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClusterAccelerationStructureGeometryIndexAndGeometryFlagsNV(VflVkReader *r, VkClusterAccelerationStructureGeometryIndexAndGeometryFlagsNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClusterAccelerationStructureMoveObjectsInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureMoveObjectsInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClusterAccelerationStructureMoveObjectsInfoNV(VflVkReader *r, VkClusterAccelerationStructureMoveObjectsInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClusterAccelerationStructureBuildClustersBottomLevelInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureBuildClustersBottomLevelInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClusterAccelerationStructureBuildClustersBottomLevelInfoNV(VflVkReader *r, VkClusterAccelerationStructureBuildClustersBottomLevelInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClusterAccelerationStructureGetTemplateIndicesInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureGetTemplateIndicesInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClusterAccelerationStructureGetTemplateIndicesInfoNV(VflVkReader *r, VkClusterAccelerationStructureGetTemplateIndicesInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClusterAccelerationStructureBuildTriangleClusterInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureBuildTriangleClusterInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClusterAccelerationStructureBuildTriangleClusterInfoNV(VflVkReader *r, VkClusterAccelerationStructureBuildTriangleClusterInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClusterAccelerationStructureBuildTriangleClusterTemplateInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureBuildTriangleClusterTemplateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClusterAccelerationStructureBuildTriangleClusterTemplateInfoNV(VflVkReader *r, VkClusterAccelerationStructureBuildTriangleClusterTemplateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClusterAccelerationStructureInstantiateClusterInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureInstantiateClusterInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkClusterAccelerationStructureInstantiateClusterInfoNV(VflVkReader *r, VkClusterAccelerationStructureInstantiateClusterInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkClusterAccelerationStructureClustersBottomLevelInputNV(VflVkWriter *w, const VkClusterAccelerationStructureClustersBottomLevelInputNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkClusterAccelerationStructureClustersBottomLevelInputNV(VflVkReader *r, VkClusterAccelerationStructureClustersBottomLevelInputNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkClusterAccelerationStructureTriangleClusterInputNV(VflVkWriter *w, const VkClusterAccelerationStructureTriangleClusterInputNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkClusterAccelerationStructureTriangleClusterInputNV(VflVkReader *r, VkClusterAccelerationStructureTriangleClusterInputNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkClusterAccelerationStructureMoveObjectsInputNV(VflVkWriter *w, const VkClusterAccelerationStructureMoveObjectsInputNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkClusterAccelerationStructureMoveObjectsInputNV(VflVkReader *r, VkClusterAccelerationStructureMoveObjectsInputNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkClusterAccelerationStructureInputInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureInputInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkClusterAccelerationStructureInputInfoNV(VflVkReader *r, VkClusterAccelerationStructureInputInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkClusterAccelerationStructureCommandsInfoNV(VflVkWriter *w, const VkClusterAccelerationStructureCommandsInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkClusterAccelerationStructureCommandsInfoNV(VflVkReader *r, VkClusterAccelerationStructureCommandsInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultiDrawPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceMultiDrawPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiDrawPropertiesEXT(VflVkReader *r, VkPhysicalDeviceMultiDrawPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGraphicsShaderGroupCreateInfoNV(VflVkWriter *w, const VkGraphicsShaderGroupCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stageCount); vfl_vk_w_u32(w, _n); if (_n && s->pStages) vfl_vk_w_bytes(w, s->pStages, _n * (uint32_t)sizeof(*s->pStages)); }
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkGraphicsShaderGroupCreateInfoNV(VflVkReader *r, VkGraphicsShaderGroupCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStages)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStages)); s->pStages = _p; } else s->pStages = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkGraphicsPipelineShaderGroupsCreateInfoNV(VflVkWriter *w, const VkGraphicsPipelineShaderGroupsCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->groupCount); vfl_vk_w_u32(w, _n); if (_n && s->pGroups) vfl_vk_w_bytes(w, s->pGroups, _n * (uint32_t)sizeof(*s->pGroups)); }
    { uint32_t _n = (uint32_t)(s->pipelineCount); vfl_vk_w_u32(w, _n); if (_n && s->pPipelines) vfl_vk_w_bytes(w, s->pPipelines, _n * (uint32_t)sizeof(*s->pPipelines)); }
}

static void vfl_vk_unpack_VkGraphicsPipelineShaderGroupsCreateInfoNV(VflVkReader *r, VkGraphicsPipelineShaderGroupsCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pGroups)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pGroups)); s->pGroups = _p; } else s->pGroups = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPipelines)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPipelines)); s->pPipelines = _p; } else s->pPipelines = NULL; }
}
static void vfl_vk_pack_VkBindShaderGroupIndirectCommandNV(VflVkWriter *w, const VkBindShaderGroupIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindShaderGroupIndirectCommandNV(VflVkReader *r, VkBindShaderGroupIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindIndexBufferIndirectCommandNV(VflVkWriter *w, const VkBindIndexBufferIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindIndexBufferIndirectCommandNV(VflVkReader *r, VkBindIndexBufferIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindVertexBufferIndirectCommandNV(VflVkWriter *w, const VkBindVertexBufferIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindVertexBufferIndirectCommandNV(VflVkReader *r, VkBindVertexBufferIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSetStateFlagsIndirectCommandNV(VflVkWriter *w, const VkSetStateFlagsIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSetStateFlagsIndirectCommandNV(VflVkReader *r, VkSetStateFlagsIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkIndirectCommandsStreamNV(VflVkWriter *w, const VkIndirectCommandsStreamNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkIndirectCommandsStreamNV(VflVkReader *r, VkIndirectCommandsStreamNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkIndirectCommandsLayoutTokenNV(VflVkWriter *w, const VkIndirectCommandsLayoutTokenNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->indexTypeCount); vfl_vk_w_u32(w, _n); if (_n && s->pIndexTypes) vfl_vk_w_bytes(w, s->pIndexTypes, _n * (uint32_t)sizeof(*s->pIndexTypes)); }
    { uint32_t _n = (uint32_t)(s->indexTypeCount); vfl_vk_w_u32(w, _n); if (_n && s->pIndexTypeValues) vfl_vk_w_bytes(w, s->pIndexTypeValues, _n * (uint32_t)sizeof(*s->pIndexTypeValues)); }
}

static void vfl_vk_unpack_VkIndirectCommandsLayoutTokenNV(VflVkReader *r, VkIndirectCommandsLayoutTokenNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pIndexTypes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pIndexTypes)); s->pIndexTypes = _p; } else s->pIndexTypes = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pIndexTypeValues)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pIndexTypeValues)); s->pIndexTypeValues = _p; } else s->pIndexTypeValues = NULL; }
}
static void vfl_vk_pack_VkIndirectCommandsLayoutCreateInfoNV(VflVkWriter *w, const VkIndirectCommandsLayoutCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->tokenCount); vfl_vk_w_u32(w, _n); if (_n && s->pTokens) vfl_vk_w_bytes(w, s->pTokens, _n * (uint32_t)sizeof(*s->pTokens)); }
    { uint32_t _n = (uint32_t)(s->streamCount); vfl_vk_w_u32(w, _n); if (_n && s->pStreamStrides) vfl_vk_w_bytes(w, s->pStreamStrides, _n * (uint32_t)sizeof(*s->pStreamStrides)); }
}

static void vfl_vk_unpack_VkIndirectCommandsLayoutCreateInfoNV(VflVkReader *r, VkIndirectCommandsLayoutCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTokens)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTokens)); s->pTokens = _p; } else s->pTokens = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStreamStrides)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStreamStrides)); s->pStreamStrides = _p; } else s->pStreamStrides = NULL; }
}
static void vfl_vk_pack_VkGeneratedCommandsInfoNV(VflVkWriter *w, const VkGeneratedCommandsInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->streamCount); vfl_vk_w_u32(w, _n); if (_n && s->pStreams) vfl_vk_w_bytes(w, s->pStreams, _n * (uint32_t)sizeof(*s->pStreams)); }
}

static void vfl_vk_unpack_VkGeneratedCommandsInfoNV(VflVkReader *r, VkGeneratedCommandsInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStreams)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStreams)); s->pStreams = _p; } else s->pStreams = NULL; }
}
static void vfl_vk_pack_VkGeneratedCommandsMemoryRequirementsInfoNV(VflVkWriter *w, const VkGeneratedCommandsMemoryRequirementsInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGeneratedCommandsMemoryRequirementsInfoNV(VflVkReader *r, VkGeneratedCommandsMemoryRequirementsInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineIndirectDeviceAddressInfoNV(VflVkWriter *w, const VkPipelineIndirectDeviceAddressInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineIndirectDeviceAddressInfoNV(VflVkReader *r, VkPipelineIndirectDeviceAddressInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindPipelineIndirectCommandNV(VflVkWriter *w, const VkBindPipelineIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindPipelineIndirectCommandNV(VflVkReader *r, VkBindPipelineIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceFeatures2KHR(VflVkWriter *w, const VkPhysicalDeviceFeatures2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceFeatures2KHR(VflVkReader *r, VkPhysicalDeviceFeatures2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceProperties2KHR(VflVkWriter *w, const VkPhysicalDeviceProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceProperties2KHR(VflVkReader *r, VkPhysicalDeviceProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkFormatProperties2KHR(VflVkWriter *w, const VkFormatProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkFormatProperties2KHR(VflVkReader *r, VkFormatProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageFormatProperties2KHR(VflVkWriter *w, const VkImageFormatProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageFormatProperties2KHR(VflVkReader *r, VkImageFormatProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceImageFormatInfo2KHR(VflVkWriter *w, const VkPhysicalDeviceImageFormatInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceImageFormatInfo2KHR(VflVkReader *r, VkPhysicalDeviceImageFormatInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyProperties2KHR(VflVkWriter *w, const VkQueueFamilyProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkQueueFamilyProperties2KHR(VflVkReader *r, VkQueueFamilyProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryProperties2KHR(VflVkWriter *w, const VkPhysicalDeviceMemoryProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryProperties2KHR(VflVkReader *r, VkPhysicalDeviceMemoryProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSparseImageFormatProperties2KHR(VflVkWriter *w, const VkSparseImageFormatProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSparseImageFormatProperties2KHR(VflVkReader *r, VkSparseImageFormatProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSparseImageFormatInfo2KHR(VflVkWriter *w, const VkPhysicalDeviceSparseImageFormatInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSparseImageFormatInfo2KHR(VflVkReader *r, VkPhysicalDeviceSparseImageFormatInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePushDescriptorProperties(VflVkWriter *w, const VkPhysicalDevicePushDescriptorProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePushDescriptorProperties(VflVkReader *r, VkPhysicalDevicePushDescriptorProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePushDescriptorPropertiesKHR(VflVkWriter *w, const VkPhysicalDevicePushDescriptorPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePushDescriptorPropertiesKHR(VflVkReader *r, VkPhysicalDevicePushDescriptorPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkConformanceVersion(VflVkWriter *w, const VkConformanceVersion *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkConformanceVersion(VflVkReader *r, VkConformanceVersion *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkConformanceVersionKHR(VflVkWriter *w, const VkConformanceVersionKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkConformanceVersionKHR(VflVkReader *r, VkConformanceVersionKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDriverProperties(VflVkWriter *w, const VkPhysicalDeviceDriverProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDriverProperties(VflVkReader *r, VkPhysicalDeviceDriverProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDriverPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceDriverPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDriverPropertiesKHR(VflVkReader *r, VkPhysicalDeviceDriverPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPresentRegionsKHR(VflVkWriter *w, const VkPresentRegionsKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkPresentRegionsKHR(VflVkReader *r, VkPresentRegionsKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkPresentRegionKHR(VflVkWriter *w, const VkPresentRegionKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->rectangleCount); vfl_vk_w_u32(w, _n); if (_n && s->pRectangles) vfl_vk_w_bytes(w, s->pRectangles, _n * (uint32_t)sizeof(*s->pRectangles)); }
}

static void vfl_vk_unpack_VkPresentRegionKHR(VflVkReader *r, VkPresentRegionKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRectangles)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRectangles)); s->pRectangles = _p; } else s->pRectangles = NULL; }
}
static void vfl_vk_pack_VkRectLayerKHR(VflVkWriter *w, const VkRectLayerKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRectLayerKHR(VflVkReader *r, VkRectLayerKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceVariablePointersFeatures(VflVkWriter *w, const VkPhysicalDeviceVariablePointersFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVariablePointersFeatures(VflVkReader *r, VkPhysicalDeviceVariablePointersFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVariablePointersFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVariablePointersFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceVariablePointersFeaturesKHR(VflVkReader *r, VkPhysicalDeviceVariablePointersFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceVariablePointerFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVariablePointerFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceVariablePointerFeaturesKHR(VflVkReader *r, VkPhysicalDeviceVariablePointerFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceVariablePointerFeatures(VflVkWriter *w, const VkPhysicalDeviceVariablePointerFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceVariablePointerFeatures(VflVkReader *r, VkPhysicalDeviceVariablePointerFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalMemoryPropertiesKHR(VflVkWriter *w, const VkExternalMemoryPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalMemoryPropertiesKHR(VflVkReader *r, VkExternalMemoryPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceExternalImageFormatInfo(VflVkWriter *w, const VkPhysicalDeviceExternalImageFormatInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalImageFormatInfo(VflVkReader *r, VkPhysicalDeviceExternalImageFormatInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalImageFormatInfoKHR(VflVkWriter *w, const VkPhysicalDeviceExternalImageFormatInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalImageFormatInfoKHR(VflVkReader *r, VkPhysicalDeviceExternalImageFormatInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalImageFormatProperties(VflVkWriter *w, const VkExternalImageFormatProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalImageFormatProperties(VflVkReader *r, VkExternalImageFormatProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalImageFormatPropertiesKHR(VflVkWriter *w, const VkExternalImageFormatPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalImageFormatPropertiesKHR(VflVkReader *r, VkExternalImageFormatPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceExternalBufferInfoKHR(VflVkWriter *w, const VkPhysicalDeviceExternalBufferInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalBufferInfoKHR(VflVkReader *r, VkPhysicalDeviceExternalBufferInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalBufferPropertiesKHR(VflVkWriter *w, const VkExternalBufferPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalBufferPropertiesKHR(VflVkReader *r, VkExternalBufferPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceIDProperties(VflVkWriter *w, const VkPhysicalDeviceIDProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceIDProperties(VflVkReader *r, VkPhysicalDeviceIDProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceIDPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceIDPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceIDPropertiesKHR(VflVkReader *r, VkPhysicalDeviceIDPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalMemoryImageCreateInfo(VflVkWriter *w, const VkExternalMemoryImageCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalMemoryImageCreateInfo(VflVkReader *r, VkExternalMemoryImageCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalMemoryImageCreateInfoKHR(VflVkWriter *w, const VkExternalMemoryImageCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalMemoryImageCreateInfoKHR(VflVkReader *r, VkExternalMemoryImageCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalMemoryBufferCreateInfo(VflVkWriter *w, const VkExternalMemoryBufferCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalMemoryBufferCreateInfo(VflVkReader *r, VkExternalMemoryBufferCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalMemoryBufferCreateInfoKHR(VflVkWriter *w, const VkExternalMemoryBufferCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalMemoryBufferCreateInfoKHR(VflVkReader *r, VkExternalMemoryBufferCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExportMemoryAllocateInfo(VflVkWriter *w, const VkExportMemoryAllocateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExportMemoryAllocateInfo(VflVkReader *r, VkExportMemoryAllocateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExportMemoryAllocateInfoKHR(VflVkWriter *w, const VkExportMemoryAllocateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExportMemoryAllocateInfoKHR(VflVkReader *r, VkExportMemoryAllocateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImportMemoryFdInfoKHR(VflVkWriter *w, const VkImportMemoryFdInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImportMemoryFdInfoKHR(VflVkReader *r, VkImportMemoryFdInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryFdPropertiesKHR(VflVkWriter *w, const VkMemoryFdPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryFdPropertiesKHR(VflVkReader *r, VkMemoryFdPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryGetFdInfoKHR(VflVkWriter *w, const VkMemoryGetFdInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryGetFdInfoKHR(VflVkReader *r, VkMemoryGetFdInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalSemaphoreInfoKHR(VflVkWriter *w, const VkPhysicalDeviceExternalSemaphoreInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalSemaphoreInfoKHR(VflVkReader *r, VkPhysicalDeviceExternalSemaphoreInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalSemaphorePropertiesKHR(VflVkWriter *w, const VkExternalSemaphorePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalSemaphorePropertiesKHR(VflVkReader *r, VkExternalSemaphorePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExportSemaphoreCreateInfo(VflVkWriter *w, const VkExportSemaphoreCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExportSemaphoreCreateInfo(VflVkReader *r, VkExportSemaphoreCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExportSemaphoreCreateInfoKHR(VflVkWriter *w, const VkExportSemaphoreCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExportSemaphoreCreateInfoKHR(VflVkReader *r, VkExportSemaphoreCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImportSemaphoreFdInfoKHR(VflVkWriter *w, const VkImportSemaphoreFdInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImportSemaphoreFdInfoKHR(VflVkReader *r, VkImportSemaphoreFdInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSemaphoreGetFdInfoKHR(VflVkWriter *w, const VkSemaphoreGetFdInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSemaphoreGetFdInfoKHR(VflVkReader *r, VkSemaphoreGetFdInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalFenceInfoKHR(VflVkWriter *w, const VkPhysicalDeviceExternalFenceInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalFenceInfoKHR(VflVkReader *r, VkPhysicalDeviceExternalFenceInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExternalFencePropertiesKHR(VflVkWriter *w, const VkExternalFencePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExternalFencePropertiesKHR(VflVkReader *r, VkExternalFencePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkExportFenceCreateInfo(VflVkWriter *w, const VkExportFenceCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExportFenceCreateInfo(VflVkReader *r, VkExportFenceCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExportFenceCreateInfoKHR(VflVkWriter *w, const VkExportFenceCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkExportFenceCreateInfoKHR(VflVkReader *r, VkExportFenceCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImportFenceFdInfoKHR(VflVkWriter *w, const VkImportFenceFdInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImportFenceFdInfoKHR(VflVkReader *r, VkImportFenceFdInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFenceGetFdInfoKHR(VflVkWriter *w, const VkFenceGetFdInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkFenceGetFdInfoKHR(VflVkReader *r, VkFenceGetFdInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultiviewFeatures(VflVkWriter *w, const VkPhysicalDeviceMultiviewFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiviewFeatures(VflVkReader *r, VkPhysicalDeviceMultiviewFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultiviewFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMultiviewFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiviewFeaturesKHR(VflVkReader *r, VkPhysicalDeviceMultiviewFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMultiviewProperties(VflVkWriter *w, const VkPhysicalDeviceMultiviewProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiviewProperties(VflVkReader *r, VkPhysicalDeviceMultiviewProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultiviewPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMultiviewPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiviewPropertiesKHR(VflVkReader *r, VkPhysicalDeviceMultiviewPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassMultiviewCreateInfo(VflVkWriter *w, const VkRenderPassMultiviewCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->subpassCount); vfl_vk_w_u32(w, _n); if (_n && s->pViewMasks) vfl_vk_w_bytes(w, s->pViewMasks, _n * (uint32_t)sizeof(*s->pViewMasks)); }
    { uint32_t _n = (uint32_t)(s->dependencyCount); vfl_vk_w_u32(w, _n); if (_n && s->pViewOffsets) vfl_vk_w_bytes(w, s->pViewOffsets, _n * (uint32_t)sizeof(*s->pViewOffsets)); }
    { uint32_t _n = (uint32_t)(s->correlationMaskCount); vfl_vk_w_u32(w, _n); if (_n && s->pCorrelationMasks) vfl_vk_w_bytes(w, s->pCorrelationMasks, _n * (uint32_t)sizeof(*s->pCorrelationMasks)); }
}

static void vfl_vk_unpack_VkRenderPassMultiviewCreateInfo(VflVkReader *r, VkRenderPassMultiviewCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pViewMasks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pViewMasks)); s->pViewMasks = _p; } else s->pViewMasks = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pViewOffsets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pViewOffsets)); s->pViewOffsets = _p; } else s->pViewOffsets = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCorrelationMasks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCorrelationMasks)); s->pCorrelationMasks = _p; } else s->pCorrelationMasks = NULL; }
}
static void vfl_vk_pack_VkRenderPassMultiviewCreateInfoKHR(VflVkWriter *w, const VkRenderPassMultiviewCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderPassMultiviewCreateInfoKHR(VflVkReader *r, VkRenderPassMultiviewCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSurfaceCapabilities2EXT(VflVkWriter *w, const VkSurfaceCapabilities2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceCapabilities2EXT(VflVkReader *r, VkSurfaceCapabilities2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayPowerInfoEXT(VflVkWriter *w, const VkDisplayPowerInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayPowerInfoEXT(VflVkReader *r, VkDisplayPowerInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceEventInfoEXT(VflVkWriter *w, const VkDeviceEventInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceEventInfoEXT(VflVkReader *r, VkDeviceEventInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayEventInfoEXT(VflVkWriter *w, const VkDisplayEventInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayEventInfoEXT(VflVkReader *r, VkDisplayEventInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainCounterCreateInfoEXT(VflVkWriter *w, const VkSwapchainCounterCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainCounterCreateInfoEXT(VflVkReader *r, VkSwapchainCounterCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceGroupPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceGroupPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceGroupPropertiesKHR(VflVkReader *r, VkPhysicalDeviceGroupPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryAllocateFlagsInfo(VflVkWriter *w, const VkMemoryAllocateFlagsInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryAllocateFlagsInfo(VflVkReader *r, VkMemoryAllocateFlagsInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryAllocateFlagsInfoKHR(VflVkWriter *w, const VkMemoryAllocateFlagsInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryAllocateFlagsInfoKHR(VflVkReader *r, VkMemoryAllocateFlagsInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindBufferMemoryInfoKHR(VflVkWriter *w, const VkBindBufferMemoryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindBufferMemoryInfoKHR(VflVkReader *r, VkBindBufferMemoryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindBufferMemoryDeviceGroupInfo(VflVkWriter *w, const VkBindBufferMemoryDeviceGroupInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->deviceIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pDeviceIndices) vfl_vk_w_bytes(w, s->pDeviceIndices, _n * (uint32_t)sizeof(*s->pDeviceIndices)); }
}

static void vfl_vk_unpack_VkBindBufferMemoryDeviceGroupInfo(VflVkReader *r, VkBindBufferMemoryDeviceGroupInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDeviceIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDeviceIndices)); s->pDeviceIndices = _p; } else s->pDeviceIndices = NULL; }
}
static void vfl_vk_pack_VkBindBufferMemoryDeviceGroupInfoKHR(VflVkWriter *w, const VkBindBufferMemoryDeviceGroupInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindBufferMemoryDeviceGroupInfoKHR(VflVkReader *r, VkBindBufferMemoryDeviceGroupInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindImageMemoryInfoKHR(VflVkWriter *w, const VkBindImageMemoryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindImageMemoryInfoKHR(VflVkReader *r, VkBindImageMemoryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindImageMemoryDeviceGroupInfo(VflVkWriter *w, const VkBindImageMemoryDeviceGroupInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->deviceIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pDeviceIndices) vfl_vk_w_bytes(w, s->pDeviceIndices, _n * (uint32_t)sizeof(*s->pDeviceIndices)); }
    { uint32_t _n = (uint32_t)(s->splitInstanceBindRegionCount); vfl_vk_w_u32(w, _n); if (_n && s->pSplitInstanceBindRegions) vfl_vk_w_bytes(w, s->pSplitInstanceBindRegions, _n * (uint32_t)sizeof(*s->pSplitInstanceBindRegions)); }
}

static void vfl_vk_unpack_VkBindImageMemoryDeviceGroupInfo(VflVkReader *r, VkBindImageMemoryDeviceGroupInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDeviceIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDeviceIndices)); s->pDeviceIndices = _p; } else s->pDeviceIndices = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSplitInstanceBindRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSplitInstanceBindRegions)); s->pSplitInstanceBindRegions = _p; } else s->pSplitInstanceBindRegions = NULL; }
}
static void vfl_vk_pack_VkBindImageMemoryDeviceGroupInfoKHR(VflVkWriter *w, const VkBindImageMemoryDeviceGroupInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindImageMemoryDeviceGroupInfoKHR(VflVkReader *r, VkBindImageMemoryDeviceGroupInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceGroupRenderPassBeginInfo(VflVkWriter *w, const VkDeviceGroupRenderPassBeginInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->deviceRenderAreaCount); vfl_vk_w_u32(w, _n); if (_n && s->pDeviceRenderAreas) vfl_vk_w_bytes(w, s->pDeviceRenderAreas, _n * (uint32_t)sizeof(*s->pDeviceRenderAreas)); }
}

static void vfl_vk_unpack_VkDeviceGroupRenderPassBeginInfo(VflVkReader *r, VkDeviceGroupRenderPassBeginInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDeviceRenderAreas)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDeviceRenderAreas)); s->pDeviceRenderAreas = _p; } else s->pDeviceRenderAreas = NULL; }
}
static void vfl_vk_pack_VkDeviceGroupRenderPassBeginInfoKHR(VflVkWriter *w, const VkDeviceGroupRenderPassBeginInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceGroupRenderPassBeginInfoKHR(VflVkReader *r, VkDeviceGroupRenderPassBeginInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceGroupCommandBufferBeginInfo(VflVkWriter *w, const VkDeviceGroupCommandBufferBeginInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceGroupCommandBufferBeginInfo(VflVkReader *r, VkDeviceGroupCommandBufferBeginInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceGroupCommandBufferBeginInfoKHR(VflVkWriter *w, const VkDeviceGroupCommandBufferBeginInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceGroupCommandBufferBeginInfoKHR(VflVkReader *r, VkDeviceGroupCommandBufferBeginInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceGroupSubmitInfo(VflVkWriter *w, const VkDeviceGroupSubmitInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->waitSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pWaitSemaphoreDeviceIndices) vfl_vk_w_bytes(w, s->pWaitSemaphoreDeviceIndices, _n * (uint32_t)sizeof(*s->pWaitSemaphoreDeviceIndices)); }
    { uint32_t _n = (uint32_t)(s->commandBufferCount); vfl_vk_w_u32(w, _n); if (_n && s->pCommandBufferDeviceMasks) vfl_vk_w_bytes(w, s->pCommandBufferDeviceMasks, _n * (uint32_t)sizeof(*s->pCommandBufferDeviceMasks)); }
    { uint32_t _n = (uint32_t)(s->signalSemaphoreCount); vfl_vk_w_u32(w, _n); if (_n && s->pSignalSemaphoreDeviceIndices) vfl_vk_w_bytes(w, s->pSignalSemaphoreDeviceIndices, _n * (uint32_t)sizeof(*s->pSignalSemaphoreDeviceIndices)); }
}

static void vfl_vk_unpack_VkDeviceGroupSubmitInfo(VflVkReader *r, VkDeviceGroupSubmitInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pWaitSemaphoreDeviceIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pWaitSemaphoreDeviceIndices)); s->pWaitSemaphoreDeviceIndices = _p; } else s->pWaitSemaphoreDeviceIndices = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCommandBufferDeviceMasks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCommandBufferDeviceMasks)); s->pCommandBufferDeviceMasks = _p; } else s->pCommandBufferDeviceMasks = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSignalSemaphoreDeviceIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSignalSemaphoreDeviceIndices)); s->pSignalSemaphoreDeviceIndices = _p; } else s->pSignalSemaphoreDeviceIndices = NULL; }
}
static void vfl_vk_pack_VkDeviceGroupSubmitInfoKHR(VflVkWriter *w, const VkDeviceGroupSubmitInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceGroupSubmitInfoKHR(VflVkReader *r, VkDeviceGroupSubmitInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceGroupBindSparseInfo(VflVkWriter *w, const VkDeviceGroupBindSparseInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceGroupBindSparseInfo(VflVkReader *r, VkDeviceGroupBindSparseInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceGroupBindSparseInfoKHR(VflVkWriter *w, const VkDeviceGroupBindSparseInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceGroupBindSparseInfoKHR(VflVkReader *r, VkDeviceGroupBindSparseInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageSwapchainCreateInfoKHR(VflVkWriter *w, const VkImageSwapchainCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageSwapchainCreateInfoKHR(VflVkReader *r, VkImageSwapchainCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindImageMemorySwapchainInfoKHR(VflVkWriter *w, const VkBindImageMemorySwapchainInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindImageMemorySwapchainInfoKHR(VflVkReader *r, VkBindImageMemorySwapchainInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceGroupPresentInfoKHR(VflVkWriter *w, const VkDeviceGroupPresentInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pDeviceMasks) vfl_vk_w_bytes(w, s->pDeviceMasks, _n * (uint32_t)sizeof(*s->pDeviceMasks)); }
}

static void vfl_vk_unpack_VkDeviceGroupPresentInfoKHR(VflVkReader *r, VkDeviceGroupPresentInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDeviceMasks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDeviceMasks)); s->pDeviceMasks = _p; } else s->pDeviceMasks = NULL; }
}
static void vfl_vk_pack_VkDeviceGroupDeviceCreateInfo(VflVkWriter *w, const VkDeviceGroupDeviceCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->physicalDeviceCount); vfl_vk_w_u32(w, _n); if (_n && s->pPhysicalDevices) vfl_vk_w_bytes(w, s->pPhysicalDevices, _n * (uint32_t)sizeof(*s->pPhysicalDevices)); }
}

static void vfl_vk_unpack_VkDeviceGroupDeviceCreateInfo(VflVkReader *r, VkDeviceGroupDeviceCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPhysicalDevices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPhysicalDevices)); s->pPhysicalDevices = _p; } else s->pPhysicalDevices = NULL; }
}
static void vfl_vk_pack_VkDeviceGroupDeviceCreateInfoKHR(VflVkWriter *w, const VkDeviceGroupDeviceCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceGroupDeviceCreateInfoKHR(VflVkReader *r, VkDeviceGroupDeviceCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceGroupSwapchainCreateInfoKHR(VflVkWriter *w, const VkDeviceGroupSwapchainCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceGroupSwapchainCreateInfoKHR(VflVkReader *r, VkDeviceGroupSwapchainCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorUpdateTemplateEntryKHR(VflVkWriter *w, const VkDescriptorUpdateTemplateEntryKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorUpdateTemplateEntryKHR(VflVkReader *r, VkDescriptorUpdateTemplateEntryKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorUpdateTemplateCreateInfoKHR(VflVkWriter *w, const VkDescriptorUpdateTemplateCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorUpdateTemplateCreateInfoKHR(VflVkReader *r, VkDescriptorUpdateTemplateCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkXYColorEXT(VflVkWriter *w, const VkXYColorEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkXYColorEXT(VflVkReader *r, VkXYColorEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePresentIdFeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePresentIdFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentIdFeaturesKHR(VflVkReader *r, VkPhysicalDevicePresentIdFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPresentIdKHR(VflVkWriter *w, const VkPresentIdKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentIds) vfl_vk_w_bytes(w, s->pPresentIds, _n * (uint32_t)sizeof(*s->pPresentIds)); }
}

static void vfl_vk_unpack_VkPresentIdKHR(VflVkReader *r, VkPresentIdKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentIds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentIds)); s->pPresentIds = _p; } else s->pPresentIds = NULL; }
}
static void vfl_vk_pack_VkPhysicalDevicePresentId2FeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePresentId2FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentId2FeaturesKHR(VflVkReader *r, VkPhysicalDevicePresentId2FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPresentId2KHR(VflVkWriter *w, const VkPresentId2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentIds) vfl_vk_w_bytes(w, s->pPresentIds, _n * (uint32_t)sizeof(*s->pPresentIds)); }
}

static void vfl_vk_unpack_VkPresentId2KHR(VflVkReader *r, VkPresentId2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentIds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentIds)); s->pPresentIds = _p; } else s->pPresentIds = NULL; }
}
static void vfl_vk_pack_VkPresentWait2InfoKHR(VflVkWriter *w, const VkPresentWait2InfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPresentWait2InfoKHR(VflVkReader *r, VkPresentWait2InfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePresentWaitFeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePresentWaitFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentWaitFeaturesKHR(VflVkReader *r, VkPhysicalDevicePresentWaitFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePresentWait2FeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePresentWait2FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentWait2FeaturesKHR(VflVkReader *r, VkPhysicalDevicePresentWait2FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePresentTimingFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePresentTimingFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentTimingFeaturesEXT(VflVkReader *r, VkPhysicalDevicePresentTimingFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPresentTimingSurfaceCapabilitiesEXT(VflVkWriter *w, const VkPresentTimingSurfaceCapabilitiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPresentTimingSurfaceCapabilitiesEXT(VflVkReader *r, VkPresentTimingSurfaceCapabilitiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainTimingPropertiesEXT(VflVkWriter *w, const VkSwapchainTimingPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainTimingPropertiesEXT(VflVkReader *r, VkSwapchainTimingPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainTimeDomainPropertiesEXT(VflVkWriter *w, const VkSwapchainTimeDomainPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->timeDomainCount); vfl_vk_w_u32(w, _n); if (_n && s->pTimeDomains) vfl_vk_w_bytes(w, s->pTimeDomains, _n * (uint32_t)sizeof(*s->pTimeDomains)); }
    { uint32_t _n = (uint32_t)(s->timeDomainCount); vfl_vk_w_u32(w, _n); if (_n && s->pTimeDomainIds) vfl_vk_w_bytes(w, s->pTimeDomainIds, _n * (uint32_t)sizeof(*s->pTimeDomainIds)); }
}

static void vfl_vk_unpack_VkSwapchainTimeDomainPropertiesEXT(VflVkReader *r, VkSwapchainTimeDomainPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTimeDomains)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTimeDomains)); s->pTimeDomains = _p; } else s->pTimeDomains = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTimeDomainIds)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTimeDomainIds)); s->pTimeDomainIds = _p; } else s->pTimeDomainIds = NULL; }
}
static void vfl_vk_pack_VkPresentStageTimeEXT(VflVkWriter *w, const VkPresentStageTimeEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPresentStageTimeEXT(VflVkReader *r, VkPresentStageTimeEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPastPresentationTimingInfoEXT(VflVkWriter *w, const VkPastPresentationTimingInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPastPresentationTimingInfoEXT(VflVkReader *r, VkPastPresentationTimingInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPastPresentationTimingPropertiesEXT(VflVkWriter *w, const VkPastPresentationTimingPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->presentationTimingCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentationTimings) vfl_vk_w_bytes(w, s->pPresentationTimings, _n * (uint32_t)sizeof(*s->pPresentationTimings)); }
}

static void vfl_vk_unpack_VkPastPresentationTimingPropertiesEXT(VflVkReader *r, VkPastPresentationTimingPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentationTimings)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentationTimings)); s->pPresentationTimings = _p; } else s->pPresentationTimings = NULL; }
}
static void vfl_vk_pack_VkPastPresentationTimingEXT(VflVkWriter *w, const VkPastPresentationTimingEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->presentStageCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentStages) vfl_vk_w_bytes(w, s->pPresentStages, _n * (uint32_t)sizeof(*s->pPresentStages)); }
}

static void vfl_vk_unpack_VkPastPresentationTimingEXT(VflVkReader *r, VkPastPresentationTimingEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentStages)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentStages)); s->pPresentStages = _p; } else s->pPresentStages = NULL; }
}
static void vfl_vk_pack_VkPresentTimingsInfoEXT(VflVkWriter *w, const VkPresentTimingsInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pTimingInfos) vfl_vk_w_bytes(w, s->pTimingInfos, _n * (uint32_t)sizeof(*s->pTimingInfos)); }
}

static void vfl_vk_unpack_VkPresentTimingsInfoEXT(VflVkReader *r, VkPresentTimingsInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTimingInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTimingInfos)); s->pTimingInfos = _p; } else s->pTimingInfos = NULL; }
}
static void vfl_vk_pack_VkPresentTimingInfoEXT(VflVkWriter *w, const VkPresentTimingInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPresentTimingInfoEXT(VflVkReader *r, VkPresentTimingInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainCalibratedTimestampInfoEXT(VflVkWriter *w, const VkSwapchainCalibratedTimestampInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainCalibratedTimestampInfoEXT(VflVkReader *r, VkSwapchainCalibratedTimestampInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkHdrMetadataEXT(VflVkWriter *w, const VkHdrMetadataEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkHdrMetadataEXT(VflVkReader *r, VkHdrMetadataEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkHdrVividDynamicMetadataHUAWEI(VflVkWriter *w, const VkHdrVividDynamicMetadataHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dynamicMetadataSize); vfl_vk_w_u32(w, _n); if (_n && s->pDynamicMetadata) vfl_vk_w_bytes(w, s->pDynamicMetadata, _n * (uint32_t)sizeof(*s->pDynamicMetadata)); }
}

static void vfl_vk_unpack_VkHdrVividDynamicMetadataHUAWEI(VflVkReader *r, VkHdrVividDynamicMetadataHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDynamicMetadata)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDynamicMetadata)); s->pDynamicMetadata = _p; } else s->pDynamicMetadata = NULL; }
}
static void vfl_vk_pack_VkHdrSmpteSt209450GOOGLE(VflVkWriter *w, const VkHdrSmpteSt209450GOOGLE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->metadataSize); vfl_vk_w_u32(w, _n); if (_n && s->pMetadata) vfl_vk_w_bytes(w, s->pMetadata, _n * (uint32_t)sizeof(*s->pMetadata)); }
}

static void vfl_vk_unpack_VkHdrSmpteSt209450GOOGLE(VflVkReader *r, VkHdrSmpteSt209450GOOGLE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pMetadata)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pMetadata)); s->pMetadata = _p; } else s->pMetadata = NULL; }
}
static void vfl_vk_pack_VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE(VflVkWriter *w, const VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE(VflVkReader *r, VkSurfaceCapabilitiesHdrSmpteSt209450GOOGLE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayNativeHdrSurfaceCapabilitiesAMD(VflVkWriter *w, const VkDisplayNativeHdrSurfaceCapabilitiesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayNativeHdrSurfaceCapabilitiesAMD(VflVkReader *r, VkDisplayNativeHdrSurfaceCapabilitiesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainDisplayNativeHdrCreateInfoAMD(VflVkWriter *w, const VkSwapchainDisplayNativeHdrCreateInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainDisplayNativeHdrCreateInfoAMD(VflVkReader *r, VkSwapchainDisplayNativeHdrCreateInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRefreshCycleDurationGOOGLE(VflVkWriter *w, const VkRefreshCycleDurationGOOGLE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRefreshCycleDurationGOOGLE(VflVkReader *r, VkRefreshCycleDurationGOOGLE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPastPresentationTimingGOOGLE(VflVkWriter *w, const VkPastPresentationTimingGOOGLE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPastPresentationTimingGOOGLE(VflVkReader *r, VkPastPresentationTimingGOOGLE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPresentTimesInfoGOOGLE(VflVkWriter *w, const VkPresentTimesInfoGOOGLE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pTimes) vfl_vk_w_bytes(w, s->pTimes, _n * (uint32_t)sizeof(*s->pTimes)); }
}

static void vfl_vk_unpack_VkPresentTimesInfoGOOGLE(VflVkReader *r, VkPresentTimesInfoGOOGLE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTimes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTimes)); s->pTimes = _p; } else s->pTimes = NULL; }
}
static void vfl_vk_pack_VkPresentTimeGOOGLE(VflVkWriter *w, const VkPresentTimeGOOGLE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPresentTimeGOOGLE(VflVkReader *r, VkPresentTimeGOOGLE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkViewportWScalingNV(VflVkWriter *w, const VkViewportWScalingNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkViewportWScalingNV(VflVkReader *r, VkViewportWScalingNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineViewportWScalingStateCreateInfoNV(VflVkWriter *w, const VkPipelineViewportWScalingStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->viewportCount); vfl_vk_w_u32(w, _n); if (_n && s->pViewportWScalings) vfl_vk_w_bytes(w, s->pViewportWScalings, _n * (uint32_t)sizeof(*s->pViewportWScalings)); }
}

static void vfl_vk_unpack_VkPipelineViewportWScalingStateCreateInfoNV(VflVkReader *r, VkPipelineViewportWScalingStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pViewportWScalings)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pViewportWScalings)); s->pViewportWScalings = _p; } else s->pViewportWScalings = NULL; }
}
static void vfl_vk_pack_VkViewportSwizzleNV(VflVkWriter *w, const VkViewportSwizzleNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkViewportSwizzleNV(VflVkReader *r, VkViewportSwizzleNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineViewportSwizzleStateCreateInfoNV(VflVkWriter *w, const VkPipelineViewportSwizzleStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->viewportCount); vfl_vk_w_u32(w, _n); if (_n && s->pViewportSwizzles) vfl_vk_w_bytes(w, s->pViewportSwizzles, _n * (uint32_t)sizeof(*s->pViewportSwizzles)); }
}

static void vfl_vk_unpack_VkPipelineViewportSwizzleStateCreateInfoNV(VflVkReader *r, VkPipelineViewportSwizzleStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pViewportSwizzles)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pViewportSwizzles)); s->pViewportSwizzles = _p; } else s->pViewportSwizzles = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceDiscardRectanglePropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceDiscardRectanglePropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDiscardRectanglePropertiesEXT(VflVkReader *r, VkPhysicalDeviceDiscardRectanglePropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineDiscardRectangleStateCreateInfoEXT(VflVkWriter *w, const VkPipelineDiscardRectangleStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->discardRectangleCount); vfl_vk_w_u32(w, _n); if (_n && s->pDiscardRectangles) vfl_vk_w_bytes(w, s->pDiscardRectangles, _n * (uint32_t)sizeof(*s->pDiscardRectangles)); }
}

static void vfl_vk_unpack_VkPipelineDiscardRectangleStateCreateInfoEXT(VflVkReader *r, VkPipelineDiscardRectangleStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDiscardRectangles)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDiscardRectangles)); s->pDiscardRectangles = _p; } else s->pDiscardRectangles = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX(VflVkWriter *w, const VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX(VflVkReader *r, VkPhysicalDeviceMultiviewPerViewAttributesPropertiesNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkInputAttachmentAspectReference(VflVkWriter *w, const VkInputAttachmentAspectReference *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkInputAttachmentAspectReference(VflVkReader *r, VkInputAttachmentAspectReference *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkInputAttachmentAspectReferenceKHR(VflVkWriter *w, const VkInputAttachmentAspectReferenceKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkInputAttachmentAspectReferenceKHR(VflVkReader *r, VkInputAttachmentAspectReferenceKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassInputAttachmentAspectCreateInfo(VflVkWriter *w, const VkRenderPassInputAttachmentAspectCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->aspectReferenceCount); vfl_vk_w_u32(w, _n); if (_n && s->pAspectReferences) vfl_vk_w_bytes(w, s->pAspectReferences, _n * (uint32_t)sizeof(*s->pAspectReferences)); }
}

static void vfl_vk_unpack_VkRenderPassInputAttachmentAspectCreateInfo(VflVkReader *r, VkRenderPassInputAttachmentAspectCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAspectReferences)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAspectReferences)); s->pAspectReferences = _p; } else s->pAspectReferences = NULL; }
}
static void vfl_vk_pack_VkRenderPassInputAttachmentAspectCreateInfoKHR(VflVkWriter *w, const VkRenderPassInputAttachmentAspectCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderPassInputAttachmentAspectCreateInfoKHR(VflVkReader *r, VkRenderPassInputAttachmentAspectCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSurfaceInfo2KHR(VflVkWriter *w, const VkPhysicalDeviceSurfaceInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSurfaceInfo2KHR(VflVkReader *r, VkPhysicalDeviceSurfaceInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfaceCapabilities2KHR(VflVkWriter *w, const VkSurfaceCapabilities2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceCapabilities2KHR(VflVkReader *r, VkSurfaceCapabilities2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfaceFormat2KHR(VflVkWriter *w, const VkSurfaceFormat2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceFormat2KHR(VflVkReader *r, VkSurfaceFormat2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayProperties2KHR(VflVkWriter *w, const VkDisplayProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayProperties2KHR(VflVkReader *r, VkDisplayProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayPlaneProperties2KHR(VflVkWriter *w, const VkDisplayPlaneProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayPlaneProperties2KHR(VflVkReader *r, VkDisplayPlaneProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayModeProperties2KHR(VflVkWriter *w, const VkDisplayModeProperties2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayModeProperties2KHR(VflVkReader *r, VkDisplayModeProperties2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayModeStereoPropertiesNV(VflVkWriter *w, const VkDisplayModeStereoPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayModeStereoPropertiesNV(VflVkReader *r, VkDisplayModeStereoPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayPlaneInfo2KHR(VflVkWriter *w, const VkDisplayPlaneInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayPlaneInfo2KHR(VflVkReader *r, VkDisplayPlaneInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDisplayPlaneCapabilities2KHR(VflVkWriter *w, const VkDisplayPlaneCapabilities2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDisplayPlaneCapabilities2KHR(VflVkReader *r, VkDisplayPlaneCapabilities2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSharedPresentSurfaceCapabilitiesKHR(VflVkWriter *w, const VkSharedPresentSurfaceCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSharedPresentSurfaceCapabilitiesKHR(VflVkReader *r, VkSharedPresentSurfaceCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainFlagsSurfaceCapabilitiesEXT(VflVkWriter *w, const VkSwapchainFlagsSurfaceCapabilitiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainFlagsSurfaceCapabilitiesEXT(VflVkReader *r, VkSwapchainFlagsSurfaceCapabilitiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSharedPresentSurfaceCapabilities2KHR(VflVkWriter *w, const VkSharedPresentSurfaceCapabilities2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSharedPresentSurfaceCapabilities2KHR(VflVkReader *r, VkSharedPresentSurfaceCapabilities2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevice16BitStorageFeatures(VflVkWriter *w, const VkPhysicalDevice16BitStorageFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevice16BitStorageFeatures(VflVkReader *r, VkPhysicalDevice16BitStorageFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevice16BitStorageFeaturesKHR(VflVkWriter *w, const VkPhysicalDevice16BitStorageFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevice16BitStorageFeaturesKHR(VflVkReader *r, VkPhysicalDevice16BitStorageFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSubgroupProperties(VflVkWriter *w, const VkPhysicalDeviceSubgroupProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSubgroupProperties(VflVkReader *r, VkPhysicalDeviceSubgroupProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures(VflVkReader *r, VkPhysicalDeviceShaderSubgroupExtendedTypesFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSubgroupExtendedTypesFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderSubgroupExtendedTypesFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSubgroupExtendedTypesFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderSubgroupExtendedTypesFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferMemoryRequirementsInfo2KHR(VflVkWriter *w, const VkBufferMemoryRequirementsInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferMemoryRequirementsInfo2KHR(VflVkReader *r, VkBufferMemoryRequirementsInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceBufferMemoryRequirementsKHR(VflVkWriter *w, const VkDeviceBufferMemoryRequirementsKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceBufferMemoryRequirementsKHR(VflVkReader *r, VkDeviceBufferMemoryRequirementsKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageMemoryRequirementsInfo2KHR(VflVkWriter *w, const VkImageMemoryRequirementsInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageMemoryRequirementsInfo2KHR(VflVkReader *r, VkImageMemoryRequirementsInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageSparseMemoryRequirementsInfo2KHR(VflVkWriter *w, const VkImageSparseMemoryRequirementsInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageSparseMemoryRequirementsInfo2KHR(VflVkReader *r, VkImageSparseMemoryRequirementsInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceImageMemoryRequirementsKHR(VflVkWriter *w, const VkDeviceImageMemoryRequirementsKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceImageMemoryRequirementsKHR(VflVkReader *r, VkDeviceImageMemoryRequirementsKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryRequirements2KHR(VflVkWriter *w, const VkMemoryRequirements2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryRequirements2KHR(VflVkReader *r, VkMemoryRequirements2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSparseImageMemoryRequirements2KHR(VflVkWriter *w, const VkSparseImageMemoryRequirements2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSparseImageMemoryRequirements2KHR(VflVkReader *r, VkSparseImageMemoryRequirements2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePointClippingProperties(VflVkWriter *w, const VkPhysicalDevicePointClippingProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePointClippingProperties(VflVkReader *r, VkPhysicalDevicePointClippingProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePointClippingPropertiesKHR(VflVkWriter *w, const VkPhysicalDevicePointClippingPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePointClippingPropertiesKHR(VflVkReader *r, VkPhysicalDevicePointClippingPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryDedicatedRequirements(VflVkWriter *w, const VkMemoryDedicatedRequirements *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryDedicatedRequirements(VflVkReader *r, VkMemoryDedicatedRequirements *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryDedicatedRequirementsKHR(VflVkWriter *w, const VkMemoryDedicatedRequirementsKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryDedicatedRequirementsKHR(VflVkReader *r, VkMemoryDedicatedRequirementsKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryDedicatedAllocateInfo(VflVkWriter *w, const VkMemoryDedicatedAllocateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryDedicatedAllocateInfo(VflVkReader *r, VkMemoryDedicatedAllocateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryDedicatedAllocateInfoKHR(VflVkWriter *w, const VkMemoryDedicatedAllocateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryDedicatedAllocateInfoKHR(VflVkReader *r, VkMemoryDedicatedAllocateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageViewUsageCreateInfo(VflVkWriter *w, const VkImageViewUsageCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewUsageCreateInfo(VflVkReader *r, VkImageViewUsageCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageViewUsage2CreateInfoKHR(VflVkWriter *w, const VkImageViewUsage2CreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewUsage2CreateInfoKHR(VflVkReader *r, VkImageViewUsage2CreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageViewSlicedCreateInfoEXT(VflVkWriter *w, const VkImageViewSlicedCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewSlicedCreateInfoEXT(VflVkReader *r, VkImageViewSlicedCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageViewUsageCreateInfoKHR(VflVkWriter *w, const VkImageViewUsageCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageViewUsageCreateInfoKHR(VflVkReader *r, VkImageViewUsageCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineTessellationDomainOriginStateCreateInfo(VflVkWriter *w, const VkPipelineTessellationDomainOriginStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineTessellationDomainOriginStateCreateInfo(VflVkReader *r, VkPipelineTessellationDomainOriginStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineTessellationDomainOriginStateCreateInfoKHR(VflVkWriter *w, const VkPipelineTessellationDomainOriginStateCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineTessellationDomainOriginStateCreateInfoKHR(VflVkReader *r, VkPipelineTessellationDomainOriginStateCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSamplerYcbcrConversionInfo(VflVkWriter *w, const VkSamplerYcbcrConversionInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerYcbcrConversionInfo(VflVkReader *r, VkSamplerYcbcrConversionInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerYcbcrConversionInfoKHR(VflVkWriter *w, const VkSamplerYcbcrConversionInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSamplerYcbcrConversionInfoKHR(VflVkReader *r, VkSamplerYcbcrConversionInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSamplerYcbcrConversionCreateInfoKHR(VflVkWriter *w, const VkSamplerYcbcrConversionCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSamplerYcbcrConversionCreateInfoKHR(VflVkReader *r, VkSamplerYcbcrConversionCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindImagePlaneMemoryInfo(VflVkWriter *w, const VkBindImagePlaneMemoryInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindImagePlaneMemoryInfo(VflVkReader *r, VkBindImagePlaneMemoryInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindImagePlaneMemoryInfoKHR(VflVkWriter *w, const VkBindImagePlaneMemoryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindImagePlaneMemoryInfoKHR(VflVkReader *r, VkBindImagePlaneMemoryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImagePlaneMemoryRequirementsInfo(VflVkWriter *w, const VkImagePlaneMemoryRequirementsInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImagePlaneMemoryRequirementsInfo(VflVkReader *r, VkImagePlaneMemoryRequirementsInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImagePlaneMemoryRequirementsInfoKHR(VflVkWriter *w, const VkImagePlaneMemoryRequirementsInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImagePlaneMemoryRequirementsInfoKHR(VflVkReader *r, VkImagePlaneMemoryRequirementsInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSamplerYcbcrConversionFeatures(VflVkWriter *w, const VkPhysicalDeviceSamplerYcbcrConversionFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSamplerYcbcrConversionFeatures(VflVkReader *r, VkPhysicalDeviceSamplerYcbcrConversionFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSamplerYcbcrConversionFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceSamplerYcbcrConversionFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSamplerYcbcrConversionFeaturesKHR(VflVkReader *r, VkPhysicalDeviceSamplerYcbcrConversionFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSamplerYcbcrConversionImageFormatProperties(VflVkWriter *w, const VkSamplerYcbcrConversionImageFormatProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerYcbcrConversionImageFormatProperties(VflVkReader *r, VkSamplerYcbcrConversionImageFormatProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerYcbcrConversionImageFormatPropertiesKHR(VflVkWriter *w, const VkSamplerYcbcrConversionImageFormatPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSamplerYcbcrConversionImageFormatPropertiesKHR(VflVkReader *r, VkSamplerYcbcrConversionImageFormatPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkTextureLODGatherFormatPropertiesAMD(VflVkWriter *w, const VkTextureLODGatherFormatPropertiesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTextureLODGatherFormatPropertiesAMD(VflVkReader *r, VkTextureLODGatherFormatPropertiesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkProtectedSubmitInfo(VflVkWriter *w, const VkProtectedSubmitInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkProtectedSubmitInfo(VflVkReader *r, VkProtectedSubmitInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceProtectedMemoryFeatures(VflVkWriter *w, const VkPhysicalDeviceProtectedMemoryFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceProtectedMemoryFeatures(VflVkReader *r, VkPhysicalDeviceProtectedMemoryFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceProtectedMemoryProperties(VflVkWriter *w, const VkPhysicalDeviceProtectedMemoryProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceProtectedMemoryProperties(VflVkReader *r, VkPhysicalDeviceProtectedMemoryProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineCoverageToColorStateCreateInfoNV(VflVkWriter *w, const VkPipelineCoverageToColorStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineCoverageToColorStateCreateInfoNV(VflVkReader *r, VkPipelineCoverageToColorStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSamplerFilterMinmaxProperties(VflVkWriter *w, const VkPhysicalDeviceSamplerFilterMinmaxProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSamplerFilterMinmaxProperties(VflVkReader *r, VkPhysicalDeviceSamplerFilterMinmaxProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSamplerFilterMinmaxPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceSamplerFilterMinmaxPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSamplerFilterMinmaxPropertiesEXT(VflVkReader *r, VkPhysicalDeviceSamplerFilterMinmaxPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSampleLocationEXT(VflVkWriter *w, const VkSampleLocationEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSampleLocationEXT(VflVkReader *r, VkSampleLocationEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSampleLocationsInfoEXT(VflVkWriter *w, const VkSampleLocationsInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->sampleLocationsCount); vfl_vk_w_u32(w, _n); if (_n && s->pSampleLocations) vfl_vk_w_bytes(w, s->pSampleLocations, _n * (uint32_t)sizeof(*s->pSampleLocations)); }
}

static void vfl_vk_unpack_VkSampleLocationsInfoEXT(VflVkReader *r, VkSampleLocationsInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSampleLocations)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSampleLocations)); s->pSampleLocations = _p; } else s->pSampleLocations = NULL; }
}
static void vfl_vk_pack_VkAttachmentSampleLocationsEXT(VflVkWriter *w, const VkAttachmentSampleLocationsEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentSampleLocationsEXT(VflVkReader *r, VkAttachmentSampleLocationsEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassSampleLocationsEXT(VflVkWriter *w, const VkSubpassSampleLocationsEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassSampleLocationsEXT(VflVkReader *r, VkSubpassSampleLocationsEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassSampleLocationsBeginInfoEXT(VflVkWriter *w, const VkRenderPassSampleLocationsBeginInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentInitialSampleLocationsCount); vfl_vk_w_u32(w, _n); if (_n && s->pAttachmentInitialSampleLocations) vfl_vk_w_bytes(w, s->pAttachmentInitialSampleLocations, _n * (uint32_t)sizeof(*s->pAttachmentInitialSampleLocations)); }
    { uint32_t _n = (uint32_t)(s->postSubpassSampleLocationsCount); vfl_vk_w_u32(w, _n); if (_n && s->pPostSubpassSampleLocations) vfl_vk_w_bytes(w, s->pPostSubpassSampleLocations, _n * (uint32_t)sizeof(*s->pPostSubpassSampleLocations)); }
}

static void vfl_vk_unpack_VkRenderPassSampleLocationsBeginInfoEXT(VflVkReader *r, VkRenderPassSampleLocationsBeginInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAttachmentInitialSampleLocations)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAttachmentInitialSampleLocations)); s->pAttachmentInitialSampleLocations = _p; } else s->pAttachmentInitialSampleLocations = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPostSubpassSampleLocations)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPostSubpassSampleLocations)); s->pPostSubpassSampleLocations = _p; } else s->pPostSubpassSampleLocations = NULL; }
}
static void vfl_vk_pack_VkPipelineSampleLocationsStateCreateInfoEXT(VflVkWriter *w, const VkPipelineSampleLocationsStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineSampleLocationsStateCreateInfoEXT(VflVkReader *r, VkPipelineSampleLocationsStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSampleLocationsPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceSampleLocationsPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSampleLocationsPropertiesEXT(VflVkReader *r, VkPhysicalDeviceSampleLocationsPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMultisamplePropertiesEXT(VflVkWriter *w, const VkMultisamplePropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMultisamplePropertiesEXT(VflVkReader *r, VkMultisamplePropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerReductionModeCreateInfo(VflVkWriter *w, const VkSamplerReductionModeCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerReductionModeCreateInfo(VflVkReader *r, VkSamplerReductionModeCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerReductionModeCreateInfoEXT(VflVkWriter *w, const VkSamplerReductionModeCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSamplerReductionModeCreateInfoEXT(VflVkReader *r, VkSamplerReductionModeCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT(VflVkReader *r, VkPhysicalDeviceBlendOperationAdvancedFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultiDrawFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMultiDrawFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiDrawFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMultiDrawFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT(VflVkReader *r, VkPhysicalDeviceBlendOperationAdvancedPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineColorBlendAdvancedStateCreateInfoEXT(VflVkWriter *w, const VkPipelineColorBlendAdvancedStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineColorBlendAdvancedStateCreateInfoEXT(VflVkReader *r, VkPipelineColorBlendAdvancedStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceInlineUniformBlockFeatures(VflVkWriter *w, const VkPhysicalDeviceInlineUniformBlockFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceInlineUniformBlockFeatures(VflVkReader *r, VkPhysicalDeviceInlineUniformBlockFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceInlineUniformBlockFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceInlineUniformBlockFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceInlineUniformBlockFeaturesEXT(VflVkReader *r, VkPhysicalDeviceInlineUniformBlockFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceInlineUniformBlockProperties(VflVkWriter *w, const VkPhysicalDeviceInlineUniformBlockProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceInlineUniformBlockProperties(VflVkReader *r, VkPhysicalDeviceInlineUniformBlockProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceInlineUniformBlockPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceInlineUniformBlockPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceInlineUniformBlockPropertiesEXT(VflVkReader *r, VkPhysicalDeviceInlineUniformBlockPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkWriteDescriptorSetInlineUniformBlock(VflVkWriter *w, const VkWriteDescriptorSetInlineUniformBlock *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dataSize); vfl_vk_w_u32(w, _n); if (_n && s->pData) vfl_vk_w_bytes(w, s->pData, _n * (uint32_t)sizeof(*s->pData)); }
}

static void vfl_vk_unpack_VkWriteDescriptorSetInlineUniformBlock(VflVkReader *r, VkWriteDescriptorSetInlineUniformBlock *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pData)); s->pData = _p; } else s->pData = NULL; }
}
static void vfl_vk_pack_VkWriteDescriptorSetInlineUniformBlockEXT(VflVkWriter *w, const VkWriteDescriptorSetInlineUniformBlockEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkWriteDescriptorSetInlineUniformBlockEXT(VflVkReader *r, VkWriteDescriptorSetInlineUniformBlockEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorPoolInlineUniformBlockCreateInfo(VflVkWriter *w, const VkDescriptorPoolInlineUniformBlockCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorPoolInlineUniformBlockCreateInfo(VflVkReader *r, VkDescriptorPoolInlineUniformBlockCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorPoolInlineUniformBlockCreateInfoEXT(VflVkWriter *w, const VkDescriptorPoolInlineUniformBlockCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorPoolInlineUniformBlockCreateInfoEXT(VflVkReader *r, VkDescriptorPoolInlineUniformBlockCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineCoverageModulationStateCreateInfoNV(VflVkWriter *w, const VkPipelineCoverageModulationStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->coverageModulationTableCount); vfl_vk_w_u32(w, _n); if (_n && s->pCoverageModulationTable) vfl_vk_w_bytes(w, s->pCoverageModulationTable, _n * (uint32_t)sizeof(*s->pCoverageModulationTable)); }
}

static void vfl_vk_unpack_VkPipelineCoverageModulationStateCreateInfoNV(VflVkReader *r, VkPipelineCoverageModulationStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCoverageModulationTable)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCoverageModulationTable)); s->pCoverageModulationTable = _p; } else s->pCoverageModulationTable = NULL; }
}
static void vfl_vk_pack_VkImageFormatListCreateInfo(VflVkWriter *w, const VkImageFormatListCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->viewFormatCount); vfl_vk_w_u32(w, _n); if (_n && s->pViewFormats) vfl_vk_w_bytes(w, s->pViewFormats, _n * (uint32_t)sizeof(*s->pViewFormats)); }
}

static void vfl_vk_unpack_VkImageFormatListCreateInfo(VflVkReader *r, VkImageFormatListCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pViewFormats)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pViewFormats)); s->pViewFormats = _p; } else s->pViewFormats = NULL; }
}
static void vfl_vk_pack_VkImageFormatListCreateInfoKHR(VflVkWriter *w, const VkImageFormatListCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageFormatListCreateInfoKHR(VflVkReader *r, VkImageFormatListCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkValidationCacheCreateInfoEXT(VflVkWriter *w, const VkValidationCacheCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->initialDataSize); vfl_vk_w_u32(w, _n); if (_n && s->pInitialData) vfl_vk_w_bytes(w, s->pInitialData, _n * (uint32_t)sizeof(*s->pInitialData)); }
}

static void vfl_vk_unpack_VkValidationCacheCreateInfoEXT(VflVkReader *r, VkValidationCacheCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pInitialData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pInitialData)); s->pInitialData = _p; } else s->pInitialData = NULL; }
}
static void vfl_vk_pack_VkShaderModuleValidationCacheCreateInfoEXT(VflVkWriter *w, const VkShaderModuleValidationCacheCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkShaderModuleValidationCacheCreateInfoEXT(VflVkReader *r, VkShaderModuleValidationCacheCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance3Properties(VflVkWriter *w, const VkPhysicalDeviceMaintenance3Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance3Properties(VflVkReader *r, VkPhysicalDeviceMaintenance3Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance3PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance3PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance3PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance3PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance4Features(VflVkWriter *w, const VkPhysicalDeviceMaintenance4Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance4Features(VflVkReader *r, VkPhysicalDeviceMaintenance4Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance4FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance4FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance4FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance4FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance4Properties(VflVkWriter *w, const VkPhysicalDeviceMaintenance4Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance4Properties(VflVkReader *r, VkPhysicalDeviceMaintenance4Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance4PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance4PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance4PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance4PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance5Features(VflVkWriter *w, const VkPhysicalDeviceMaintenance5Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance5Features(VflVkReader *r, VkPhysicalDeviceMaintenance5Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance5FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance5FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance5FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance5FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance5Properties(VflVkWriter *w, const VkPhysicalDeviceMaintenance5Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance5Properties(VflVkReader *r, VkPhysicalDeviceMaintenance5Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance5PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance5PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance5PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance5PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance6Features(VflVkWriter *w, const VkPhysicalDeviceMaintenance6Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance6Features(VflVkReader *r, VkPhysicalDeviceMaintenance6Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance6FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance6FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance6FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance6FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance6Properties(VflVkWriter *w, const VkPhysicalDeviceMaintenance6Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance6Properties(VflVkReader *r, VkPhysicalDeviceMaintenance6Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance6PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance6PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance6PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance6PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance7FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance7FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance7FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance7FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance7PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance7PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance7PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance7PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLayeredApiPropertiesListKHR(VflVkWriter *w, const VkPhysicalDeviceLayeredApiPropertiesListKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->layeredApiCount); vfl_vk_w_u32(w, _n); if (_n && s->pLayeredApis) vfl_vk_w_bytes(w, s->pLayeredApis, _n * (uint32_t)sizeof(*s->pLayeredApis)); }
}

static void vfl_vk_unpack_VkPhysicalDeviceLayeredApiPropertiesListKHR(VflVkReader *r, VkPhysicalDeviceLayeredApiPropertiesListKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pLayeredApis)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pLayeredApis)); s->pLayeredApis = _p; } else s->pLayeredApis = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceLayeredApiPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceLayeredApiPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLayeredApiPropertiesKHR(VflVkReader *r, VkPhysicalDeviceLayeredApiPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLayeredApiVulkanPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceLayeredApiVulkanPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLayeredApiVulkanPropertiesKHR(VflVkReader *r, VkPhysicalDeviceLayeredApiVulkanPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance8FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance8FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance8FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance8FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance9FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance9FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance9FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance9FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance9PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance9PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance9PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance9PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance11FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance11FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance11FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance11FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance10PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance10PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance10PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance10PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance10FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance10FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance10FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance10FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance12PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance12PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance12PropertiesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance12PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMaintenance12FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceMaintenance12FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMaintenance12FeaturesKHR(VflVkReader *r, VkPhysicalDeviceMaintenance12FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueueFamilyOwnershipTransferPropertiesKHR(VflVkWriter *w, const VkQueueFamilyOwnershipTransferPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyOwnershipTransferPropertiesKHR(VflVkReader *r, VkQueueFamilyOwnershipTransferPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR(VflVkWriter *w, const VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR(VflVkReader *r, VkQueueFamilyOptimalImageTransferGranularityPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderingAreaInfo(VflVkWriter *w, const VkRenderingAreaInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachmentFormats) vfl_vk_w_bytes(w, s->pColorAttachmentFormats, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); }
}

static void vfl_vk_unpack_VkRenderingAreaInfo(VflVkReader *r, VkRenderingAreaInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachmentFormats)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); s->pColorAttachmentFormats = _p; } else s->pColorAttachmentFormats = NULL; }
}
static void vfl_vk_pack_VkRenderingAreaInfoKHR(VflVkWriter *w, const VkRenderingAreaInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderingAreaInfoKHR(VflVkReader *r, VkRenderingAreaInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorSetLayoutSupportKHR(VflVkWriter *w, const VkDescriptorSetLayoutSupportKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorSetLayoutSupportKHR(VflVkReader *r, VkDescriptorSetLayoutSupportKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderDrawParametersFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderDrawParametersFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderDrawParametersFeatures(VflVkReader *r, VkPhysicalDeviceShaderDrawParametersFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderDrawParameterFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderDrawParameterFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderDrawParameterFeatures(VflVkReader *r, VkPhysicalDeviceShaderDrawParameterFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderFloat16Int8Features(VflVkWriter *w, const VkPhysicalDeviceShaderFloat16Int8Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderFloat16Int8Features(VflVkReader *r, VkPhysicalDeviceShaderFloat16Int8Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderFloat16Int8FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderFloat16Int8FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderFloat16Int8FeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderFloat16Int8FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceFloat16Int8FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceFloat16Int8FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceFloat16Int8FeaturesKHR(VflVkReader *r, VkPhysicalDeviceFloat16Int8FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceFloatControlsProperties(VflVkWriter *w, const VkPhysicalDeviceFloatControlsProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFloatControlsProperties(VflVkReader *r, VkPhysicalDeviceFloatControlsProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFloatControlsPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceFloatControlsPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceFloatControlsPropertiesKHR(VflVkReader *r, VkPhysicalDeviceFloatControlsPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceHostQueryResetFeatures(VflVkWriter *w, const VkPhysicalDeviceHostQueryResetFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceHostQueryResetFeatures(VflVkReader *r, VkPhysicalDeviceHostQueryResetFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceHostQueryResetFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceHostQueryResetFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceHostQueryResetFeaturesEXT(VflVkReader *r, VkPhysicalDeviceHostQueryResetFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkShaderResourceUsageAMD(VflVkWriter *w, const VkShaderResourceUsageAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkShaderResourceUsageAMD(VflVkReader *r, VkShaderResourceUsageAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkShaderStatisticsInfoAMD(VflVkWriter *w, const VkShaderStatisticsInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkShaderStatisticsInfoAMD(VflVkReader *r, VkShaderStatisticsInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceElapsedTimerQueryFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceQueueGlobalPriorityCreateInfo(VflVkWriter *w, const VkDeviceQueueGlobalPriorityCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceQueueGlobalPriorityCreateInfo(VflVkReader *r, VkDeviceQueueGlobalPriorityCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceQueueGlobalPriorityCreateInfoKHR(VflVkWriter *w, const VkDeviceQueueGlobalPriorityCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceQueueGlobalPriorityCreateInfoKHR(VflVkReader *r, VkDeviceQueueGlobalPriorityCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceQueueGlobalPriorityCreateInfoEXT(VflVkWriter *w, const VkDeviceQueueGlobalPriorityCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceQueueGlobalPriorityCreateInfoEXT(VflVkReader *r, VkDeviceQueueGlobalPriorityCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceGlobalPriorityQueryFeatures(VflVkWriter *w, const VkPhysicalDeviceGlobalPriorityQueryFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceGlobalPriorityQueryFeatures(VflVkReader *r, VkPhysicalDeviceGlobalPriorityQueryFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceGlobalPriorityQueryFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceGlobalPriorityQueryFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceGlobalPriorityQueryFeaturesKHR(VflVkReader *r, VkPhysicalDeviceGlobalPriorityQueryFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceGlobalPriorityQueryFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceGlobalPriorityQueryFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceGlobalPriorityQueryFeaturesEXT(VflVkReader *r, VkPhysicalDeviceGlobalPriorityQueryFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyGlobalPriorityProperties(VflVkWriter *w, const VkQueueFamilyGlobalPriorityProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyGlobalPriorityProperties(VflVkReader *r, VkQueueFamilyGlobalPriorityProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueueFamilyGlobalPriorityPropertiesKHR(VflVkWriter *w, const VkQueueFamilyGlobalPriorityPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkQueueFamilyGlobalPriorityPropertiesKHR(VflVkReader *r, VkQueueFamilyGlobalPriorityPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyGlobalPriorityPropertiesEXT(VflVkWriter *w, const VkQueueFamilyGlobalPriorityPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkQueueFamilyGlobalPriorityPropertiesEXT(VflVkReader *r, VkQueueFamilyGlobalPriorityPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDebugUtilsObjectNameInfoEXT(VflVkWriter *w, const VkDebugUtilsObjectNameInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pObjectName ? (uint32_t)strlen((const char*)s->pObjectName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pObjectName, _n); }
}

static void vfl_vk_unpack_VkDebugUtilsObjectNameInfoEXT(VflVkReader *r, VkDebugUtilsObjectNameInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pObjectName = _p; } else s->pObjectName = NULL; }
}
static void vfl_vk_pack_VkDebugUtilsObjectTagInfoEXT(VflVkWriter *w, const VkDebugUtilsObjectTagInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->tagSize); vfl_vk_w_u32(w, _n); if (_n && s->pTag) vfl_vk_w_bytes(w, s->pTag, _n * (uint32_t)sizeof(*s->pTag)); }
}

static void vfl_vk_unpack_VkDebugUtilsObjectTagInfoEXT(VflVkReader *r, VkDebugUtilsObjectTagInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTag)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTag)); s->pTag = _p; } else s->pTag = NULL; }
}
static void vfl_vk_pack_VkDebugUtilsLabelEXT(VflVkWriter *w, const VkDebugUtilsLabelEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pLabelName ? (uint32_t)strlen((const char*)s->pLabelName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pLabelName, _n); }
}

static void vfl_vk_unpack_VkDebugUtilsLabelEXT(VflVkReader *r, VkDebugUtilsLabelEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pLabelName = _p; } else s->pLabelName = NULL; }
}
static void vfl_vk_pack_VkDebugUtilsMessengerCreateInfoEXT(VflVkWriter *w, const VkDebugUtilsMessengerCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDebugUtilsMessengerCreateInfoEXT(VflVkReader *r, VkDebugUtilsMessengerCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDebugUtilsMessengerCallbackDataEXT(VflVkWriter *w, const VkDebugUtilsMessengerCallbackDataEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pMessageIdName ? (uint32_t)strlen((const char*)s->pMessageIdName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pMessageIdName, _n); }
    { uint32_t _n = s->pMessage ? (uint32_t)strlen((const char*)s->pMessage) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pMessage, _n); }
    { uint32_t _n = (uint32_t)(s->queueLabelCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueueLabels) vfl_vk_w_bytes(w, s->pQueueLabels, _n * (uint32_t)sizeof(*s->pQueueLabels)); }
    { uint32_t _n = (uint32_t)(s->cmdBufLabelCount); vfl_vk_w_u32(w, _n); if (_n && s->pCmdBufLabels) vfl_vk_w_bytes(w, s->pCmdBufLabels, _n * (uint32_t)sizeof(*s->pCmdBufLabels)); }
    { uint32_t _n = (uint32_t)(s->objectCount); vfl_vk_w_u32(w, _n); if (_n && s->pObjects) vfl_vk_w_bytes(w, s->pObjects, _n * (uint32_t)sizeof(*s->pObjects)); }
}

static void vfl_vk_unpack_VkDebugUtilsMessengerCallbackDataEXT(VflVkReader *r, VkDebugUtilsMessengerCallbackDataEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pMessageIdName = _p; } else s->pMessageIdName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pMessage = _p; } else s->pMessage = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueueLabels)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueueLabels)); s->pQueueLabels = _p; } else s->pQueueLabels = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCmdBufLabels)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCmdBufLabels)); s->pCmdBufLabels = _p; } else s->pCmdBufLabels = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pObjects)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pObjects)); s->pObjects = _p; } else s->pObjects = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceDeviceMemoryReportFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDeviceMemoryReportFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDeviceMemoryReportFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDeviceMemoryReportFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceDeviceMemoryReportCreateInfoEXT(VflVkWriter *w, const VkDeviceDeviceMemoryReportCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDeviceDeviceMemoryReportCreateInfoEXT(VflVkReader *r, VkDeviceDeviceMemoryReportCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDeviceMemoryReportCallbackDataEXT(VflVkWriter *w, const VkDeviceMemoryReportCallbackDataEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceMemoryReportCallbackDataEXT(VflVkReader *r, VkDeviceMemoryReportCallbackDataEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImportMemoryHostPointerInfoEXT(VflVkWriter *w, const VkImportMemoryHostPointerInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkImportMemoryHostPointerInfoEXT(VflVkReader *r, VkImportMemoryHostPointerInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkMemoryHostPointerPropertiesEXT(VflVkWriter *w, const VkMemoryHostPointerPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryHostPointerPropertiesEXT(VflVkReader *r, VkMemoryHostPointerPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalMemoryHostPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceExternalMemoryHostPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalMemoryHostPropertiesEXT(VflVkReader *r, VkPhysicalDeviceExternalMemoryHostPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceConservativeRasterizationPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceConservativeRasterizationPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceConservativeRasterizationPropertiesEXT(VflVkReader *r, VkPhysicalDeviceConservativeRasterizationPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCalibratedTimestampInfoEXT(VflVkWriter *w, const VkCalibratedTimestampInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCalibratedTimestampInfoEXT(VflVkReader *r, VkCalibratedTimestampInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderCorePropertiesAMD(VflVkWriter *w, const VkPhysicalDeviceShaderCorePropertiesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderCorePropertiesAMD(VflVkReader *r, VkPhysicalDeviceShaderCorePropertiesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderCoreProperties2AMD(VflVkWriter *w, const VkPhysicalDeviceShaderCoreProperties2AMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderCoreProperties2AMD(VflVkReader *r, VkPhysicalDeviceShaderCoreProperties2AMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineRasterizationConservativeStateCreateInfoEXT(VflVkWriter *w, const VkPipelineRasterizationConservativeStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRasterizationConservativeStateCreateInfoEXT(VflVkReader *r, VkPipelineRasterizationConservativeStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorIndexingFeatures(VflVkWriter *w, const VkPhysicalDeviceDescriptorIndexingFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorIndexingFeatures(VflVkReader *r, VkPhysicalDeviceDescriptorIndexingFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorIndexingFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDescriptorIndexingFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorIndexingFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDescriptorIndexingFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorIndexingProperties(VflVkWriter *w, const VkPhysicalDeviceDescriptorIndexingProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorIndexingProperties(VflVkReader *r, VkPhysicalDeviceDescriptorIndexingProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorIndexingPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceDescriptorIndexingPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorIndexingPropertiesEXT(VflVkReader *r, VkPhysicalDeviceDescriptorIndexingPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorSetLayoutBindingFlagsCreateInfo(VflVkWriter *w, const VkDescriptorSetLayoutBindingFlagsCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->bindingCount); vfl_vk_w_u32(w, _n); if (_n && s->pBindingFlags) vfl_vk_w_bytes(w, s->pBindingFlags, _n * (uint32_t)sizeof(*s->pBindingFlags)); }
}

static void vfl_vk_unpack_VkDescriptorSetLayoutBindingFlagsCreateInfo(VflVkReader *r, VkDescriptorSetLayoutBindingFlagsCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBindingFlags)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBindingFlags)); s->pBindingFlags = _p; } else s->pBindingFlags = NULL; }
}
static void vfl_vk_pack_VkDescriptorSetLayoutBindingFlagsCreateInfoEXT(VflVkWriter *w, const VkDescriptorSetLayoutBindingFlagsCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorSetLayoutBindingFlagsCreateInfoEXT(VflVkReader *r, VkDescriptorSetLayoutBindingFlagsCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorSetVariableDescriptorCountAllocateInfo(VflVkWriter *w, const VkDescriptorSetVariableDescriptorCountAllocateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->descriptorSetCount); vfl_vk_w_u32(w, _n); if (_n && s->pDescriptorCounts) vfl_vk_w_bytes(w, s->pDescriptorCounts, _n * (uint32_t)sizeof(*s->pDescriptorCounts)); }
}

static void vfl_vk_unpack_VkDescriptorSetVariableDescriptorCountAllocateInfo(VflVkReader *r, VkDescriptorSetVariableDescriptorCountAllocateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDescriptorCounts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDescriptorCounts)); s->pDescriptorCounts = _p; } else s->pDescriptorCounts = NULL; }
}
static void vfl_vk_pack_VkDescriptorSetVariableDescriptorCountAllocateInfoEXT(VflVkWriter *w, const VkDescriptorSetVariableDescriptorCountAllocateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorSetVariableDescriptorCountAllocateInfoEXT(VflVkReader *r, VkDescriptorSetVariableDescriptorCountAllocateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorSetVariableDescriptorCountLayoutSupport(VflVkWriter *w, const VkDescriptorSetVariableDescriptorCountLayoutSupport *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorSetVariableDescriptorCountLayoutSupport(VflVkReader *r, VkDescriptorSetVariableDescriptorCountLayoutSupport *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorSetVariableDescriptorCountLayoutSupportEXT(VflVkWriter *w, const VkDescriptorSetVariableDescriptorCountLayoutSupportEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorSetVariableDescriptorCountLayoutSupportEXT(VflVkReader *r, VkDescriptorSetVariableDescriptorCountLayoutSupportEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentDescription2KHR(VflVkWriter *w, const VkAttachmentDescription2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentDescription2KHR(VflVkReader *r, VkAttachmentDescription2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentReference2KHR(VflVkWriter *w, const VkAttachmentReference2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentReference2KHR(VflVkReader *r, VkAttachmentReference2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassDescription2KHR(VflVkWriter *w, const VkSubpassDescription2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassDescription2KHR(VflVkReader *r, VkSubpassDescription2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassDependency2KHR(VflVkWriter *w, const VkSubpassDependency2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassDependency2KHR(VflVkReader *r, VkSubpassDependency2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassCreateInfo2KHR(VflVkWriter *w, const VkRenderPassCreateInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderPassCreateInfo2KHR(VflVkReader *r, VkRenderPassCreateInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassBeginInfoKHR(VflVkWriter *w, const VkSubpassBeginInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassBeginInfoKHR(VflVkReader *r, VkSubpassBeginInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassEndInfoKHR(VflVkWriter *w, const VkSubpassEndInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassEndInfoKHR(VflVkReader *r, VkSubpassEndInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceTimelineSemaphoreFeatures(VflVkWriter *w, const VkPhysicalDeviceTimelineSemaphoreFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTimelineSemaphoreFeatures(VflVkReader *r, VkPhysicalDeviceTimelineSemaphoreFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTimelineSemaphoreFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceTimelineSemaphoreFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceTimelineSemaphoreFeaturesKHR(VflVkReader *r, VkPhysicalDeviceTimelineSemaphoreFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceTimelineSemaphoreProperties(VflVkWriter *w, const VkPhysicalDeviceTimelineSemaphoreProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTimelineSemaphoreProperties(VflVkReader *r, VkPhysicalDeviceTimelineSemaphoreProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTimelineSemaphorePropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceTimelineSemaphorePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceTimelineSemaphorePropertiesKHR(VflVkReader *r, VkPhysicalDeviceTimelineSemaphorePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSemaphoreTypeCreateInfo(VflVkWriter *w, const VkSemaphoreTypeCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSemaphoreTypeCreateInfo(VflVkReader *r, VkSemaphoreTypeCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSemaphoreTypeCreateInfoKHR(VflVkWriter *w, const VkSemaphoreTypeCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSemaphoreTypeCreateInfoKHR(VflVkReader *r, VkSemaphoreTypeCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkTimelineSemaphoreSubmitInfo(VflVkWriter *w, const VkTimelineSemaphoreSubmitInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->waitSemaphoreValueCount); vfl_vk_w_u32(w, _n); if (_n && s->pWaitSemaphoreValues) vfl_vk_w_bytes(w, s->pWaitSemaphoreValues, _n * (uint32_t)sizeof(*s->pWaitSemaphoreValues)); }
    { uint32_t _n = (uint32_t)(s->signalSemaphoreValueCount); vfl_vk_w_u32(w, _n); if (_n && s->pSignalSemaphoreValues) vfl_vk_w_bytes(w, s->pSignalSemaphoreValues, _n * (uint32_t)sizeof(*s->pSignalSemaphoreValues)); }
}

static void vfl_vk_unpack_VkTimelineSemaphoreSubmitInfo(VflVkReader *r, VkTimelineSemaphoreSubmitInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pWaitSemaphoreValues)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pWaitSemaphoreValues)); s->pWaitSemaphoreValues = _p; } else s->pWaitSemaphoreValues = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSignalSemaphoreValues)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSignalSemaphoreValues)); s->pSignalSemaphoreValues = _p; } else s->pSignalSemaphoreValues = NULL; }
}
static void vfl_vk_pack_VkTimelineSemaphoreSubmitInfoKHR(VflVkWriter *w, const VkTimelineSemaphoreSubmitInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkTimelineSemaphoreSubmitInfoKHR(VflVkReader *r, VkTimelineSemaphoreSubmitInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSemaphoreWaitInfoKHR(VflVkWriter *w, const VkSemaphoreWaitInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSemaphoreWaitInfoKHR(VflVkReader *r, VkSemaphoreWaitInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSemaphoreSignalInfoKHR(VflVkWriter *w, const VkSemaphoreSignalInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSemaphoreSignalInfoKHR(VflVkReader *r, VkSemaphoreSignalInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVertexInputBindingDivisorDescription(VflVkWriter *w, const VkVertexInputBindingDivisorDescription *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVertexInputBindingDivisorDescription(VflVkReader *r, VkVertexInputBindingDivisorDescription *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVertexInputBindingDivisorDescriptionKHR(VflVkWriter *w, const VkVertexInputBindingDivisorDescriptionKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVertexInputBindingDivisorDescriptionKHR(VflVkReader *r, VkVertexInputBindingDivisorDescriptionKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVertexInputBindingDivisorDescriptionEXT(VflVkWriter *w, const VkVertexInputBindingDivisorDescriptionEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVertexInputBindingDivisorDescriptionEXT(VflVkReader *r, VkVertexInputBindingDivisorDescriptionEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineVertexInputDivisorStateCreateInfo(VflVkWriter *w, const VkPipelineVertexInputDivisorStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->vertexBindingDivisorCount); vfl_vk_w_u32(w, _n); if (_n && s->pVertexBindingDivisors) vfl_vk_w_bytes(w, s->pVertexBindingDivisors, _n * (uint32_t)sizeof(*s->pVertexBindingDivisors)); }
}

static void vfl_vk_unpack_VkPipelineVertexInputDivisorStateCreateInfo(VflVkReader *r, VkPipelineVertexInputDivisorStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pVertexBindingDivisors)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pVertexBindingDivisors)); s->pVertexBindingDivisors = _p; } else s->pVertexBindingDivisors = NULL; }
}
static void vfl_vk_pack_VkPipelineVertexInputDivisorStateCreateInfoKHR(VflVkWriter *w, const VkPipelineVertexInputDivisorStateCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineVertexInputDivisorStateCreateInfoKHR(VflVkReader *r, VkPipelineVertexInputDivisorStateCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineVertexInputDivisorStateCreateInfoEXT(VflVkWriter *w, const VkPipelineVertexInputDivisorStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineVertexInputDivisorStateCreateInfoEXT(VflVkReader *r, VkPipelineVertexInputDivisorStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT(VflVkReader *r, VkPhysicalDeviceVertexAttributeDivisorPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAttributeDivisorProperties(VflVkWriter *w, const VkPhysicalDeviceVertexAttributeDivisorProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAttributeDivisorProperties(VflVkReader *r, VkPhysicalDeviceVertexAttributeDivisorProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAttributeDivisorPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceVertexAttributeDivisorPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAttributeDivisorPropertiesKHR(VflVkReader *r, VkPhysicalDeviceVertexAttributeDivisorPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePCIBusInfoPropertiesEXT(VflVkWriter *w, const VkPhysicalDevicePCIBusInfoPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePCIBusInfoPropertiesEXT(VflVkReader *r, VkPhysicalDevicePCIBusInfoPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferInheritanceConditionalRenderingInfoEXT(VflVkWriter *w, const VkCommandBufferInheritanceConditionalRenderingInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCommandBufferInheritanceConditionalRenderingInfoEXT(VflVkReader *r, VkCommandBufferInheritanceConditionalRenderingInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevice8BitStorageFeatures(VflVkWriter *w, const VkPhysicalDevice8BitStorageFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevice8BitStorageFeatures(VflVkReader *r, VkPhysicalDevice8BitStorageFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevice8BitStorageFeaturesKHR(VflVkWriter *w, const VkPhysicalDevice8BitStorageFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevice8BitStorageFeaturesKHR(VflVkReader *r, VkPhysicalDevice8BitStorageFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceConditionalRenderingFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceConditionalRenderingFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceConditionalRenderingFeaturesEXT(VflVkReader *r, VkPhysicalDeviceConditionalRenderingFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkanMemoryModelFeatures(VflVkWriter *w, const VkPhysicalDeviceVulkanMemoryModelFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkanMemoryModelFeatures(VflVkReader *r, VkPhysicalDeviceVulkanMemoryModelFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkanMemoryModelFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVulkanMemoryModelFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkanMemoryModelFeaturesKHR(VflVkReader *r, VkPhysicalDeviceVulkanMemoryModelFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderAtomicInt64Features(VflVkWriter *w, const VkPhysicalDeviceShaderAtomicInt64Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderAtomicInt64Features(VflVkReader *r, VkPhysicalDeviceShaderAtomicInt64Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderAtomicInt64FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderAtomicInt64FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderAtomicInt64FeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderAtomicInt64FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderAtomicFloatFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderAtomicFloatFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderAtomicFloatFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderAtomicFloatFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderAtomicFloat2FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAttributeDivisorFeatures(VflVkWriter *w, const VkPhysicalDeviceVertexAttributeDivisorFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAttributeDivisorFeatures(VflVkReader *r, VkPhysicalDeviceVertexAttributeDivisorFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAttributeDivisorFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVertexAttributeDivisorFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAttributeDivisorFeaturesKHR(VflVkReader *r, VkPhysicalDeviceVertexAttributeDivisorFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAttributeDivisorFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceVertexAttributeDivisorFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAttributeDivisorFeaturesEXT(VflVkReader *r, VkPhysicalDeviceVertexAttributeDivisorFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyCheckpointPropertiesNV(VflVkWriter *w, const VkQueueFamilyCheckpointPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyCheckpointPropertiesNV(VflVkReader *r, VkQueueFamilyCheckpointPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCheckpointDataNV(VflVkWriter *w, const VkCheckpointDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkCheckpointDataNV(VflVkReader *r, VkCheckpointDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceDepthStencilResolveProperties(VflVkWriter *w, const VkPhysicalDeviceDepthStencilResolveProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthStencilResolveProperties(VflVkReader *r, VkPhysicalDeviceDepthStencilResolveProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDepthStencilResolvePropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceDepthStencilResolvePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthStencilResolvePropertiesKHR(VflVkReader *r, VkPhysicalDeviceDepthStencilResolvePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassDescriptionDepthStencilResolve(VflVkWriter *w, const VkSubpassDescriptionDepthStencilResolve *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkSubpassDescriptionDepthStencilResolve(VflVkReader *r, VkSubpassDescriptionDepthStencilResolve *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkSubpassDescriptionDepthStencilResolveKHR(VflVkWriter *w, const VkSubpassDescriptionDepthStencilResolveKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassDescriptionDepthStencilResolveKHR(VflVkReader *r, VkSubpassDescriptionDepthStencilResolveKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageViewASTCDecodeModeEXT(VflVkWriter *w, const VkImageViewASTCDecodeModeEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewASTCDecodeModeEXT(VflVkReader *r, VkImageViewASTCDecodeModeEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceASTCDecodeFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceASTCDecodeFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceASTCDecodeFeaturesEXT(VflVkReader *r, VkPhysicalDeviceASTCDecodeFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTransformFeedbackFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceTransformFeedbackFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTransformFeedbackFeaturesEXT(VflVkReader *r, VkPhysicalDeviceTransformFeedbackFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTransformFeedbackPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceTransformFeedbackPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTransformFeedbackPropertiesEXT(VflVkReader *r, VkPhysicalDeviceTransformFeedbackPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineRasterizationStateStreamCreateInfoEXT(VflVkWriter *w, const VkPipelineRasterizationStateStreamCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRasterizationStateStreamCreateInfoEXT(VflVkReader *r, VkPipelineRasterizationStateStreamCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV(VflVkReader *r, VkPhysicalDeviceRepresentativeFragmentTestFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineRepresentativeFragmentTestStateCreateInfoNV(VflVkWriter *w, const VkPipelineRepresentativeFragmentTestStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRepresentativeFragmentTestStateCreateInfoNV(VflVkReader *r, VkPipelineRepresentativeFragmentTestStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExclusiveScissorFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceExclusiveScissorFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExclusiveScissorFeaturesNV(VflVkReader *r, VkPhysicalDeviceExclusiveScissorFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineViewportExclusiveScissorStateCreateInfoNV(VflVkWriter *w, const VkPipelineViewportExclusiveScissorStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->exclusiveScissorCount); vfl_vk_w_u32(w, _n); if (_n && s->pExclusiveScissors) vfl_vk_w_bytes(w, s->pExclusiveScissors, _n * (uint32_t)sizeof(*s->pExclusiveScissors)); }
}

static void vfl_vk_unpack_VkPipelineViewportExclusiveScissorStateCreateInfoNV(VflVkReader *r, VkPipelineViewportExclusiveScissorStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pExclusiveScissors)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pExclusiveScissors)); s->pExclusiveScissors = _p; } else s->pExclusiveScissors = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceCornerSampledImageFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCornerSampledImageFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCornerSampledImageFeaturesNV(VflVkReader *r, VkPhysicalDeviceCornerSampledImageFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR(VflVkReader *r, VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceComputeShaderDerivativesFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceComputeShaderDerivativesFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceComputeShaderDerivativesFeaturesNV(VflVkReader *r, VkPhysicalDeviceComputeShaderDerivativesFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR(VflVkReader *r, VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShaderBarycentricFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceFragmentShaderBarycentricFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShaderBarycentricFeaturesNV(VflVkReader *r, VkPhysicalDeviceFragmentShaderBarycentricFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderImageFootprintFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceShaderImageFootprintFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderImageFootprintFeaturesNV(VflVkReader *r, VkPhysicalDeviceShaderImageFootprintFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV(VflVkReader *r, VkPhysicalDeviceDedicatedAllocationImageAliasingFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR(VflVkReader *r, VkPhysicalDeviceCopyMemoryIndirectFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCopyMemoryIndirectFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCopyMemoryIndirectFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCopyMemoryIndirectFeaturesNV(VflVkReader *r, VkPhysicalDeviceCopyMemoryIndirectFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR(VflVkReader *r, VkPhysicalDeviceCopyMemoryIndirectPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCopyMemoryIndirectPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceCopyMemoryIndirectPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceCopyMemoryIndirectPropertiesNV(VflVkReader *r, VkPhysicalDeviceCopyMemoryIndirectPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryDecompressionFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMemoryDecompressionFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryDecompressionFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMemoryDecompressionFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryDecompressionFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceMemoryDecompressionFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryDecompressionFeaturesNV(VflVkReader *r, VkPhysicalDeviceMemoryDecompressionFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryDecompressionPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceMemoryDecompressionPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryDecompressionPropertiesEXT(VflVkReader *r, VkPhysicalDeviceMemoryDecompressionPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryDecompressionPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceMemoryDecompressionPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryDecompressionPropertiesNV(VflVkReader *r, VkPhysicalDeviceMemoryDecompressionPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkShadingRatePaletteNV(VflVkWriter *w, const VkShadingRatePaletteNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->shadingRatePaletteEntryCount); vfl_vk_w_u32(w, _n); if (_n && s->pShadingRatePaletteEntries) vfl_vk_w_bytes(w, s->pShadingRatePaletteEntries, _n * (uint32_t)sizeof(*s->pShadingRatePaletteEntries)); }
}

static void vfl_vk_unpack_VkShadingRatePaletteNV(VflVkReader *r, VkShadingRatePaletteNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pShadingRatePaletteEntries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pShadingRatePaletteEntries)); s->pShadingRatePaletteEntries = _p; } else s->pShadingRatePaletteEntries = NULL; }
}
static void vfl_vk_pack_VkPipelineViewportShadingRateImageStateCreateInfoNV(VflVkWriter *w, const VkPipelineViewportShadingRateImageStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->viewportCount); vfl_vk_w_u32(w, _n); if (_n && s->pShadingRatePalettes) vfl_vk_w_bytes(w, s->pShadingRatePalettes, _n * (uint32_t)sizeof(*s->pShadingRatePalettes)); }
}

static void vfl_vk_unpack_VkPipelineViewportShadingRateImageStateCreateInfoNV(VflVkReader *r, VkPipelineViewportShadingRateImageStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pShadingRatePalettes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pShadingRatePalettes)); s->pShadingRatePalettes = _p; } else s->pShadingRatePalettes = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceShadingRateImageFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceShadingRateImageFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShadingRateImageFeaturesNV(VflVkReader *r, VkPhysicalDeviceShadingRateImageFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShadingRateImagePropertiesNV(VflVkWriter *w, const VkPhysicalDeviceShadingRateImagePropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShadingRateImagePropertiesNV(VflVkReader *r, VkPhysicalDeviceShadingRateImagePropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceInvocationMaskFeaturesHUAWEI(VflVkWriter *w, const VkPhysicalDeviceInvocationMaskFeaturesHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceInvocationMaskFeaturesHUAWEI(VflVkReader *r, VkPhysicalDeviceInvocationMaskFeaturesHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCoarseSampleLocationNV(VflVkWriter *w, const VkCoarseSampleLocationNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCoarseSampleLocationNV(VflVkReader *r, VkCoarseSampleLocationNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCoarseSampleOrderCustomNV(VflVkWriter *w, const VkCoarseSampleOrderCustomNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->sampleLocationCount); vfl_vk_w_u32(w, _n); if (_n && s->pSampleLocations) vfl_vk_w_bytes(w, s->pSampleLocations, _n * (uint32_t)sizeof(*s->pSampleLocations)); }
}

static void vfl_vk_unpack_VkCoarseSampleOrderCustomNV(VflVkReader *r, VkCoarseSampleOrderCustomNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSampleLocations)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSampleLocations)); s->pSampleLocations = _p; } else s->pSampleLocations = NULL; }
}
static void vfl_vk_pack_VkPipelineViewportCoarseSampleOrderStateCreateInfoNV(VflVkWriter *w, const VkPipelineViewportCoarseSampleOrderStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->customSampleOrderCount); vfl_vk_w_u32(w, _n); if (_n && s->pCustomSampleOrders) vfl_vk_w_bytes(w, s->pCustomSampleOrders, _n * (uint32_t)sizeof(*s->pCustomSampleOrders)); }
}

static void vfl_vk_unpack_VkPipelineViewportCoarseSampleOrderStateCreateInfoNV(VflVkReader *r, VkPipelineViewportCoarseSampleOrderStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCustomSampleOrders)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCustomSampleOrders)); s->pCustomSampleOrders = _p; } else s->pCustomSampleOrders = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceMeshShaderFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceMeshShaderFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMeshShaderFeaturesNV(VflVkReader *r, VkPhysicalDeviceMeshShaderFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMeshShaderPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceMeshShaderPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMeshShaderPropertiesNV(VflVkReader *r, VkPhysicalDeviceMeshShaderPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrawMeshTasksIndirectCommandNV(VflVkWriter *w, const VkDrawMeshTasksIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDrawMeshTasksIndirectCommandNV(VflVkReader *r, VkDrawMeshTasksIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceMeshShaderFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMeshShaderFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMeshShaderFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMeshShaderFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMeshShaderPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceMeshShaderPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMeshShaderPropertiesEXT(VflVkReader *r, VkPhysicalDeviceMeshShaderPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrawMeshTasksIndirectCommandEXT(VflVkWriter *w, const VkDrawMeshTasksIndirectCommandEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDrawMeshTasksIndirectCommandEXT(VflVkReader *r, VkDrawMeshTasksIndirectCommandEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRayTracingShaderGroupCreateInfoNV(VflVkWriter *w, const VkRayTracingShaderGroupCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRayTracingShaderGroupCreateInfoNV(VflVkReader *r, VkRayTracingShaderGroupCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRayTracingShaderGroupCreateInfoKHR(VflVkWriter *w, const VkRayTracingShaderGroupCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkRayTracingShaderGroupCreateInfoKHR(VflVkReader *r, VkRayTracingShaderGroupCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkRayTracingPipelineCreateInfoNV(VflVkWriter *w, const VkRayTracingPipelineCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stageCount); vfl_vk_w_u32(w, _n); if (_n && s->pStages) vfl_vk_w_bytes(w, s->pStages, _n * (uint32_t)sizeof(*s->pStages)); }
    { uint32_t _n = (uint32_t)(s->groupCount); vfl_vk_w_u32(w, _n); if (_n && s->pGroups) vfl_vk_w_bytes(w, s->pGroups, _n * (uint32_t)sizeof(*s->pGroups)); }
}

static void vfl_vk_unpack_VkRayTracingPipelineCreateInfoNV(VflVkReader *r, VkRayTracingPipelineCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStages)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStages)); s->pStages = _p; } else s->pStages = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pGroups)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pGroups)); s->pGroups = _p; } else s->pGroups = NULL; }
}
static void vfl_vk_pack_VkRayTracingPipelineCreateInfoKHR(VflVkWriter *w, const VkRayTracingPipelineCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stageCount); vfl_vk_w_u32(w, _n); if (_n && s->pStages) vfl_vk_w_bytes(w, s->pStages, _n * (uint32_t)sizeof(*s->pStages)); }
    { uint32_t _n = (uint32_t)(s->groupCount); vfl_vk_w_u32(w, _n); if (_n && s->pGroups) vfl_vk_w_bytes(w, s->pGroups, _n * (uint32_t)sizeof(*s->pGroups)); }
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkRayTracingPipelineCreateInfoKHR(VflVkReader *r, VkRayTracingPipelineCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStages)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStages)); s->pStages = _p; } else s->pStages = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pGroups)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pGroups)); s->pGroups = _p; } else s->pGroups = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkGeometryTrianglesNV(VflVkWriter *w, const VkGeometryTrianglesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGeometryTrianglesNV(VflVkReader *r, VkGeometryTrianglesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGeometryAABBNV(VflVkWriter *w, const VkGeometryAABBNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGeometryAABBNV(VflVkReader *r, VkGeometryAABBNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGeometryDataNV(VflVkWriter *w, const VkGeometryDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkGeometryDataNV(VflVkReader *r, VkGeometryDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkGeometryNV(VflVkWriter *w, const VkGeometryNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGeometryNV(VflVkReader *r, VkGeometryNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureInfoNV(VflVkWriter *w, const VkAccelerationStructureInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->geometryCount); vfl_vk_w_u32(w, _n); if (_n && s->pGeometries) vfl_vk_w_bytes(w, s->pGeometries, _n * (uint32_t)sizeof(*s->pGeometries)); }
}

static void vfl_vk_unpack_VkAccelerationStructureInfoNV(VflVkReader *r, VkAccelerationStructureInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pGeometries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pGeometries)); s->pGeometries = _p; } else s->pGeometries = NULL; }
}
static void vfl_vk_pack_VkAccelerationStructureCreateInfoNV(VflVkWriter *w, const VkAccelerationStructureCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureCreateInfoNV(VflVkReader *r, VkAccelerationStructureCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindAccelerationStructureMemoryInfoNV(VflVkWriter *w, const VkBindAccelerationStructureMemoryInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->deviceIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pDeviceIndices) vfl_vk_w_bytes(w, s->pDeviceIndices, _n * (uint32_t)sizeof(*s->pDeviceIndices)); }
}

static void vfl_vk_unpack_VkBindAccelerationStructureMemoryInfoNV(VflVkReader *r, VkBindAccelerationStructureMemoryInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDeviceIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDeviceIndices)); s->pDeviceIndices = _p; } else s->pDeviceIndices = NULL; }
}
static void vfl_vk_pack_VkWriteDescriptorSetAccelerationStructureKHR(VflVkWriter *w, const VkWriteDescriptorSetAccelerationStructureKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->accelerationStructureCount); vfl_vk_w_u32(w, _n); if (_n && s->pAccelerationStructures) vfl_vk_w_bytes(w, s->pAccelerationStructures, _n * (uint32_t)sizeof(*s->pAccelerationStructures)); }
}

static void vfl_vk_unpack_VkWriteDescriptorSetAccelerationStructureKHR(VflVkReader *r, VkWriteDescriptorSetAccelerationStructureKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAccelerationStructures)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAccelerationStructures)); s->pAccelerationStructures = _p; } else s->pAccelerationStructures = NULL; }
}
static void vfl_vk_pack_VkWriteDescriptorSetAccelerationStructureNV(VflVkWriter *w, const VkWriteDescriptorSetAccelerationStructureNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->accelerationStructureCount); vfl_vk_w_u32(w, _n); if (_n && s->pAccelerationStructures) vfl_vk_w_bytes(w, s->pAccelerationStructures, _n * (uint32_t)sizeof(*s->pAccelerationStructures)); }
}

static void vfl_vk_unpack_VkWriteDescriptorSetAccelerationStructureNV(VflVkReader *r, VkWriteDescriptorSetAccelerationStructureNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAccelerationStructures)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAccelerationStructures)); s->pAccelerationStructures = _p; } else s->pAccelerationStructures = NULL; }
}
static void vfl_vk_pack_VkAccelerationStructureMemoryRequirementsInfoNV(VflVkWriter *w, const VkAccelerationStructureMemoryRequirementsInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureMemoryRequirementsInfoNV(VflVkReader *r, VkAccelerationStructureMemoryRequirementsInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceAccelerationStructureFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceAccelerationStructureFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceAccelerationStructureFeaturesKHR(VflVkReader *r, VkPhysicalDeviceAccelerationStructureFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingPipelineFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceRayTracingPipelineFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingPipelineFeaturesKHR(VflVkReader *r, VkPhysicalDeviceRayTracingPipelineFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayQueryFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceRayQueryFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayQueryFeaturesKHR(VflVkReader *r, VkPhysicalDeviceRayQueryFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceAccelerationStructurePropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceAccelerationStructurePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceAccelerationStructurePropertiesKHR(VflVkReader *r, VkPhysicalDeviceAccelerationStructurePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingPipelinePropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceRayTracingPipelinePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingPipelinePropertiesKHR(VflVkReader *r, VkPhysicalDeviceRayTracingPipelinePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceRayTracingPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingPropertiesNV(VflVkReader *r, VkPhysicalDeviceRayTracingPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkStridedDeviceAddressRegionKHR(VflVkWriter *w, const VkStridedDeviceAddressRegionKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkStridedDeviceAddressRegionKHR(VflVkReader *r, VkStridedDeviceAddressRegionKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkTraceRaysIndirectCommandKHR(VflVkWriter *w, const VkTraceRaysIndirectCommandKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkTraceRaysIndirectCommandKHR(VflVkReader *r, VkTraceRaysIndirectCommandKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkTraceRaysIndirectCommand2KHR(VflVkWriter *w, const VkTraceRaysIndirectCommand2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkTraceRaysIndirectCommand2KHR(VflVkReader *r, VkTraceRaysIndirectCommand2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR(VflVkReader *r, VkPhysicalDeviceRayTracingMaintenance1FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrmFormatModifierPropertiesListEXT(VflVkWriter *w, const VkDrmFormatModifierPropertiesListEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->drmFormatModifierCount); vfl_vk_w_u32(w, _n); if (_n && s->pDrmFormatModifierProperties) vfl_vk_w_bytes(w, s->pDrmFormatModifierProperties, _n * (uint32_t)sizeof(*s->pDrmFormatModifierProperties)); }
}

static void vfl_vk_unpack_VkDrmFormatModifierPropertiesListEXT(VflVkReader *r, VkDrmFormatModifierPropertiesListEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDrmFormatModifierProperties)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDrmFormatModifierProperties)); s->pDrmFormatModifierProperties = _p; } else s->pDrmFormatModifierProperties = NULL; }
}
static void vfl_vk_pack_VkDrmFormatModifierPropertiesEXT(VflVkWriter *w, const VkDrmFormatModifierPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDrmFormatModifierPropertiesEXT(VflVkReader *r, VkDrmFormatModifierPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceImageDrmFormatModifierInfoEXT(VflVkWriter *w, const VkPhysicalDeviceImageDrmFormatModifierInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->queueFamilyIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueueFamilyIndices) vfl_vk_w_bytes(w, s->pQueueFamilyIndices, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); }
}

static void vfl_vk_unpack_VkPhysicalDeviceImageDrmFormatModifierInfoEXT(VflVkReader *r, VkPhysicalDeviceImageDrmFormatModifierInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueueFamilyIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); s->pQueueFamilyIndices = _p; } else s->pQueueFamilyIndices = NULL; }
}
static void vfl_vk_pack_VkImageDrmFormatModifierListCreateInfoEXT(VflVkWriter *w, const VkImageDrmFormatModifierListCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->drmFormatModifierCount); vfl_vk_w_u32(w, _n); if (_n && s->pDrmFormatModifiers) vfl_vk_w_bytes(w, s->pDrmFormatModifiers, _n * (uint32_t)sizeof(*s->pDrmFormatModifiers)); }
}

static void vfl_vk_unpack_VkImageDrmFormatModifierListCreateInfoEXT(VflVkReader *r, VkImageDrmFormatModifierListCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDrmFormatModifiers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDrmFormatModifiers)); s->pDrmFormatModifiers = _p; } else s->pDrmFormatModifiers = NULL; }
}
static void vfl_vk_pack_VkImageDrmFormatModifierExplicitCreateInfoEXT(VflVkWriter *w, const VkImageDrmFormatModifierExplicitCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->drmFormatModifierPlaneCount); vfl_vk_w_u32(w, _n); if (_n && s->pPlaneLayouts) vfl_vk_w_bytes(w, s->pPlaneLayouts, _n * (uint32_t)sizeof(*s->pPlaneLayouts)); }
}

static void vfl_vk_unpack_VkImageDrmFormatModifierExplicitCreateInfoEXT(VflVkReader *r, VkImageDrmFormatModifierExplicitCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPlaneLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPlaneLayouts)); s->pPlaneLayouts = _p; } else s->pPlaneLayouts = NULL; }
}
static void vfl_vk_pack_VkImageDrmFormatModifierPropertiesEXT(VflVkWriter *w, const VkImageDrmFormatModifierPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageDrmFormatModifierPropertiesEXT(VflVkReader *r, VkImageDrmFormatModifierPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageStencilUsageCreateInfo(VflVkWriter *w, const VkImageStencilUsageCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageStencilUsageCreateInfo(VflVkReader *r, VkImageStencilUsageCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageStencilUsageCreateInfoEXT(VflVkWriter *w, const VkImageStencilUsageCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageStencilUsageCreateInfoEXT(VflVkReader *r, VkImageStencilUsageCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageStencilUsage2CreateInfoKHR(VflVkWriter *w, const VkImageStencilUsage2CreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageStencilUsage2CreateInfoKHR(VflVkReader *r, VkImageStencilUsage2CreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceMemoryOverallocationCreateInfoAMD(VflVkWriter *w, const VkDeviceMemoryOverallocationCreateInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceMemoryOverallocationCreateInfoAMD(VflVkReader *r, VkDeviceMemoryOverallocationCreateInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapFeaturesEXT(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMap2FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMap2FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMap2FeaturesEXT(VflVkReader *r, VkPhysicalDeviceFragmentDensityMap2FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapOffsetFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapOffsetFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapOffsetFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapOffsetFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapOffsetFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapPropertiesEXT(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMap2PropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMap2PropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMap2PropertiesEXT(VflVkReader *r, VkPhysicalDeviceFragmentDensityMap2PropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapOffsetPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapOffsetPropertiesQCOM(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapOffsetPropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapOffsetPropertiesQCOM(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapOffsetPropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassFragmentDensityMapCreateInfoEXT(VflVkWriter *w, const VkRenderPassFragmentDensityMapCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderPassFragmentDensityMapCreateInfoEXT(VflVkReader *r, VkRenderPassFragmentDensityMapCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderPassFragmentDensityMapOffsetEndInfoEXT(VflVkWriter *w, const VkRenderPassFragmentDensityMapOffsetEndInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->fragmentDensityOffsetCount); vfl_vk_w_u32(w, _n); if (_n && s->pFragmentDensityOffsets) vfl_vk_w_bytes(w, s->pFragmentDensityOffsets, _n * (uint32_t)sizeof(*s->pFragmentDensityOffsets)); }
}

static void vfl_vk_unpack_VkRenderPassFragmentDensityMapOffsetEndInfoEXT(VflVkReader *r, VkRenderPassFragmentDensityMapOffsetEndInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pFragmentDensityOffsets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pFragmentDensityOffsets)); s->pFragmentDensityOffsets = _p; } else s->pFragmentDensityOffsets = NULL; }
}
static void vfl_vk_pack_VkSubpassFragmentDensityMapOffsetEndInfoQCOM(VflVkWriter *w, const VkSubpassFragmentDensityMapOffsetEndInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubpassFragmentDensityMapOffsetEndInfoQCOM(VflVkReader *r, VkSubpassFragmentDensityMapOffsetEndInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceScalarBlockLayoutFeatures(VflVkWriter *w, const VkPhysicalDeviceScalarBlockLayoutFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceScalarBlockLayoutFeatures(VflVkReader *r, VkPhysicalDeviceScalarBlockLayoutFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceScalarBlockLayoutFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceScalarBlockLayoutFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceScalarBlockLayoutFeaturesEXT(VflVkReader *r, VkPhysicalDeviceScalarBlockLayoutFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSurfaceProtectedCapabilitiesKHR(VflVkWriter *w, const VkSurfaceProtectedCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceProtectedCapabilitiesKHR(VflVkReader *r, VkSurfaceProtectedCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceUniformBufferStandardLayoutFeatures(VflVkWriter *w, const VkPhysicalDeviceUniformBufferStandardLayoutFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceUniformBufferStandardLayoutFeatures(VflVkReader *r, VkPhysicalDeviceUniformBufferStandardLayoutFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceUniformBufferStandardLayoutFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceUniformBufferStandardLayoutFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceUniformBufferStandardLayoutFeaturesKHR(VflVkReader *r, VkPhysicalDeviceUniformBufferStandardLayoutFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDepthClipEnableFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDepthClipEnableFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthClipEnableFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDepthClipEnableFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineRasterizationDepthClipStateCreateInfoEXT(VflVkWriter *w, const VkPipelineRasterizationDepthClipStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRasterizationDepthClipStateCreateInfoEXT(VflVkReader *r, VkPipelineRasterizationDepthClipStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryBudgetPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceMemoryBudgetPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryBudgetPropertiesEXT(VflVkReader *r, VkPhysicalDeviceMemoryBudgetPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMemoryPriorityFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMemoryPriorityFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMemoryPriorityFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMemoryPriorityFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryPriorityAllocateInfoEXT(VflVkWriter *w, const VkMemoryPriorityAllocateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryPriorityAllocateInfoEXT(VflVkReader *r, VkMemoryPriorityAllocateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT(VflVkReader *r, VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceBufferDeviceAddressFeatures(VflVkWriter *w, const VkPhysicalDeviceBufferDeviceAddressFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceBufferDeviceAddressFeatures(VflVkReader *r, VkPhysicalDeviceBufferDeviceAddressFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceBufferDeviceAddressFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceBufferDeviceAddressFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceBufferDeviceAddressFeaturesKHR(VflVkReader *r, VkPhysicalDeviceBufferDeviceAddressFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceBufferDeviceAddressFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceBufferDeviceAddressFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceBufferDeviceAddressFeaturesEXT(VflVkReader *r, VkPhysicalDeviceBufferDeviceAddressFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceBufferAddressFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceBufferAddressFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceBufferAddressFeaturesEXT(VflVkReader *r, VkPhysicalDeviceBufferAddressFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferDeviceAddressInfoKHR(VflVkWriter *w, const VkBufferDeviceAddressInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferDeviceAddressInfoKHR(VflVkReader *r, VkBufferDeviceAddressInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferDeviceAddressInfoEXT(VflVkWriter *w, const VkBufferDeviceAddressInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferDeviceAddressInfoEXT(VflVkReader *r, VkBufferDeviceAddressInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferOpaqueCaptureAddressCreateInfo(VflVkWriter *w, const VkBufferOpaqueCaptureAddressCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferOpaqueCaptureAddressCreateInfo(VflVkReader *r, VkBufferOpaqueCaptureAddressCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferOpaqueCaptureAddressCreateInfoKHR(VflVkWriter *w, const VkBufferOpaqueCaptureAddressCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferOpaqueCaptureAddressCreateInfoKHR(VflVkReader *r, VkBufferOpaqueCaptureAddressCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferDeviceAddressCreateInfoEXT(VflVkWriter *w, const VkBufferDeviceAddressCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferDeviceAddressCreateInfoEXT(VflVkReader *r, VkBufferDeviceAddressCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageViewImageFormatInfoEXT(VflVkWriter *w, const VkPhysicalDeviceImageViewImageFormatInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageViewImageFormatInfoEXT(VflVkReader *r, VkPhysicalDeviceImageViewImageFormatInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFilterCubicImageViewImageFormatPropertiesEXT(VflVkWriter *w, const VkFilterCubicImageViewImageFormatPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkFilterCubicImageViewImageFormatPropertiesEXT(VflVkReader *r, VkFilterCubicImageViewImageFormatPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImagelessFramebufferFeatures(VflVkWriter *w, const VkPhysicalDeviceImagelessFramebufferFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImagelessFramebufferFeatures(VflVkReader *r, VkPhysicalDeviceImagelessFramebufferFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImagelessFramebufferFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceImagelessFramebufferFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceImagelessFramebufferFeaturesKHR(VflVkReader *r, VkPhysicalDeviceImagelessFramebufferFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkFramebufferAttachmentsCreateInfo(VflVkWriter *w, const VkFramebufferAttachmentsCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentImageInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pAttachmentImageInfos) vfl_vk_w_bytes(w, s->pAttachmentImageInfos, _n * (uint32_t)sizeof(*s->pAttachmentImageInfos)); }
}

static void vfl_vk_unpack_VkFramebufferAttachmentsCreateInfo(VflVkReader *r, VkFramebufferAttachmentsCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAttachmentImageInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAttachmentImageInfos)); s->pAttachmentImageInfos = _p; } else s->pAttachmentImageInfos = NULL; }
}
static void vfl_vk_pack_VkFramebufferAttachmentsCreateInfoKHR(VflVkWriter *w, const VkFramebufferAttachmentsCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkFramebufferAttachmentsCreateInfoKHR(VflVkReader *r, VkFramebufferAttachmentsCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkFramebufferAttachmentImageInfo(VflVkWriter *w, const VkFramebufferAttachmentImageInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->viewFormatCount); vfl_vk_w_u32(w, _n); if (_n && s->pViewFormats) vfl_vk_w_bytes(w, s->pViewFormats, _n * (uint32_t)sizeof(*s->pViewFormats)); }
}

static void vfl_vk_unpack_VkFramebufferAttachmentImageInfo(VflVkReader *r, VkFramebufferAttachmentImageInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pViewFormats)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pViewFormats)); s->pViewFormats = _p; } else s->pViewFormats = NULL; }
}
static void vfl_vk_pack_VkFramebufferAttachmentImageInfoKHR(VflVkWriter *w, const VkFramebufferAttachmentImageInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkFramebufferAttachmentImageInfoKHR(VflVkReader *r, VkFramebufferAttachmentImageInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassAttachmentBeginInfo(VflVkWriter *w, const VkRenderPassAttachmentBeginInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pAttachments) vfl_vk_w_bytes(w, s->pAttachments, _n * (uint32_t)sizeof(*s->pAttachments)); }
}

static void vfl_vk_unpack_VkRenderPassAttachmentBeginInfo(VflVkReader *r, VkRenderPassAttachmentBeginInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAttachments)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAttachments)); s->pAttachments = _p; } else s->pAttachments = NULL; }
}
static void vfl_vk_pack_VkRenderPassAttachmentBeginInfoKHR(VflVkWriter *w, const VkRenderPassAttachmentBeginInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderPassAttachmentBeginInfoKHR(VflVkReader *r, VkRenderPassAttachmentBeginInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceTextureCompressionASTCHDRFeatures(VflVkWriter *w, const VkPhysicalDeviceTextureCompressionASTCHDRFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTextureCompressionASTCHDRFeatures(VflVkReader *r, VkPhysicalDeviceTextureCompressionASTCHDRFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTextureCompressionASTCHDRFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceTextureCompressionASTCHDRFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceTextureCompressionASTCHDRFeaturesEXT(VflVkReader *r, VkPhysicalDeviceTextureCompressionASTCHDRFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixFeaturesNV(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixPropertiesNV(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCooperativeMatrixPropertiesNV(VflVkWriter *w, const VkCooperativeMatrixPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCooperativeMatrixPropertiesNV(VflVkReader *r, VkCooperativeMatrixPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceYcbcrImageArraysFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceYcbcrImageArraysFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceYcbcrImageArraysFeaturesEXT(VflVkReader *r, VkPhysicalDeviceYcbcrImageArraysFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV(VflVkReader *r, VkPhysicalDeviceYcbcrImageMipmapsFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkYcbcrImageMipmapsImageFormatPropertiesNV(VflVkWriter *w, const VkYcbcrImageMipmapsImageFormatPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkYcbcrImageMipmapsImageFormatPropertiesNV(VflVkReader *r, VkYcbcrImageMipmapsImageFormatPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageViewHandleInfoNVX(VflVkWriter *w, const VkImageViewHandleInfoNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewHandleInfoNVX(VflVkReader *r, VkImageViewHandleInfoNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageViewAddressPropertiesNVX(VflVkWriter *w, const VkImageViewAddressPropertiesNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewAddressPropertiesNVX(VflVkReader *r, VkImageViewAddressPropertiesNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineCreationFeedback(VflVkWriter *w, const VkPipelineCreationFeedback *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineCreationFeedback(VflVkReader *r, VkPipelineCreationFeedback *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineCreationFeedbackEXT(VflVkWriter *w, const VkPipelineCreationFeedbackEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineCreationFeedbackEXT(VflVkReader *r, VkPipelineCreationFeedbackEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineCreationFeedbackCreateInfo(VflVkWriter *w, const VkPipelineCreationFeedbackCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->pipelineStageCreationFeedbackCount); vfl_vk_w_u32(w, _n); if (_n && s->pPipelineStageCreationFeedbacks) vfl_vk_w_bytes(w, s->pPipelineStageCreationFeedbacks, _n * (uint32_t)sizeof(*s->pPipelineStageCreationFeedbacks)); }
}

static void vfl_vk_unpack_VkPipelineCreationFeedbackCreateInfo(VflVkReader *r, VkPipelineCreationFeedbackCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPipelineStageCreationFeedbacks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPipelineStageCreationFeedbacks)); s->pPipelineStageCreationFeedbacks = _p; } else s->pPipelineStageCreationFeedbacks = NULL; }
}
static void vfl_vk_pack_VkPipelineCreationFeedbackCreateInfoEXT(VflVkWriter *w, const VkPipelineCreationFeedbackCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineCreationFeedbackCreateInfoEXT(VflVkReader *r, VkPipelineCreationFeedbackCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePresentBarrierFeaturesNV(VflVkWriter *w, const VkPhysicalDevicePresentBarrierFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentBarrierFeaturesNV(VflVkReader *r, VkPhysicalDevicePresentBarrierFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfaceCapabilitiesPresentBarrierNV(VflVkWriter *w, const VkSurfaceCapabilitiesPresentBarrierNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceCapabilitiesPresentBarrierNV(VflVkReader *r, VkSurfaceCapabilitiesPresentBarrierNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainPresentBarrierCreateInfoNV(VflVkWriter *w, const VkSwapchainPresentBarrierCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainPresentBarrierCreateInfoNV(VflVkReader *r, VkSwapchainPresentBarrierCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePerformanceQueryFeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePerformanceQueryFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePerformanceQueryFeaturesKHR(VflVkReader *r, VkPhysicalDevicePerformanceQueryFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePerformanceQueryPropertiesKHR(VflVkWriter *w, const VkPhysicalDevicePerformanceQueryPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePerformanceQueryPropertiesKHR(VflVkReader *r, VkPhysicalDevicePerformanceQueryPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceCounterKHR(VflVkWriter *w, const VkPerformanceCounterKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceCounterKHR(VflVkReader *r, VkPerformanceCounterKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceCounterDescriptionKHR(VflVkWriter *w, const VkPerformanceCounterDescriptionKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceCounterDescriptionKHR(VflVkReader *r, VkPerformanceCounterDescriptionKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueryPoolPerformanceCreateInfoKHR(VflVkWriter *w, const VkQueryPoolPerformanceCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->counterIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pCounterIndices) vfl_vk_w_bytes(w, s->pCounterIndices, _n * (uint32_t)sizeof(*s->pCounterIndices)); }
}

static void vfl_vk_unpack_VkQueryPoolPerformanceCreateInfoKHR(VflVkReader *r, VkQueryPoolPerformanceCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCounterIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCounterIndices)); s->pCounterIndices = _p; } else s->pCounterIndices = NULL; }
}
static void vfl_vk_pack_VkAcquireProfilingLockInfoKHR(VflVkWriter *w, const VkAcquireProfilingLockInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAcquireProfilingLockInfoKHR(VflVkReader *r, VkAcquireProfilingLockInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceQuerySubmitInfoKHR(VflVkWriter *w, const VkPerformanceQuerySubmitInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceQuerySubmitInfoKHR(VflVkReader *r, VkPerformanceQuerySubmitInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkHeadlessSurfaceCreateInfoEXT(VflVkWriter *w, const VkHeadlessSurfaceCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkHeadlessSurfaceCreateInfoEXT(VflVkReader *r, VkHeadlessSurfaceCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCoverageReductionModeFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCoverageReductionModeFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCoverageReductionModeFeaturesNV(VflVkReader *r, VkPhysicalDeviceCoverageReductionModeFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineCoverageReductionStateCreateInfoNV(VflVkWriter *w, const VkPipelineCoverageReductionStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineCoverageReductionStateCreateInfoNV(VflVkReader *r, VkPipelineCoverageReductionStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFramebufferMixedSamplesCombinationNV(VflVkWriter *w, const VkFramebufferMixedSamplesCombinationNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkFramebufferMixedSamplesCombinationNV(VflVkReader *r, VkFramebufferMixedSamplesCombinationNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL(VflVkWriter *w, const VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL(VflVkReader *r, VkPhysicalDeviceShaderIntegerFunctions2FeaturesINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceValueINTEL(VflVkWriter *w, const VkPerformanceValueINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPerformanceValueINTEL(VflVkReader *r, VkPerformanceValueINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkInitializePerformanceApiInfoINTEL(VflVkWriter *w, const VkInitializePerformanceApiInfoINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkInitializePerformanceApiInfoINTEL(VflVkReader *r, VkInitializePerformanceApiInfoINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkQueryPoolPerformanceQueryCreateInfoINTEL(VflVkWriter *w, const VkQueryPoolPerformanceQueryCreateInfoINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueryPoolPerformanceQueryCreateInfoINTEL(VflVkReader *r, VkQueryPoolPerformanceQueryCreateInfoINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueryPoolCreateInfoINTEL(VflVkWriter *w, const VkQueryPoolCreateInfoINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkQueryPoolCreateInfoINTEL(VflVkReader *r, VkQueryPoolCreateInfoINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPerformanceMarkerInfoINTEL(VflVkWriter *w, const VkPerformanceMarkerInfoINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceMarkerInfoINTEL(VflVkReader *r, VkPerformanceMarkerInfoINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceStreamMarkerInfoINTEL(VflVkWriter *w, const VkPerformanceStreamMarkerInfoINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceStreamMarkerInfoINTEL(VflVkReader *r, VkPerformanceStreamMarkerInfoINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceOverrideInfoINTEL(VflVkWriter *w, const VkPerformanceOverrideInfoINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceOverrideInfoINTEL(VflVkReader *r, VkPerformanceOverrideInfoINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceConfigurationAcquireInfoINTEL(VflVkWriter *w, const VkPerformanceConfigurationAcquireInfoINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceConfigurationAcquireInfoINTEL(VflVkReader *r, VkPerformanceConfigurationAcquireInfoINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderClockFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderClockFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderClockFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderClockFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceIndexTypeUint8Features(VflVkWriter *w, const VkPhysicalDeviceIndexTypeUint8Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceIndexTypeUint8Features(VflVkReader *r, VkPhysicalDeviceIndexTypeUint8Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceIndexTypeUint8FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceIndexTypeUint8FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceIndexTypeUint8FeaturesKHR(VflVkReader *r, VkPhysicalDeviceIndexTypeUint8FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceIndexTypeUint8FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceIndexTypeUint8FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceIndexTypeUint8FeaturesEXT(VflVkReader *r, VkPhysicalDeviceIndexTypeUint8FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSMBuiltinsPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceShaderSMBuiltinsPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSMBuiltinsPropertiesNV(VflVkReader *r, VkPhysicalDeviceShaderSMBuiltinsPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSMBuiltinsFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceShaderSMBuiltinsFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSMBuiltinsFeaturesNV(VflVkReader *r, VkPhysicalDeviceShaderSMBuiltinsFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT(VflVkReader *r, VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures(VflVkWriter *w, const VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures(VflVkReader *r, VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSeparateDepthStencilLayoutsFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceSeparateDepthStencilLayoutsFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSeparateDepthStencilLayoutsFeaturesKHR(VflVkReader *r, VkPhysicalDeviceSeparateDepthStencilLayoutsFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentReferenceStencilLayout(VflVkWriter *w, const VkAttachmentReferenceStencilLayout *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAttachmentReferenceStencilLayout(VflVkReader *r, VkAttachmentReferenceStencilLayout *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT(VflVkReader *r, VkPhysicalDevicePrimitiveTopologyListRestartFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAttachmentReferenceStencilLayoutKHR(VflVkWriter *w, const VkAttachmentReferenceStencilLayoutKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentReferenceStencilLayoutKHR(VflVkReader *r, VkAttachmentReferenceStencilLayoutKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentDescriptionStencilLayout(VflVkWriter *w, const VkAttachmentDescriptionStencilLayout *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAttachmentDescriptionStencilLayout(VflVkReader *r, VkAttachmentDescriptionStencilLayout *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAttachmentDescriptionStencilLayoutKHR(VflVkWriter *w, const VkAttachmentDescriptionStencilLayoutKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentDescriptionStencilLayoutKHR(VflVkReader *r, VkAttachmentDescriptionStencilLayoutKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR(VflVkReader *r, VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineInfoKHR(VflVkWriter *w, const VkPipelineInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineInfoKHR(VflVkReader *r, VkPipelineInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineInfoEXT(VflVkWriter *w, const VkPipelineInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineInfoEXT(VflVkReader *r, VkPipelineInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineExecutablePropertiesKHR(VflVkWriter *w, const VkPipelineExecutablePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineExecutablePropertiesKHR(VflVkReader *r, VkPipelineExecutablePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineExecutableInfoKHR(VflVkWriter *w, const VkPipelineExecutableInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineExecutableInfoKHR(VflVkReader *r, VkPipelineExecutableInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineExecutableStatisticKHR(VflVkWriter *w, const VkPipelineExecutableStatisticKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineExecutableStatisticKHR(VflVkReader *r, VkPipelineExecutableStatisticKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineExecutableInternalRepresentationKHR(VflVkWriter *w, const VkPipelineExecutableInternalRepresentationKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dataSize); vfl_vk_w_u32(w, _n); if (_n && s->pData) vfl_vk_w_bytes(w, s->pData, _n * (uint32_t)sizeof(*s->pData)); }
}

static void vfl_vk_unpack_VkPipelineExecutableInternalRepresentationKHR(VflVkReader *r, VkPipelineExecutableInternalRepresentationKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pData)); s->pData = _p; } else s->pData = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures(VflVkReader *r, VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderDemoteToHelperInvocationFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderDemoteToHelperInvocationFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderDemoteToHelperInvocationFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderDemoteToHelperInvocationFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT(VflVkReader *r, VkPhysicalDeviceTexelBufferAlignmentFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTexelBufferAlignmentProperties(VflVkWriter *w, const VkPhysicalDeviceTexelBufferAlignmentProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTexelBufferAlignmentProperties(VflVkReader *r, VkPhysicalDeviceTexelBufferAlignmentProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTexelBufferAlignmentPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceTexelBufferAlignmentPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceTexelBufferAlignmentPropertiesEXT(VflVkReader *r, VkPhysicalDeviceTexelBufferAlignmentPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSubgroupSizeControlFeatures(VflVkWriter *w, const VkPhysicalDeviceSubgroupSizeControlFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSubgroupSizeControlFeatures(VflVkReader *r, VkPhysicalDeviceSubgroupSizeControlFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSubgroupSizeControlFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceSubgroupSizeControlFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSubgroupSizeControlFeaturesEXT(VflVkReader *r, VkPhysicalDeviceSubgroupSizeControlFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSubgroupSizeControlProperties(VflVkWriter *w, const VkPhysicalDeviceSubgroupSizeControlProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSubgroupSizeControlProperties(VflVkReader *r, VkPhysicalDeviceSubgroupSizeControlProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSubgroupSizeControlPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceSubgroupSizeControlPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSubgroupSizeControlPropertiesEXT(VflVkReader *r, VkPhysicalDeviceSubgroupSizeControlPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineShaderStageRequiredSubgroupSizeCreateInfo(VflVkWriter *w, const VkPipelineShaderStageRequiredSubgroupSizeCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineShaderStageRequiredSubgroupSizeCreateInfo(VflVkReader *r, VkPipelineShaderStageRequiredSubgroupSizeCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineShaderStageRequiredSubgroupSizeCreateInfoEXT(VflVkWriter *w, const VkPipelineShaderStageRequiredSubgroupSizeCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineShaderStageRequiredSubgroupSizeCreateInfoEXT(VflVkReader *r, VkPipelineShaderStageRequiredSubgroupSizeCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkShaderRequiredSubgroupSizeCreateInfoEXT(VflVkWriter *w, const VkShaderRequiredSubgroupSizeCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkShaderRequiredSubgroupSizeCreateInfoEXT(VflVkReader *r, VkShaderRequiredSubgroupSizeCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubpassShadingPipelineCreateInfoHUAWEI(VflVkWriter *w, const VkSubpassShadingPipelineCreateInfoHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubpassShadingPipelineCreateInfoHUAWEI(VflVkReader *r, VkSubpassShadingPipelineCreateInfoHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSubpassShadingPropertiesHUAWEI(VflVkWriter *w, const VkPhysicalDeviceSubpassShadingPropertiesHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSubpassShadingPropertiesHUAWEI(VflVkReader *r, VkPhysicalDeviceSubpassShadingPropertiesHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI(VflVkWriter *w, const VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI(VflVkReader *r, VkPhysicalDeviceClusterCullingShaderPropertiesHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryOpaqueCaptureAddressAllocateInfo(VflVkWriter *w, const VkMemoryOpaqueCaptureAddressAllocateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryOpaqueCaptureAddressAllocateInfo(VflVkReader *r, VkMemoryOpaqueCaptureAddressAllocateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryOpaqueCaptureAddressAllocateInfoKHR(VflVkWriter *w, const VkMemoryOpaqueCaptureAddressAllocateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryOpaqueCaptureAddressAllocateInfoKHR(VflVkReader *r, VkMemoryOpaqueCaptureAddressAllocateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceMemoryOpaqueCaptureAddressInfoKHR(VflVkWriter *w, const VkDeviceMemoryOpaqueCaptureAddressInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceMemoryOpaqueCaptureAddressInfoKHR(VflVkReader *r, VkDeviceMemoryOpaqueCaptureAddressInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceLineRasterizationFeatures(VflVkWriter *w, const VkPhysicalDeviceLineRasterizationFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLineRasterizationFeatures(VflVkReader *r, VkPhysicalDeviceLineRasterizationFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLineRasterizationFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceLineRasterizationFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceLineRasterizationFeaturesKHR(VflVkReader *r, VkPhysicalDeviceLineRasterizationFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceLineRasterizationFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceLineRasterizationFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceLineRasterizationFeaturesEXT(VflVkReader *r, VkPhysicalDeviceLineRasterizationFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceLineRasterizationProperties(VflVkWriter *w, const VkPhysicalDeviceLineRasterizationProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLineRasterizationProperties(VflVkReader *r, VkPhysicalDeviceLineRasterizationProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLineRasterizationPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceLineRasterizationPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceLineRasterizationPropertiesKHR(VflVkReader *r, VkPhysicalDeviceLineRasterizationPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceLineRasterizationPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceLineRasterizationPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceLineRasterizationPropertiesEXT(VflVkReader *r, VkPhysicalDeviceLineRasterizationPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineRasterizationLineStateCreateInfo(VflVkWriter *w, const VkPipelineRasterizationLineStateCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRasterizationLineStateCreateInfo(VflVkReader *r, VkPipelineRasterizationLineStateCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineRasterizationLineStateCreateInfoKHR(VflVkWriter *w, const VkPipelineRasterizationLineStateCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineRasterizationLineStateCreateInfoKHR(VflVkReader *r, VkPipelineRasterizationLineStateCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineRasterizationLineStateCreateInfoEXT(VflVkWriter *w, const VkPipelineRasterizationLineStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineRasterizationLineStateCreateInfoEXT(VflVkReader *r, VkPipelineRasterizationLineStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePipelineCreationCacheControlFeatures(VflVkWriter *w, const VkPhysicalDevicePipelineCreationCacheControlFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineCreationCacheControlFeatures(VflVkReader *r, VkPhysicalDevicePipelineCreationCacheControlFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineCreationCacheControlFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePipelineCreationCacheControlFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineCreationCacheControlFeaturesEXT(VflVkReader *r, VkPhysicalDevicePipelineCreationCacheControlFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan11Features(VflVkWriter *w, const VkPhysicalDeviceVulkan11Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan11Features(VflVkReader *r, VkPhysicalDeviceVulkan11Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan11Properties(VflVkWriter *w, const VkPhysicalDeviceVulkan11Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan11Properties(VflVkReader *r, VkPhysicalDeviceVulkan11Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan12Features(VflVkWriter *w, const VkPhysicalDeviceVulkan12Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan12Features(VflVkReader *r, VkPhysicalDeviceVulkan12Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan12Properties(VflVkWriter *w, const VkPhysicalDeviceVulkan12Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan12Properties(VflVkReader *r, VkPhysicalDeviceVulkan12Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan13Features(VflVkWriter *w, const VkPhysicalDeviceVulkan13Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan13Features(VflVkReader *r, VkPhysicalDeviceVulkan13Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan13Properties(VflVkWriter *w, const VkPhysicalDeviceVulkan13Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan13Properties(VflVkReader *r, VkPhysicalDeviceVulkan13Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan14Features(VflVkWriter *w, const VkPhysicalDeviceVulkan14Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan14Features(VflVkReader *r, VkPhysicalDeviceVulkan14Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVulkan14Properties(VflVkWriter *w, const VkPhysicalDeviceVulkan14Properties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->copySrcLayoutCount); vfl_vk_w_u32(w, _n); if (_n && s->pCopySrcLayouts) vfl_vk_w_bytes(w, s->pCopySrcLayouts, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); }
    { uint32_t _n = (uint32_t)(s->copyDstLayoutCount); vfl_vk_w_u32(w, _n); if (_n && s->pCopyDstLayouts) vfl_vk_w_bytes(w, s->pCopyDstLayouts, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); }
}

static void vfl_vk_unpack_VkPhysicalDeviceVulkan14Properties(VflVkReader *r, VkPhysicalDeviceVulkan14Properties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCopySrcLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); s->pCopySrcLayouts = _p; } else s->pCopySrcLayouts = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCopyDstLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); s->pCopyDstLayouts = _p; } else s->pCopyDstLayouts = NULL; }
}
static void vfl_vk_pack_VkPipelineCompilerControlCreateInfoAMD(VflVkWriter *w, const VkPipelineCompilerControlCreateInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineCompilerControlCreateInfoAMD(VflVkReader *r, VkPipelineCompilerControlCreateInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCoherentMemoryFeaturesAMD(VflVkWriter *w, const VkPhysicalDeviceCoherentMemoryFeaturesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCoherentMemoryFeaturesAMD(VflVkReader *r, VkPhysicalDeviceCoherentMemoryFeaturesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGpaPerfBlockPropertiesAMD(VflVkWriter *w, const VkGpaPerfBlockPropertiesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkGpaPerfBlockPropertiesAMD(VflVkReader *r, VkGpaPerfBlockPropertiesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceGpaFeaturesAMD(VflVkWriter *w, const VkPhysicalDeviceGpaFeaturesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceGpaFeaturesAMD(VflVkReader *r, VkPhysicalDeviceGpaFeaturesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceGpaPropertiesAMD(VflVkWriter *w, const VkPhysicalDeviceGpaPropertiesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->perfBlockCount); vfl_vk_w_u32(w, _n); if (_n && s->pPerfBlocks) vfl_vk_w_bytes(w, s->pPerfBlocks, _n * (uint32_t)sizeof(*s->pPerfBlocks)); }
}

static void vfl_vk_unpack_VkPhysicalDeviceGpaPropertiesAMD(VflVkReader *r, VkPhysicalDeviceGpaPropertiesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPerfBlocks)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPerfBlocks)); s->pPerfBlocks = _p; } else s->pPerfBlocks = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceGpaProperties2AMD(VflVkWriter *w, const VkPhysicalDeviceGpaProperties2AMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceGpaProperties2AMD(VflVkReader *r, VkPhysicalDeviceGpaProperties2AMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGpaPerfCounterAMD(VflVkWriter *w, const VkGpaPerfCounterAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkGpaPerfCounterAMD(VflVkReader *r, VkGpaPerfCounterAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkGpaSampleBeginInfoAMD(VflVkWriter *w, const VkGpaSampleBeginInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->perfCounterCount); vfl_vk_w_u32(w, _n); if (_n && s->pPerfCounters) vfl_vk_w_bytes(w, s->pPerfCounters, _n * (uint32_t)sizeof(*s->pPerfCounters)); }
}

static void vfl_vk_unpack_VkGpaSampleBeginInfoAMD(VflVkReader *r, VkGpaSampleBeginInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPerfCounters)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPerfCounters)); s->pPerfCounters = _p; } else s->pPerfCounters = NULL; }
}
static void vfl_vk_pack_VkGpaDeviceClockModeInfoAMD(VflVkWriter *w, const VkGpaDeviceClockModeInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGpaDeviceClockModeInfoAMD(VflVkReader *r, VkGpaDeviceClockModeInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGpaDeviceGetClockInfoAMD(VflVkWriter *w, const VkGpaDeviceGetClockInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGpaDeviceGetClockInfoAMD(VflVkReader *r, VkGpaDeviceGetClockInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGpaSessionCreateInfoAMD(VflVkWriter *w, const VkGpaSessionCreateInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGpaSessionCreateInfoAMD(VflVkReader *r, VkGpaSessionCreateInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceToolPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceToolPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceToolPropertiesEXT(VflVkReader *r, VkPhysicalDeviceToolPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSamplerCustomBorderColorCreateInfoEXT(VflVkWriter *w, const VkSamplerCustomBorderColorCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerCustomBorderColorCreateInfoEXT(VflVkReader *r, VkSamplerCustomBorderColorCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCustomBorderColorPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceCustomBorderColorPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCustomBorderColorPropertiesEXT(VflVkReader *r, VkPhysicalDeviceCustomBorderColorPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCustomBorderColorFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceCustomBorderColorFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCustomBorderColorFeaturesEXT(VflVkReader *r, VkPhysicalDeviceCustomBorderColorFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerBorderColorComponentMappingCreateInfoEXT(VflVkWriter *w, const VkSamplerBorderColorComponentMappingCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerBorderColorComponentMappingCreateInfoEXT(VflVkReader *r, VkSamplerBorderColorComponentMappingCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceBorderColorSwizzleFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceBorderColorSwizzleFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceBorderColorSwizzleFeaturesEXT(VflVkReader *r, VkPhysicalDeviceBorderColorSwizzleFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureGeometryTrianglesDataKHR(VflVkWriter *w, const VkAccelerationStructureGeometryTrianglesDataKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureGeometryTrianglesDataKHR(VflVkReader *r, VkAccelerationStructureGeometryTrianglesDataKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureGeometryAabbsDataKHR(VflVkWriter *w, const VkAccelerationStructureGeometryAabbsDataKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureGeometryAabbsDataKHR(VflVkReader *r, VkAccelerationStructureGeometryAabbsDataKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureGeometryInstancesDataKHR(VflVkWriter *w, const VkAccelerationStructureGeometryInstancesDataKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureGeometryInstancesDataKHR(VflVkReader *r, VkAccelerationStructureGeometryInstancesDataKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureGeometryLinearSweptSpheresDataNV(VflVkWriter *w, const VkAccelerationStructureGeometryLinearSweptSpheresDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureGeometryLinearSweptSpheresDataNV(VflVkReader *r, VkAccelerationStructureGeometryLinearSweptSpheresDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureGeometrySpheresDataNV(VflVkWriter *w, const VkAccelerationStructureGeometrySpheresDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureGeometrySpheresDataNV(VflVkReader *r, VkAccelerationStructureGeometrySpheresDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureGeometryKHR(VflVkWriter *w, const VkAccelerationStructureGeometryKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureGeometryKHR(VflVkReader *r, VkAccelerationStructureGeometryKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureBuildGeometryInfoKHR(VflVkWriter *w, const VkAccelerationStructureBuildGeometryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->geometryCount); vfl_vk_w_u32(w, _n); if (_n && s->pGeometries) vfl_vk_w_bytes(w, s->pGeometries, _n * (uint32_t)sizeof(*s->pGeometries)); }
    { uint32_t _n = (uint32_t)(s->geometryCount); vfl_vk_w_u32(w, _n); if (_n && s->ppGeometries) vfl_vk_w_bytes(w, s->ppGeometries, _n * (uint32_t)sizeof(*s->ppGeometries)); }
}

static void vfl_vk_unpack_VkAccelerationStructureBuildGeometryInfoKHR(VflVkReader *r, VkAccelerationStructureBuildGeometryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pGeometries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pGeometries)); s->pGeometries = _p; } else s->pGeometries = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->ppGeometries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->ppGeometries)); s->ppGeometries = _p; } else s->ppGeometries = NULL; }
}
static void vfl_vk_pack_VkAccelerationStructureBuildRangeInfoKHR(VflVkWriter *w, const VkAccelerationStructureBuildRangeInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAccelerationStructureBuildRangeInfoKHR(VflVkReader *r, VkAccelerationStructureBuildRangeInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAccelerationStructureCreateInfoKHR(VflVkWriter *w, const VkAccelerationStructureCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureCreateInfoKHR(VflVkReader *r, VkAccelerationStructureCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAabbPositionsKHR(VflVkWriter *w, const VkAabbPositionsKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAabbPositionsKHR(VflVkReader *r, VkAabbPositionsKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAabbPositionsNV(VflVkWriter *w, const VkAabbPositionsNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAabbPositionsNV(VflVkReader *r, VkAabbPositionsNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkTransformMatrixKHR(VflVkWriter *w, const VkTransformMatrixKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkTransformMatrixKHR(VflVkReader *r, VkTransformMatrixKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkTransformMatrixNV(VflVkWriter *w, const VkTransformMatrixNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkTransformMatrixNV(VflVkReader *r, VkTransformMatrixNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAccelerationStructureInstanceKHR(VflVkWriter *w, const VkAccelerationStructureInstanceKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAccelerationStructureInstanceKHR(VflVkReader *r, VkAccelerationStructureInstanceKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAccelerationStructureInstanceNV(VflVkWriter *w, const VkAccelerationStructureInstanceNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAccelerationStructureInstanceNV(VflVkReader *r, VkAccelerationStructureInstanceNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAccelerationStructureDeviceAddressInfoKHR(VflVkWriter *w, const VkAccelerationStructureDeviceAddressInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureDeviceAddressInfoKHR(VflVkReader *r, VkAccelerationStructureDeviceAddressInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureVersionInfoKHR(VflVkWriter *w, const VkAccelerationStructureVersionInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkAccelerationStructureVersionInfoKHR(VflVkReader *r, VkAccelerationStructureVersionInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkCopyAccelerationStructureInfoKHR(VflVkWriter *w, const VkCopyAccelerationStructureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyAccelerationStructureInfoKHR(VflVkReader *r, VkCopyAccelerationStructureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyAccelerationStructureToMemoryInfoKHR(VflVkWriter *w, const VkCopyAccelerationStructureToMemoryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyAccelerationStructureToMemoryInfoKHR(VflVkReader *r, VkCopyAccelerationStructureToMemoryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyMemoryToAccelerationStructureInfoKHR(VflVkWriter *w, const VkCopyMemoryToAccelerationStructureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyMemoryToAccelerationStructureInfoKHR(VflVkReader *r, VkCopyMemoryToAccelerationStructureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRayTracingPipelineInterfaceCreateInfoKHR(VflVkWriter *w, const VkRayTracingPipelineInterfaceCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRayTracingPipelineInterfaceCreateInfoKHR(VflVkReader *r, VkRayTracingPipelineInterfaceCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineLibraryCreateInfoKHR(VflVkWriter *w, const VkPipelineLibraryCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->libraryCount); vfl_vk_w_u32(w, _n); if (_n && s->pLibraries) vfl_vk_w_bytes(w, s->pLibraries, _n * (uint32_t)sizeof(*s->pLibraries)); }
}

static void vfl_vk_unpack_VkPipelineLibraryCreateInfoKHR(VflVkReader *r, VkPipelineLibraryCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pLibraries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pLibraries)); s->pLibraries = _p; } else s->pLibraries = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceExtendedDynamicStateFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceExtendedDynamicStateFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExtendedDynamicStateFeaturesEXT(VflVkReader *r, VkPhysicalDeviceExtendedDynamicStateFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExtendedDynamicState2FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceExtendedDynamicState2FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExtendedDynamicState2FeaturesEXT(VflVkReader *r, VkPhysicalDeviceExtendedDynamicState2FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExtendedDynamicState3FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceExtendedDynamicState3FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExtendedDynamicState3FeaturesEXT(VflVkReader *r, VkPhysicalDeviceExtendedDynamicState3FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExtendedDynamicState3PropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceExtendedDynamicState3PropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExtendedDynamicState3PropertiesEXT(VflVkReader *r, VkPhysicalDeviceExtendedDynamicState3PropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExtendedFlagsFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceExtendedFlagsFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExtendedFlagsFeaturesKHR(VflVkReader *r, VkPhysicalDeviceExtendedFlagsFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkColorBlendEquationEXT(VflVkWriter *w, const VkColorBlendEquationEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkColorBlendEquationEXT(VflVkReader *r, VkColorBlendEquationEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkColorBlendAdvancedEXT(VflVkWriter *w, const VkColorBlendAdvancedEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkColorBlendAdvancedEXT(VflVkReader *r, VkColorBlendAdvancedEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassTransformBeginInfoQCOM(VflVkWriter *w, const VkRenderPassTransformBeginInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderPassTransformBeginInfoQCOM(VflVkReader *r, VkRenderPassTransformBeginInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyCommandTransformInfoQCOM(VflVkWriter *w, const VkCopyCommandTransformInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyCommandTransformInfoQCOM(VflVkReader *r, VkCopyCommandTransformInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferInheritanceRenderPassTransformInfoQCOM(VflVkWriter *w, const VkCommandBufferInheritanceRenderPassTransformInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCommandBufferInheritanceRenderPassTransformInfoQCOM(VflVkReader *r, VkCommandBufferInheritanceRenderPassTransformInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV(VflVkWriter *w, const VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV(VflVkReader *r, VkPhysicalDevicePartitionedAccelerationStructureFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV(VflVkWriter *w, const VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV(VflVkReader *r, VkPhysicalDevicePartitionedAccelerationStructurePropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBuildPartitionedAccelerationStructureIndirectCommandNV(VflVkWriter *w, const VkBuildPartitionedAccelerationStructureIndirectCommandNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBuildPartitionedAccelerationStructureIndirectCommandNV(VflVkReader *r, VkBuildPartitionedAccelerationStructureIndirectCommandNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPartitionedAccelerationStructureFlagsNV(VflVkWriter *w, const VkPartitionedAccelerationStructureFlagsNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPartitionedAccelerationStructureFlagsNV(VflVkReader *r, VkPartitionedAccelerationStructureFlagsNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPartitionedAccelerationStructureWriteInstanceDataNV(VflVkWriter *w, const VkPartitionedAccelerationStructureWriteInstanceDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPartitionedAccelerationStructureWriteInstanceDataNV(VflVkReader *r, VkPartitionedAccelerationStructureWriteInstanceDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPartitionedAccelerationStructureUpdateInstanceDataNV(VflVkWriter *w, const VkPartitionedAccelerationStructureUpdateInstanceDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPartitionedAccelerationStructureUpdateInstanceDataNV(VflVkReader *r, VkPartitionedAccelerationStructureUpdateInstanceDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPartitionedAccelerationStructureWritePartitionTranslationDataNV(VflVkWriter *w, const VkPartitionedAccelerationStructureWritePartitionTranslationDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPartitionedAccelerationStructureWritePartitionTranslationDataNV(VflVkReader *r, VkPartitionedAccelerationStructureWritePartitionTranslationDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkWriteDescriptorSetPartitionedAccelerationStructureNV(VflVkWriter *w, const VkWriteDescriptorSetPartitionedAccelerationStructureNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->accelerationStructureCount); vfl_vk_w_u32(w, _n); if (_n && s->pAccelerationStructures) vfl_vk_w_bytes(w, s->pAccelerationStructures, _n * (uint32_t)sizeof(*s->pAccelerationStructures)); }
}

static void vfl_vk_unpack_VkWriteDescriptorSetPartitionedAccelerationStructureNV(VflVkReader *r, VkWriteDescriptorSetPartitionedAccelerationStructureNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pAccelerationStructures)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pAccelerationStructures)); s->pAccelerationStructures = _p; } else s->pAccelerationStructures = NULL; }
}
static void vfl_vk_pack_VkPartitionedAccelerationStructureInstancesInputNV(VflVkWriter *w, const VkPartitionedAccelerationStructureInstancesInputNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPartitionedAccelerationStructureInstancesInputNV(VflVkReader *r, VkPartitionedAccelerationStructureInstancesInputNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBuildPartitionedAccelerationStructureInfoNV(VflVkWriter *w, const VkBuildPartitionedAccelerationStructureInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBuildPartitionedAccelerationStructureInfoNV(VflVkReader *r, VkBuildPartitionedAccelerationStructureInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDiagnosticsConfigFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceDiagnosticsConfigFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDiagnosticsConfigFeaturesNV(VflVkReader *r, VkPhysicalDeviceDiagnosticsConfigFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceDiagnosticsConfigCreateInfoNV(VflVkWriter *w, const VkDeviceDiagnosticsConfigCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceDiagnosticsConfigCreateInfoNV(VflVkReader *r, VkDeviceDiagnosticsConfigCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures(VflVkWriter *w, const VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures(VflVkReader *r, VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeaturesKHR(VflVkReader *r, VkPhysicalDeviceZeroInitializeWorkgroupMemoryFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderSubgroupUniformControlFlowFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRobustness2FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceRobustness2FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRobustness2FeaturesKHR(VflVkReader *r, VkPhysicalDeviceRobustness2FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRobustness2FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceRobustness2FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceRobustness2FeaturesEXT(VflVkReader *r, VkPhysicalDeviceRobustness2FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceRobustness2PropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceRobustness2PropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRobustness2PropertiesKHR(VflVkReader *r, VkPhysicalDeviceRobustness2PropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRobustness2PropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceRobustness2PropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceRobustness2PropertiesEXT(VflVkReader *r, VkPhysicalDeviceRobustness2PropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceImageRobustnessFeatures(VflVkWriter *w, const VkPhysicalDeviceImageRobustnessFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageRobustnessFeatures(VflVkReader *r, VkPhysicalDeviceImageRobustnessFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageRobustnessFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceImageRobustnessFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceImageRobustnessFeaturesEXT(VflVkReader *r, VkPhysicalDeviceImageRobustnessFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR(VflVkReader *r, VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevice4444FormatsFeaturesEXT(VflVkWriter *w, const VkPhysicalDevice4444FormatsFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevice4444FormatsFeaturesEXT(VflVkReader *r, VkPhysicalDevice4444FormatsFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSubpassShadingFeaturesHUAWEI(VflVkWriter *w, const VkPhysicalDeviceSubpassShadingFeaturesHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSubpassShadingFeaturesHUAWEI(VflVkReader *r, VkPhysicalDeviceSubpassShadingFeaturesHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI(VflVkWriter *w, const VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI(VflVkReader *r, VkPhysicalDeviceClusterCullingShaderFeaturesHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI(VflVkWriter *w, const VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI(VflVkReader *r, VkPhysicalDeviceClusterCullingShaderVrsFeaturesHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferCopy2KHR(VflVkWriter *w, const VkBufferCopy2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferCopy2KHR(VflVkReader *r, VkBufferCopy2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageCopy2KHR(VflVkWriter *w, const VkImageCopy2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageCopy2KHR(VflVkReader *r, VkImageCopy2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageBlit2KHR(VflVkWriter *w, const VkImageBlit2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageBlit2KHR(VflVkReader *r, VkImageBlit2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferImageCopy2KHR(VflVkWriter *w, const VkBufferImageCopy2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferImageCopy2KHR(VflVkReader *r, VkBufferImageCopy2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageResolve2KHR(VflVkWriter *w, const VkImageResolve2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageResolve2KHR(VflVkReader *r, VkImageResolve2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyBufferInfo2KHR(VflVkWriter *w, const VkCopyBufferInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyBufferInfo2KHR(VflVkReader *r, VkCopyBufferInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyImageInfo2KHR(VflVkWriter *w, const VkCopyImageInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyImageInfo2KHR(VflVkReader *r, VkCopyImageInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBlitImageInfo2KHR(VflVkWriter *w, const VkBlitImageInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBlitImageInfo2KHR(VflVkReader *r, VkBlitImageInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyBufferToImageInfo2KHR(VflVkWriter *w, const VkCopyBufferToImageInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyBufferToImageInfo2KHR(VflVkReader *r, VkCopyBufferToImageInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyImageToBufferInfo2KHR(VflVkWriter *w, const VkCopyImageToBufferInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyImageToBufferInfo2KHR(VflVkReader *r, VkCopyImageToBufferInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkResolveImageInfo2KHR(VflVkWriter *w, const VkResolveImageInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkResolveImageInfo2KHR(VflVkReader *r, VkResolveImageInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFragmentShadingRateAttachmentInfoKHR(VflVkWriter *w, const VkFragmentShadingRateAttachmentInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkFragmentShadingRateAttachmentInfoKHR(VflVkReader *r, VkFragmentShadingRateAttachmentInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPipelineFragmentShadingRateStateCreateInfoKHR(VflVkWriter *w, const VkPipelineFragmentShadingRateStateCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineFragmentShadingRateStateCreateInfoKHR(VflVkReader *r, VkPipelineFragmentShadingRateStateCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShadingRateFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceFragmentShadingRateFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShadingRateFeaturesKHR(VflVkReader *r, VkPhysicalDeviceFragmentShadingRateFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShadingRatePropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceFragmentShadingRatePropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShadingRatePropertiesKHR(VflVkReader *r, VkPhysicalDeviceFragmentShadingRatePropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShadingRateKHR(VflVkWriter *w, const VkPhysicalDeviceFragmentShadingRateKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShadingRateKHR(VflVkReader *r, VkPhysicalDeviceFragmentShadingRateKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderTerminateInvocationFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderTerminateInvocationFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderTerminateInvocationFeatures(VflVkReader *r, VkPhysicalDeviceShaderTerminateInvocationFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderTerminateInvocationFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderTerminateInvocationFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderTerminateInvocationFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderTerminateInvocationFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV(VflVkReader *r, VkPhysicalDeviceFragmentShadingRateEnumsFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV(VflVkReader *r, VkPhysicalDeviceFragmentShadingRateEnumsPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineFragmentShadingRateEnumStateCreateInfoNV(VflVkWriter *w, const VkPipelineFragmentShadingRateEnumStateCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineFragmentShadingRateEnumStateCreateInfoNV(VflVkReader *r, VkPipelineFragmentShadingRateEnumStateCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureBuildSizesInfoKHR(VflVkWriter *w, const VkAccelerationStructureBuildSizesInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureBuildSizesInfoKHR(VflVkReader *r, VkAccelerationStructureBuildSizesInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImage2DViewOf3DFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceImage2DViewOf3DFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImage2DViewOf3DFeaturesEXT(VflVkReader *r, VkPhysicalDeviceImage2DViewOf3DFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT(VflVkReader *r, VkPhysicalDeviceImageSlicedViewOf3DFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT(VflVkReader *r, VkPhysicalDeviceAttachmentFeedbackLoopDynamicStateFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT(VflVkReader *r, VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT(VflVkReader *r, VkPhysicalDeviceLegacyVertexAttributesPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMutableDescriptorTypeFeaturesVALVE(VflVkWriter *w, const VkPhysicalDeviceMutableDescriptorTypeFeaturesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceMutableDescriptorTypeFeaturesVALVE(VflVkReader *r, VkPhysicalDeviceMutableDescriptorTypeFeaturesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMutableDescriptorTypeListEXT(VflVkWriter *w, const VkMutableDescriptorTypeListEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->descriptorTypeCount); vfl_vk_w_u32(w, _n); if (_n && s->pDescriptorTypes) vfl_vk_w_bytes(w, s->pDescriptorTypes, _n * (uint32_t)sizeof(*s->pDescriptorTypes)); }
}

static void vfl_vk_unpack_VkMutableDescriptorTypeListEXT(VflVkReader *r, VkMutableDescriptorTypeListEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDescriptorTypes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDescriptorTypes)); s->pDescriptorTypes = _p; } else s->pDescriptorTypes = NULL; }
}
static void vfl_vk_pack_VkMutableDescriptorTypeListVALVE(VflVkWriter *w, const VkMutableDescriptorTypeListVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMutableDescriptorTypeListVALVE(VflVkReader *r, VkMutableDescriptorTypeListVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMutableDescriptorTypeCreateInfoEXT(VflVkWriter *w, const VkMutableDescriptorTypeCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->mutableDescriptorTypeListCount); vfl_vk_w_u32(w, _n); if (_n && s->pMutableDescriptorTypeLists) vfl_vk_w_bytes(w, s->pMutableDescriptorTypeLists, _n * (uint32_t)sizeof(*s->pMutableDescriptorTypeLists)); }
}

static void vfl_vk_unpack_VkMutableDescriptorTypeCreateInfoEXT(VflVkReader *r, VkMutableDescriptorTypeCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pMutableDescriptorTypeLists)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pMutableDescriptorTypeLists)); s->pMutableDescriptorTypeLists = _p; } else s->pMutableDescriptorTypeLists = NULL; }
}
static void vfl_vk_pack_VkMutableDescriptorTypeCreateInfoVALVE(VflVkWriter *w, const VkMutableDescriptorTypeCreateInfoVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMutableDescriptorTypeCreateInfoVALVE(VflVkReader *r, VkMutableDescriptorTypeCreateInfoVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDepthClipControlFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDepthClipControlFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthClipControlFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDepthClipControlFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT(VflVkReader *r, VkPhysicalDeviceZeroInitializeDeviceMemoryFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBeginCustomResolveInfoEXT(VflVkWriter *w, const VkBeginCustomResolveInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBeginCustomResolveInfoEXT(VflVkReader *r, VkBeginCustomResolveInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCustomResolveFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceCustomResolveFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCustomResolveFeaturesEXT(VflVkReader *r, VkPhysicalDeviceCustomResolveFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCustomResolveCreateInfoEXT(VflVkWriter *w, const VkCustomResolveCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachmentFormats) vfl_vk_w_bytes(w, s->pColorAttachmentFormats, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); }
}

static void vfl_vk_unpack_VkCustomResolveCreateInfoEXT(VflVkReader *r, VkCustomResolveCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachmentFormats)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); s->pColorAttachmentFormats = _p; } else s->pColorAttachmentFormats = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDeviceGeneratedCommandsFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT(VflVkReader *r, VkPhysicalDeviceDeviceGeneratedCommandsPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGeneratedCommandsPipelineInfoEXT(VflVkWriter *w, const VkGeneratedCommandsPipelineInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGeneratedCommandsPipelineInfoEXT(VflVkReader *r, VkGeneratedCommandsPipelineInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGeneratedCommandsShaderInfoEXT(VflVkWriter *w, const VkGeneratedCommandsShaderInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->shaderCount); vfl_vk_w_u32(w, _n); if (_n && s->pShaders) vfl_vk_w_bytes(w, s->pShaders, _n * (uint32_t)sizeof(*s->pShaders)); }
}

static void vfl_vk_unpack_VkGeneratedCommandsShaderInfoEXT(VflVkReader *r, VkGeneratedCommandsShaderInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pShaders)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pShaders)); s->pShaders = _p; } else s->pShaders = NULL; }
}
static void vfl_vk_pack_VkGeneratedCommandsMemoryRequirementsInfoEXT(VflVkWriter *w, const VkGeneratedCommandsMemoryRequirementsInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGeneratedCommandsMemoryRequirementsInfoEXT(VflVkReader *r, VkGeneratedCommandsMemoryRequirementsInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkIndirectExecutionSetPipelineInfoEXT(VflVkWriter *w, const VkIndirectExecutionSetPipelineInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkIndirectExecutionSetPipelineInfoEXT(VflVkReader *r, VkIndirectExecutionSetPipelineInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkIndirectExecutionSetShaderLayoutInfoEXT(VflVkWriter *w, const VkIndirectExecutionSetShaderLayoutInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->setLayoutCount); vfl_vk_w_u32(w, _n); if (_n && s->pSetLayouts) vfl_vk_w_bytes(w, s->pSetLayouts, _n * (uint32_t)sizeof(*s->pSetLayouts)); }
}

static void vfl_vk_unpack_VkIndirectExecutionSetShaderLayoutInfoEXT(VflVkReader *r, VkIndirectExecutionSetShaderLayoutInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSetLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSetLayouts)); s->pSetLayouts = _p; } else s->pSetLayouts = NULL; }
}
static void vfl_vk_pack_VkIndirectExecutionSetShaderInfoEXT(VflVkWriter *w, const VkIndirectExecutionSetShaderInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->shaderCount); vfl_vk_w_u32(w, _n); if (_n && s->pInitialShaders) vfl_vk_w_bytes(w, s->pInitialShaders, _n * (uint32_t)sizeof(*s->pInitialShaders)); }
    { uint32_t _n = (uint32_t)(s->shaderCount); vfl_vk_w_u32(w, _n); if (_n && s->pSetLayoutInfos) vfl_vk_w_bytes(w, s->pSetLayoutInfos, _n * (uint32_t)sizeof(*s->pSetLayoutInfos)); }
    { uint32_t _n = (uint32_t)(s->pushConstantRangeCount); vfl_vk_w_u32(w, _n); if (_n && s->pPushConstantRanges) vfl_vk_w_bytes(w, s->pPushConstantRanges, _n * (uint32_t)sizeof(*s->pPushConstantRanges)); }
}

static void vfl_vk_unpack_VkIndirectExecutionSetShaderInfoEXT(VflVkReader *r, VkIndirectExecutionSetShaderInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pInitialShaders)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pInitialShaders)); s->pInitialShaders = _p; } else s->pInitialShaders = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSetLayoutInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSetLayoutInfos)); s->pSetLayoutInfos = _p; } else s->pSetLayoutInfos = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPushConstantRanges)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPushConstantRanges)); s->pPushConstantRanges = _p; } else s->pPushConstantRanges = NULL; }
}
static void vfl_vk_pack_VkIndirectExecutionSetCreateInfoEXT(VflVkWriter *w, const VkIndirectExecutionSetCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkIndirectExecutionSetCreateInfoEXT(VflVkReader *r, VkIndirectExecutionSetCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGeneratedCommandsInfoEXT(VflVkWriter *w, const VkGeneratedCommandsInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGeneratedCommandsInfoEXT(VflVkReader *r, VkGeneratedCommandsInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkWriteIndirectExecutionSetPipelineEXT(VflVkWriter *w, const VkWriteIndirectExecutionSetPipelineEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkWriteIndirectExecutionSetPipelineEXT(VflVkReader *r, VkWriteIndirectExecutionSetPipelineEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkWriteIndirectExecutionSetShaderEXT(VflVkWriter *w, const VkWriteIndirectExecutionSetShaderEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkWriteIndirectExecutionSetShaderEXT(VflVkReader *r, VkWriteIndirectExecutionSetShaderEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkIndirectCommandsLayoutCreateInfoEXT(VflVkWriter *w, const VkIndirectCommandsLayoutCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->tokenCount); vfl_vk_w_u32(w, _n); if (_n && s->pTokens) vfl_vk_w_bytes(w, s->pTokens, _n * (uint32_t)sizeof(*s->pTokens)); }
}

static void vfl_vk_unpack_VkIndirectCommandsLayoutCreateInfoEXT(VflVkReader *r, VkIndirectCommandsLayoutCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTokens)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTokens)); s->pTokens = _p; } else s->pTokens = NULL; }
}
static void vfl_vk_pack_VkIndirectCommandsLayoutTokenEXT(VflVkWriter *w, const VkIndirectCommandsLayoutTokenEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkIndirectCommandsLayoutTokenEXT(VflVkReader *r, VkIndirectCommandsLayoutTokenEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrawIndirectCountIndirectCommandEXT(VflVkWriter *w, const VkDrawIndirectCountIndirectCommandEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDrawIndirectCountIndirectCommandEXT(VflVkReader *r, VkDrawIndirectCountIndirectCommandEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkIndirectCommandsVertexBufferTokenEXT(VflVkWriter *w, const VkIndirectCommandsVertexBufferTokenEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkIndirectCommandsVertexBufferTokenEXT(VflVkReader *r, VkIndirectCommandsVertexBufferTokenEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindVertexBufferIndirectCommandEXT(VflVkWriter *w, const VkBindVertexBufferIndirectCommandEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindVertexBufferIndirectCommandEXT(VflVkReader *r, VkBindVertexBufferIndirectCommandEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkIndirectCommandsIndexBufferTokenEXT(VflVkWriter *w, const VkIndirectCommandsIndexBufferTokenEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkIndirectCommandsIndexBufferTokenEXT(VflVkReader *r, VkIndirectCommandsIndexBufferTokenEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindIndexBufferIndirectCommandEXT(VflVkWriter *w, const VkBindIndexBufferIndirectCommandEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindIndexBufferIndirectCommandEXT(VflVkReader *r, VkBindIndexBufferIndirectCommandEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkIndirectCommandsPushConstantTokenEXT(VflVkWriter *w, const VkIndirectCommandsPushConstantTokenEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkIndirectCommandsPushConstantTokenEXT(VflVkReader *r, VkIndirectCommandsPushConstantTokenEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkIndirectCommandsExecutionSetTokenEXT(VflVkWriter *w, const VkIndirectCommandsExecutionSetTokenEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkIndirectCommandsExecutionSetTokenEXT(VflVkReader *r, VkIndirectCommandsExecutionSetTokenEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineViewportDepthClipControlCreateInfoEXT(VflVkWriter *w, const VkPipelineViewportDepthClipControlCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineViewportDepthClipControlCreateInfoEXT(VflVkReader *r, VkPipelineViewportDepthClipControlCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDepthClampControlFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDepthClampControlFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthClampControlFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDepthClampControlFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineViewportDepthClampControlCreateInfoEXT(VflVkWriter *w, const VkPipelineViewportDepthClampControlCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkPipelineViewportDepthClampControlCreateInfoEXT(VflVkReader *r, VkPipelineViewportDepthClampControlCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT(VflVkReader *r, VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalMemoryRDMAFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceExternalMemoryRDMAFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalMemoryRDMAFeaturesNV(VflVkReader *r, VkPhysicalDeviceExternalMemoryRDMAFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderRelaxedExtendedInstructionFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceColorWriteEnableFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceColorWriteEnableFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceColorWriteEnableFeaturesEXT(VflVkReader *r, VkPhysicalDeviceColorWriteEnableFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineColorWriteCreateInfoEXT(VflVkWriter *w, const VkPipelineColorWriteCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->attachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorWriteEnables) vfl_vk_w_bytes(w, s->pColorWriteEnables, _n * (uint32_t)sizeof(*s->pColorWriteEnables)); }
}

static void vfl_vk_unpack_VkPipelineColorWriteCreateInfoEXT(VflVkReader *r, VkPipelineColorWriteCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorWriteEnables)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorWriteEnables)); s->pColorWriteEnables = _p; } else s->pColorWriteEnables = NULL; }
}
static void vfl_vk_pack_VkMemoryBarrier2KHR(VflVkWriter *w, const VkMemoryBarrier2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryBarrier2KHR(VflVkReader *r, VkMemoryBarrier2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageMemoryBarrier2KHR(VflVkWriter *w, const VkImageMemoryBarrier2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageMemoryBarrier2KHR(VflVkReader *r, VkImageMemoryBarrier2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBufferMemoryBarrier2KHR(VflVkWriter *w, const VkBufferMemoryBarrier2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBufferMemoryBarrier2KHR(VflVkReader *r, VkBufferMemoryBarrier2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryBarrierAccessFlags3KHR(VflVkWriter *w, const VkMemoryBarrierAccessFlags3KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryBarrierAccessFlags3KHR(VflVkReader *r, VkMemoryBarrierAccessFlags3KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDependencyInfoKHR(VflVkWriter *w, const VkDependencyInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDependencyInfoKHR(VflVkReader *r, VkDependencyInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSemaphoreSubmitInfoKHR(VflVkWriter *w, const VkSemaphoreSubmitInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSemaphoreSubmitInfoKHR(VflVkReader *r, VkSemaphoreSubmitInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCommandBufferSubmitInfoKHR(VflVkWriter *w, const VkCommandBufferSubmitInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCommandBufferSubmitInfoKHR(VflVkReader *r, VkCommandBufferSubmitInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubmitInfo2KHR(VflVkWriter *w, const VkSubmitInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubmitInfo2KHR(VflVkReader *r, VkSubmitInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyCheckpointProperties2NV(VflVkWriter *w, const VkQueueFamilyCheckpointProperties2NV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyCheckpointProperties2NV(VflVkReader *r, VkQueueFamilyCheckpointProperties2NV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCheckpointData2NV(VflVkWriter *w, const VkCheckpointData2NV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkCheckpointData2NV(VflVkReader *r, VkCheckpointData2NV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceSynchronization2Features(VflVkWriter *w, const VkPhysicalDeviceSynchronization2Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSynchronization2Features(VflVkReader *r, VkPhysicalDeviceSynchronization2Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSynchronization2FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceSynchronization2FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSynchronization2FeaturesKHR(VflVkReader *r, VkPhysicalDeviceSynchronization2FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR(VflVkReader *r, VkPhysicalDeviceUnifiedImageLayoutsFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceHostImageCopyFeatures(VflVkWriter *w, const VkPhysicalDeviceHostImageCopyFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceHostImageCopyFeatures(VflVkReader *r, VkPhysicalDeviceHostImageCopyFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceHostImageCopyFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceHostImageCopyFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceHostImageCopyFeaturesEXT(VflVkReader *r, VkPhysicalDeviceHostImageCopyFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceHostImageCopyProperties(VflVkWriter *w, const VkPhysicalDeviceHostImageCopyProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->copySrcLayoutCount); vfl_vk_w_u32(w, _n); if (_n && s->pCopySrcLayouts) vfl_vk_w_bytes(w, s->pCopySrcLayouts, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); }
    { uint32_t _n = (uint32_t)(s->copyDstLayoutCount); vfl_vk_w_u32(w, _n); if (_n && s->pCopyDstLayouts) vfl_vk_w_bytes(w, s->pCopyDstLayouts, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); }
}

static void vfl_vk_unpack_VkPhysicalDeviceHostImageCopyProperties(VflVkReader *r, VkPhysicalDeviceHostImageCopyProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCopySrcLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); s->pCopySrcLayouts = _p; } else s->pCopySrcLayouts = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCopyDstLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); s->pCopyDstLayouts = _p; } else s->pCopyDstLayouts = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceHostImageCopyPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceHostImageCopyPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceHostImageCopyPropertiesEXT(VflVkReader *r, VkPhysicalDeviceHostImageCopyPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryToImageCopy(VflVkWriter *w, const VkMemoryToImageCopy *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkMemoryToImageCopy(VflVkReader *r, VkMemoryToImageCopy *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkMemoryToImageCopyEXT(VflVkWriter *w, const VkMemoryToImageCopyEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryToImageCopyEXT(VflVkReader *r, VkMemoryToImageCopyEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageToMemoryCopy(VflVkWriter *w, const VkImageToMemoryCopy *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkImageToMemoryCopy(VflVkReader *r, VkImageToMemoryCopy *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkImageToMemoryCopyEXT(VflVkWriter *w, const VkImageToMemoryCopyEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageToMemoryCopyEXT(VflVkReader *r, VkImageToMemoryCopyEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyMemoryToImageInfo(VflVkWriter *w, const VkCopyMemoryToImageInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyMemoryToImageInfo(VflVkReader *r, VkCopyMemoryToImageInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkCopyMemoryToImageInfoEXT(VflVkWriter *w, const VkCopyMemoryToImageInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyMemoryToImageInfoEXT(VflVkReader *r, VkCopyMemoryToImageInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyImageToMemoryInfo(VflVkWriter *w, const VkCopyImageToMemoryInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyImageToMemoryInfo(VflVkReader *r, VkCopyImageToMemoryInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkCopyImageToMemoryInfoEXT(VflVkWriter *w, const VkCopyImageToMemoryInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyImageToMemoryInfoEXT(VflVkReader *r, VkCopyImageToMemoryInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCopyImageToImageInfo(VflVkWriter *w, const VkCopyImageToImageInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyImageToImageInfo(VflVkReader *r, VkCopyImageToImageInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkCopyImageToImageInfoEXT(VflVkWriter *w, const VkCopyImageToImageInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCopyImageToImageInfoEXT(VflVkReader *r, VkCopyImageToImageInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkHostImageLayoutTransitionInfo(VflVkWriter *w, const VkHostImageLayoutTransitionInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkHostImageLayoutTransitionInfo(VflVkReader *r, VkHostImageLayoutTransitionInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkHostImageLayoutTransitionInfoEXT(VflVkWriter *w, const VkHostImageLayoutTransitionInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkHostImageLayoutTransitionInfoEXT(VflVkReader *r, VkHostImageLayoutTransitionInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubresourceHostMemcpySize(VflVkWriter *w, const VkSubresourceHostMemcpySize *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubresourceHostMemcpySize(VflVkReader *r, VkSubresourceHostMemcpySize *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSubresourceHostMemcpySizeEXT(VflVkWriter *w, const VkSubresourceHostMemcpySizeEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubresourceHostMemcpySizeEXT(VflVkReader *r, VkSubresourceHostMemcpySizeEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkHostImageCopyDevicePerformanceQuery(VflVkWriter *w, const VkHostImageCopyDevicePerformanceQuery *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkHostImageCopyDevicePerformanceQuery(VflVkReader *r, VkHostImageCopyDevicePerformanceQuery *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkHostImageCopyDevicePerformanceQueryEXT(VflVkWriter *w, const VkHostImageCopyDevicePerformanceQueryEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkHostImageCopyDevicePerformanceQueryEXT(VflVkReader *r, VkHostImageCopyDevicePerformanceQueryEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT(VflVkReader *r, VkPhysicalDevicePrimitivesGeneratedQueryFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLegacyDitheringFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceLegacyDitheringFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLegacyDitheringFeaturesEXT(VflVkReader *r, VkPhysicalDeviceLegacyDitheringFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfaceCapabilitiesPresentId2KHR(VflVkWriter *w, const VkSurfaceCapabilitiesPresentId2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceCapabilitiesPresentId2KHR(VflVkReader *r, VkSurfaceCapabilitiesPresentId2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfaceCapabilitiesPresentWait2KHR(VflVkWriter *w, const VkSurfaceCapabilitiesPresentWait2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfaceCapabilitiesPresentWait2KHR(VflVkReader *r, VkSurfaceCapabilitiesPresentWait2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSubpassResolvePerformanceQueryEXT(VflVkWriter *w, const VkSubpassResolvePerformanceQueryEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubpassResolvePerformanceQueryEXT(VflVkReader *r, VkSubpassResolvePerformanceQueryEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMultisampledRenderToSingleSampledInfoEXT(VflVkWriter *w, const VkMultisampledRenderToSingleSampledInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMultisampledRenderToSingleSampledInfoEXT(VflVkReader *r, VkMultisampledRenderToSingleSampledInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMultisampledRenderToSwapchainFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineProtectedAccessFeatures(VflVkWriter *w, const VkPhysicalDevicePipelineProtectedAccessFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineProtectedAccessFeatures(VflVkReader *r, VkPhysicalDevicePipelineProtectedAccessFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineProtectedAccessFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePipelineProtectedAccessFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineProtectedAccessFeaturesEXT(VflVkReader *r, VkPhysicalDevicePipelineProtectedAccessFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyVideoPropertiesKHR(VflVkWriter *w, const VkQueueFamilyVideoPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyVideoPropertiesKHR(VflVkReader *r, VkQueueFamilyVideoPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueueFamilyQueryResultStatusPropertiesKHR(VflVkWriter *w, const VkQueueFamilyQueryResultStatusPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyQueryResultStatusPropertiesKHR(VflVkReader *r, VkQueueFamilyQueryResultStatusPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoProfileListInfoKHR(VflVkWriter *w, const VkVideoProfileListInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->profileCount); vfl_vk_w_u32(w, _n); if (_n && s->pProfiles) vfl_vk_w_bytes(w, s->pProfiles, _n * (uint32_t)sizeof(*s->pProfiles)); }
}

static void vfl_vk_unpack_VkVideoProfileListInfoKHR(VflVkReader *r, VkVideoProfileListInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pProfiles)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pProfiles)); s->pProfiles = _p; } else s->pProfiles = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceVideoFormatInfoKHR(VflVkWriter *w, const VkPhysicalDeviceVideoFormatInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoFormatInfoKHR(VflVkReader *r, VkPhysicalDeviceVideoFormatInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoFormatPropertiesKHR(VflVkWriter *w, const VkVideoFormatPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoFormatPropertiesKHR(VflVkReader *r, VkVideoFormatPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeQuantizationMapCapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeQuantizationMapCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeQuantizationMapCapabilitiesKHR(VflVkReader *r, VkVideoEncodeQuantizationMapCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264QuantizationMapCapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeH264QuantizationMapCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264QuantizationMapCapabilitiesKHR(VflVkReader *r, VkVideoEncodeH264QuantizationMapCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265QuantizationMapCapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeH265QuantizationMapCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265QuantizationMapCapabilitiesKHR(VflVkReader *r, VkVideoEncodeH265QuantizationMapCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeAV1QuantizationMapCapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeAV1QuantizationMapCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1QuantizationMapCapabilitiesKHR(VflVkReader *r, VkVideoEncodeAV1QuantizationMapCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoFormatQuantizationMapPropertiesKHR(VflVkWriter *w, const VkVideoFormatQuantizationMapPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoFormatQuantizationMapPropertiesKHR(VflVkReader *r, VkVideoFormatQuantizationMapPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoFormatH265QuantizationMapPropertiesKHR(VflVkWriter *w, const VkVideoFormatH265QuantizationMapPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoFormatH265QuantizationMapPropertiesKHR(VflVkReader *r, VkVideoFormatH265QuantizationMapPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoFormatAV1QuantizationMapPropertiesKHR(VflVkWriter *w, const VkVideoFormatAV1QuantizationMapPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoFormatAV1QuantizationMapPropertiesKHR(VflVkReader *r, VkVideoFormatAV1QuantizationMapPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoProfileInfoKHR(VflVkWriter *w, const VkVideoProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoProfileInfoKHR(VflVkReader *r, VkVideoProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoCapabilitiesKHR(VflVkWriter *w, const VkVideoCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoCapabilitiesKHR(VflVkReader *r, VkVideoCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoSessionMemoryRequirementsKHR(VflVkWriter *w, const VkVideoSessionMemoryRequirementsKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoSessionMemoryRequirementsKHR(VflVkReader *r, VkVideoSessionMemoryRequirementsKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindVideoSessionMemoryInfoKHR(VflVkWriter *w, const VkBindVideoSessionMemoryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindVideoSessionMemoryInfoKHR(VflVkReader *r, VkBindVideoSessionMemoryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoPictureResourceInfoKHR(VflVkWriter *w, const VkVideoPictureResourceInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoPictureResourceInfoKHR(VflVkReader *r, VkVideoPictureResourceInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoReferenceSlotInfoKHR(VflVkWriter *w, const VkVideoReferenceSlotInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoReferenceSlotInfoKHR(VflVkReader *r, VkVideoReferenceSlotInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeCapabilitiesKHR(VflVkWriter *w, const VkVideoDecodeCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeCapabilitiesKHR(VflVkReader *r, VkVideoDecodeCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeUsageInfoKHR(VflVkWriter *w, const VkVideoDecodeUsageInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeUsageInfoKHR(VflVkReader *r, VkVideoDecodeUsageInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeInfoKHR(VflVkWriter *w, const VkVideoDecodeInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->referenceSlotCount); vfl_vk_w_u32(w, _n); if (_n && s->pReferenceSlots) vfl_vk_w_bytes(w, s->pReferenceSlots, _n * (uint32_t)sizeof(*s->pReferenceSlots)); }
}

static void vfl_vk_unpack_VkVideoDecodeInfoKHR(VflVkReader *r, VkVideoDecodeInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pReferenceSlots)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pReferenceSlots)); s->pReferenceSlots = _p; } else s->pReferenceSlots = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceVideoMaintenance1FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVideoMaintenance1FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoMaintenance1FeaturesKHR(VflVkReader *r, VkPhysicalDeviceVideoMaintenance1FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoMaintenance2FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVideoMaintenance2FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoMaintenance2FeaturesKHR(VflVkReader *r, VkPhysicalDeviceVideoMaintenance2FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoInlineQueryInfoKHR(VflVkWriter *w, const VkVideoInlineQueryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoInlineQueryInfoKHR(VflVkReader *r, VkVideoInlineQueryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeH264ProfileInfoKHR(VflVkWriter *w, const VkVideoDecodeH264ProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeH264ProfileInfoKHR(VflVkReader *r, VkVideoDecodeH264ProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeH264CapabilitiesKHR(VflVkWriter *w, const VkVideoDecodeH264CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeH264CapabilitiesKHR(VflVkReader *r, VkVideoDecodeH264CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeH264SessionParametersAddInfoKHR(VflVkWriter *w, const VkVideoDecodeH264SessionParametersAddInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stdSPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdSPSs) vfl_vk_w_bytes(w, s->pStdSPSs, _n * (uint32_t)sizeof(*s->pStdSPSs)); }
    { uint32_t _n = (uint32_t)(s->stdPPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdPPSs) vfl_vk_w_bytes(w, s->pStdPPSs, _n * (uint32_t)sizeof(*s->pStdPPSs)); }
}

static void vfl_vk_unpack_VkVideoDecodeH264SessionParametersAddInfoKHR(VflVkReader *r, VkVideoDecodeH264SessionParametersAddInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdSPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdSPSs)); s->pStdSPSs = _p; } else s->pStdSPSs = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdPPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdPPSs)); s->pStdPPSs = _p; } else s->pStdPPSs = NULL; }
}
static void vfl_vk_pack_VkVideoDecodeH264SessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoDecodeH264SessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeH264SessionParametersCreateInfoKHR(VflVkReader *r, VkVideoDecodeH264SessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeH264InlineSessionParametersInfoKHR(VflVkWriter *w, const VkVideoDecodeH264InlineSessionParametersInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeH264InlineSessionParametersInfoKHR(VflVkReader *r, VkVideoDecodeH264InlineSessionParametersInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeH264PictureInfoKHR(VflVkWriter *w, const VkVideoDecodeH264PictureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->sliceCount); vfl_vk_w_u32(w, _n); if (_n && s->pSliceOffsets) vfl_vk_w_bytes(w, s->pSliceOffsets, _n * (uint32_t)sizeof(*s->pSliceOffsets)); }
}

static void vfl_vk_unpack_VkVideoDecodeH264PictureInfoKHR(VflVkReader *r, VkVideoDecodeH264PictureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSliceOffsets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSliceOffsets)); s->pSliceOffsets = _p; } else s->pSliceOffsets = NULL; }
}
static void vfl_vk_pack_VkVideoDecodeH264DpbSlotInfoKHR(VflVkWriter *w, const VkVideoDecodeH264DpbSlotInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeH264DpbSlotInfoKHR(VflVkReader *r, VkVideoDecodeH264DpbSlotInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeH265ProfileInfoKHR(VflVkWriter *w, const VkVideoDecodeH265ProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeH265ProfileInfoKHR(VflVkReader *r, VkVideoDecodeH265ProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeH265CapabilitiesKHR(VflVkWriter *w, const VkVideoDecodeH265CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeH265CapabilitiesKHR(VflVkReader *r, VkVideoDecodeH265CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeH265SessionParametersAddInfoKHR(VflVkWriter *w, const VkVideoDecodeH265SessionParametersAddInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stdVPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdVPSs) vfl_vk_w_bytes(w, s->pStdVPSs, _n * (uint32_t)sizeof(*s->pStdVPSs)); }
    { uint32_t _n = (uint32_t)(s->stdSPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdSPSs) vfl_vk_w_bytes(w, s->pStdSPSs, _n * (uint32_t)sizeof(*s->pStdSPSs)); }
    { uint32_t _n = (uint32_t)(s->stdPPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdPPSs) vfl_vk_w_bytes(w, s->pStdPPSs, _n * (uint32_t)sizeof(*s->pStdPPSs)); }
}

static void vfl_vk_unpack_VkVideoDecodeH265SessionParametersAddInfoKHR(VflVkReader *r, VkVideoDecodeH265SessionParametersAddInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdVPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdVPSs)); s->pStdVPSs = _p; } else s->pStdVPSs = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdSPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdSPSs)); s->pStdSPSs = _p; } else s->pStdSPSs = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdPPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdPPSs)); s->pStdPPSs = _p; } else s->pStdPPSs = NULL; }
}
static void vfl_vk_pack_VkVideoDecodeH265SessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoDecodeH265SessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeH265SessionParametersCreateInfoKHR(VflVkReader *r, VkVideoDecodeH265SessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeH265InlineSessionParametersInfoKHR(VflVkWriter *w, const VkVideoDecodeH265InlineSessionParametersInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeH265InlineSessionParametersInfoKHR(VflVkReader *r, VkVideoDecodeH265InlineSessionParametersInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeH265PictureInfoKHR(VflVkWriter *w, const VkVideoDecodeH265PictureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->sliceSegmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pSliceSegmentOffsets) vfl_vk_w_bytes(w, s->pSliceSegmentOffsets, _n * (uint32_t)sizeof(*s->pSliceSegmentOffsets)); }
}

static void vfl_vk_unpack_VkVideoDecodeH265PictureInfoKHR(VflVkReader *r, VkVideoDecodeH265PictureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSliceSegmentOffsets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSliceSegmentOffsets)); s->pSliceSegmentOffsets = _p; } else s->pSliceSegmentOffsets = NULL; }
}
static void vfl_vk_pack_VkVideoDecodeH265DpbSlotInfoKHR(VflVkWriter *w, const VkVideoDecodeH265DpbSlotInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeH265DpbSlotInfoKHR(VflVkReader *r, VkVideoDecodeH265DpbSlotInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceVideoDecodeVP9FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVideoDecodeVP9FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoDecodeVP9FeaturesKHR(VflVkReader *r, VkPhysicalDeviceVideoDecodeVP9FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeVP9ProfileInfoKHR(VflVkWriter *w, const VkVideoDecodeVP9ProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeVP9ProfileInfoKHR(VflVkReader *r, VkVideoDecodeVP9ProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeVP9CapabilitiesKHR(VflVkWriter *w, const VkVideoDecodeVP9CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeVP9CapabilitiesKHR(VflVkReader *r, VkVideoDecodeVP9CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeVP9PictureInfoKHR(VflVkWriter *w, const VkVideoDecodeVP9PictureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeVP9PictureInfoKHR(VflVkReader *r, VkVideoDecodeVP9PictureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeAV1ProfileInfoKHR(VflVkWriter *w, const VkVideoDecodeAV1ProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeAV1ProfileInfoKHR(VflVkReader *r, VkVideoDecodeAV1ProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeAV1CapabilitiesKHR(VflVkWriter *w, const VkVideoDecodeAV1CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoDecodeAV1CapabilitiesKHR(VflVkReader *r, VkVideoDecodeAV1CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoDecodeAV1SessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoDecodeAV1SessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeAV1SessionParametersCreateInfoKHR(VflVkReader *r, VkVideoDecodeAV1SessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeAV1InlineSessionParametersInfoKHR(VflVkWriter *w, const VkVideoDecodeAV1InlineSessionParametersInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeAV1InlineSessionParametersInfoKHR(VflVkReader *r, VkVideoDecodeAV1InlineSessionParametersInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoDecodeAV1PictureInfoKHR(VflVkWriter *w, const VkVideoDecodeAV1PictureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->tileCount); vfl_vk_w_u32(w, _n); if (_n && s->pTileOffsets) vfl_vk_w_bytes(w, s->pTileOffsets, _n * (uint32_t)sizeof(*s->pTileOffsets)); }
    { uint32_t _n = (uint32_t)(s->tileCount); vfl_vk_w_u32(w, _n); if (_n && s->pTileSizes) vfl_vk_w_bytes(w, s->pTileSizes, _n * (uint32_t)sizeof(*s->pTileSizes)); }
}

static void vfl_vk_unpack_VkVideoDecodeAV1PictureInfoKHR(VflVkReader *r, VkVideoDecodeAV1PictureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTileOffsets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTileOffsets)); s->pTileOffsets = _p; } else s->pTileOffsets = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTileSizes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTileSizes)); s->pTileSizes = _p; } else s->pTileSizes = NULL; }
}
static void vfl_vk_pack_VkVideoDecodeAV1DpbSlotInfoKHR(VflVkWriter *w, const VkVideoDecodeAV1DpbSlotInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoDecodeAV1DpbSlotInfoKHR(VflVkReader *r, VkVideoDecodeAV1DpbSlotInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoSessionCreateInfoKHR(VflVkWriter *w, const VkVideoSessionCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoSessionCreateInfoKHR(VflVkReader *r, VkVideoSessionCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoSessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoSessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoSessionParametersCreateInfoKHR(VflVkReader *r, VkVideoSessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoSessionParametersUpdateInfoKHR(VflVkWriter *w, const VkVideoSessionParametersUpdateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoSessionParametersUpdateInfoKHR(VflVkReader *r, VkVideoSessionParametersUpdateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeSessionParametersGetInfoKHR(VflVkWriter *w, const VkVideoEncodeSessionParametersGetInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeSessionParametersGetInfoKHR(VflVkReader *r, VkVideoEncodeSessionParametersGetInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeSessionParametersFeedbackInfoKHR(VflVkWriter *w, const VkVideoEncodeSessionParametersFeedbackInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeSessionParametersFeedbackInfoKHR(VflVkReader *r, VkVideoEncodeSessionParametersFeedbackInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoBeginCodingInfoKHR(VflVkWriter *w, const VkVideoBeginCodingInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->referenceSlotCount); vfl_vk_w_u32(w, _n); if (_n && s->pReferenceSlots) vfl_vk_w_bytes(w, s->pReferenceSlots, _n * (uint32_t)sizeof(*s->pReferenceSlots)); }
}

static void vfl_vk_unpack_VkVideoBeginCodingInfoKHR(VflVkReader *r, VkVideoBeginCodingInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pReferenceSlots)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pReferenceSlots)); s->pReferenceSlots = _p; } else s->pReferenceSlots = NULL; }
}
static void vfl_vk_pack_VkVideoEndCodingInfoKHR(VflVkWriter *w, const VkVideoEndCodingInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEndCodingInfoKHR(VflVkReader *r, VkVideoEndCodingInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoCodingControlInfoKHR(VflVkWriter *w, const VkVideoCodingControlInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoCodingControlInfoKHR(VflVkReader *r, VkVideoCodingControlInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeUsageInfoKHR(VflVkWriter *w, const VkVideoEncodeUsageInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeUsageInfoKHR(VflVkReader *r, VkVideoEncodeUsageInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeInfoKHR(VflVkWriter *w, const VkVideoEncodeInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->referenceSlotCount); vfl_vk_w_u32(w, _n); if (_n && s->pReferenceSlots) vfl_vk_w_bytes(w, s->pReferenceSlots, _n * (uint32_t)sizeof(*s->pReferenceSlots)); }
}

static void vfl_vk_unpack_VkVideoEncodeInfoKHR(VflVkReader *r, VkVideoEncodeInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pReferenceSlots)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pReferenceSlots)); s->pReferenceSlots = _p; } else s->pReferenceSlots = NULL; }
}
static void vfl_vk_pack_VkVideoEncodeQuantizationMapInfoKHR(VflVkWriter *w, const VkVideoEncodeQuantizationMapInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeQuantizationMapInfoKHR(VflVkReader *r, VkVideoEncodeQuantizationMapInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR(VflVkReader *r, VkVideoEncodeQuantizationMapSessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR(VflVkReader *r, VkPhysicalDeviceVideoEncodeQuantizationMapFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeRateLimitedQuantizationMapFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeRateLimitedQuantizationMapFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeRateLimitedQuantizationMapFeaturesNV(VflVkReader *r, VkPhysicalDeviceVideoEncodeRateLimitedQuantizationMapFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeRateLimitedQuantizationMapCapabilitiesNV(VflVkWriter *w, const VkVideoEncodeRateLimitedQuantizationMapCapabilitiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeRateLimitedQuantizationMapCapabilitiesNV(VflVkReader *r, VkVideoEncodeRateLimitedQuantizationMapCapabilitiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeRateLimitedQuantizationMapInfoNV(VflVkWriter *w, const VkVideoEncodeRateLimitedQuantizationMapInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeRateLimitedQuantizationMapInfoNV(VflVkReader *r, VkVideoEncodeRateLimitedQuantizationMapInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueryPoolVideoEncodeFeedbackCreateInfoKHR(VflVkWriter *w, const VkQueryPoolVideoEncodeFeedbackCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueryPoolVideoEncodeFeedbackCreateInfoKHR(VflVkReader *r, VkQueryPoolVideoEncodeFeedbackCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeQualityLevelInfoKHR(VflVkWriter *w, const VkVideoEncodeQualityLevelInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeQualityLevelInfoKHR(VflVkReader *r, VkVideoEncodeQualityLevelInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR(VflVkReader *r, VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeQualityLevelPropertiesKHR(VflVkWriter *w, const VkVideoEncodeQualityLevelPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeQualityLevelPropertiesKHR(VflVkReader *r, VkVideoEncodeQualityLevelPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeRateControlInfoKHR(VflVkWriter *w, const VkVideoEncodeRateControlInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->layerCount); vfl_vk_w_u32(w, _n); if (_n && s->pLayers) vfl_vk_w_bytes(w, s->pLayers, _n * (uint32_t)sizeof(*s->pLayers)); }
}

static void vfl_vk_unpack_VkVideoEncodeRateControlInfoKHR(VflVkReader *r, VkVideoEncodeRateControlInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pLayers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pLayers)); s->pLayers = _p; } else s->pLayers = NULL; }
}
static void vfl_vk_pack_VkVideoEncodeRateControlLayerInfoKHR(VflVkWriter *w, const VkVideoEncodeRateControlLayerInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeRateControlLayerInfoKHR(VflVkReader *r, VkVideoEncodeRateControlLayerInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeCapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeCapabilitiesKHR(VflVkReader *r, VkVideoEncodeCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR(VflVkReader *r, VkPhysicalDeviceVideoEncodeFeedback2FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeFeedback2CapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeFeedback2CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeFeedback2CapabilitiesKHR(VflVkReader *r, VkVideoEncodeFeedback2CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR(VflVkWriter *w, const VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR(VflVkReader *r, VkQueryPoolVideoEncodePerPartitionFeedbackCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264CapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeH264CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264CapabilitiesKHR(VflVkReader *r, VkVideoEncodeH264CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264QualityLevelPropertiesKHR(VflVkWriter *w, const VkVideoEncodeH264QualityLevelPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264QualityLevelPropertiesKHR(VflVkReader *r, VkVideoEncodeH264QualityLevelPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264SessionCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeH264SessionCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264SessionCreateInfoKHR(VflVkReader *r, VkVideoEncodeH264SessionCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264SessionParametersAddInfoKHR(VflVkWriter *w, const VkVideoEncodeH264SessionParametersAddInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stdSPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdSPSs) vfl_vk_w_bytes(w, s->pStdSPSs, _n * (uint32_t)sizeof(*s->pStdSPSs)); }
    { uint32_t _n = (uint32_t)(s->stdPPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdPPSs) vfl_vk_w_bytes(w, s->pStdPPSs, _n * (uint32_t)sizeof(*s->pStdPPSs)); }
}

static void vfl_vk_unpack_VkVideoEncodeH264SessionParametersAddInfoKHR(VflVkReader *r, VkVideoEncodeH264SessionParametersAddInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdSPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdSPSs)); s->pStdSPSs = _p; } else s->pStdSPSs = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdPPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdPPSs)); s->pStdPPSs = _p; } else s->pStdPPSs = NULL; }
}
static void vfl_vk_pack_VkVideoEncodeH264SessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeH264SessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH264SessionParametersCreateInfoKHR(VflVkReader *r, VkVideoEncodeH264SessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeH264SessionParametersGetInfoKHR(VflVkWriter *w, const VkVideoEncodeH264SessionParametersGetInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264SessionParametersGetInfoKHR(VflVkReader *r, VkVideoEncodeH264SessionParametersGetInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264SessionParametersFeedbackInfoKHR(VflVkWriter *w, const VkVideoEncodeH264SessionParametersFeedbackInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264SessionParametersFeedbackInfoKHR(VflVkReader *r, VkVideoEncodeH264SessionParametersFeedbackInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264DpbSlotInfoKHR(VflVkWriter *w, const VkVideoEncodeH264DpbSlotInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH264DpbSlotInfoKHR(VflVkReader *r, VkVideoEncodeH264DpbSlotInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeH264PictureInfoKHR(VflVkWriter *w, const VkVideoEncodeH264PictureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->naluSliceEntryCount); vfl_vk_w_u32(w, _n); if (_n && s->pNaluSliceEntries) vfl_vk_w_bytes(w, s->pNaluSliceEntries, _n * (uint32_t)sizeof(*s->pNaluSliceEntries)); }
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH264PictureInfoKHR(VflVkReader *r, VkVideoEncodeH264PictureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pNaluSliceEntries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pNaluSliceEntries)); s->pNaluSliceEntries = _p; } else s->pNaluSliceEntries = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeH264ProfileInfoKHR(VflVkWriter *w, const VkVideoEncodeH264ProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264ProfileInfoKHR(VflVkReader *r, VkVideoEncodeH264ProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264NaluSliceInfoKHR(VflVkWriter *w, const VkVideoEncodeH264NaluSliceInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH264NaluSliceInfoKHR(VflVkReader *r, VkVideoEncodeH264NaluSliceInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeH264RateControlInfoKHR(VflVkWriter *w, const VkVideoEncodeH264RateControlInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264RateControlInfoKHR(VflVkReader *r, VkVideoEncodeH264RateControlInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264QpKHR(VflVkWriter *w, const VkVideoEncodeH264QpKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVideoEncodeH264QpKHR(VflVkReader *r, VkVideoEncodeH264QpKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVideoEncodeH264FrameSizeKHR(VflVkWriter *w, const VkVideoEncodeH264FrameSizeKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVideoEncodeH264FrameSizeKHR(VflVkReader *r, VkVideoEncodeH264FrameSizeKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVideoEncodeH264GopRemainingFrameInfoKHR(VflVkWriter *w, const VkVideoEncodeH264GopRemainingFrameInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264GopRemainingFrameInfoKHR(VflVkReader *r, VkVideoEncodeH264GopRemainingFrameInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH264RateControlLayerInfoKHR(VflVkWriter *w, const VkVideoEncodeH264RateControlLayerInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH264RateControlLayerInfoKHR(VflVkReader *r, VkVideoEncodeH264RateControlLayerInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265CapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeH265CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265CapabilitiesKHR(VflVkReader *r, VkVideoEncodeH265CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265QualityLevelPropertiesKHR(VflVkWriter *w, const VkVideoEncodeH265QualityLevelPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265QualityLevelPropertiesKHR(VflVkReader *r, VkVideoEncodeH265QualityLevelPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265SessionCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeH265SessionCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265SessionCreateInfoKHR(VflVkReader *r, VkVideoEncodeH265SessionCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265SessionParametersAddInfoKHR(VflVkWriter *w, const VkVideoEncodeH265SessionParametersAddInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stdVPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdVPSs) vfl_vk_w_bytes(w, s->pStdVPSs, _n * (uint32_t)sizeof(*s->pStdVPSs)); }
    { uint32_t _n = (uint32_t)(s->stdSPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdSPSs) vfl_vk_w_bytes(w, s->pStdSPSs, _n * (uint32_t)sizeof(*s->pStdSPSs)); }
    { uint32_t _n = (uint32_t)(s->stdPPSCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdPPSs) vfl_vk_w_bytes(w, s->pStdPPSs, _n * (uint32_t)sizeof(*s->pStdPPSs)); }
}

static void vfl_vk_unpack_VkVideoEncodeH265SessionParametersAddInfoKHR(VflVkReader *r, VkVideoEncodeH265SessionParametersAddInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdVPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdVPSs)); s->pStdVPSs = _p; } else s->pStdVPSs = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdSPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdSPSs)); s->pStdSPSs = _p; } else s->pStdSPSs = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdPPSs)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdPPSs)); s->pStdPPSs = _p; } else s->pStdPPSs = NULL; }
}
static void vfl_vk_pack_VkVideoEncodeH265SessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeH265SessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH265SessionParametersCreateInfoKHR(VflVkReader *r, VkVideoEncodeH265SessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeH265SessionParametersGetInfoKHR(VflVkWriter *w, const VkVideoEncodeH265SessionParametersGetInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265SessionParametersGetInfoKHR(VflVkReader *r, VkVideoEncodeH265SessionParametersGetInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265SessionParametersFeedbackInfoKHR(VflVkWriter *w, const VkVideoEncodeH265SessionParametersFeedbackInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265SessionParametersFeedbackInfoKHR(VflVkReader *r, VkVideoEncodeH265SessionParametersFeedbackInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265PictureInfoKHR(VflVkWriter *w, const VkVideoEncodeH265PictureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->naluSliceSegmentEntryCount); vfl_vk_w_u32(w, _n); if (_n && s->pNaluSliceSegmentEntries) vfl_vk_w_bytes(w, s->pNaluSliceSegmentEntries, _n * (uint32_t)sizeof(*s->pNaluSliceSegmentEntries)); }
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH265PictureInfoKHR(VflVkReader *r, VkVideoEncodeH265PictureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pNaluSliceSegmentEntries)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pNaluSliceSegmentEntries)); s->pNaluSliceSegmentEntries = _p; } else s->pNaluSliceSegmentEntries = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeH265NaluSliceSegmentInfoKHR(VflVkWriter *w, const VkVideoEncodeH265NaluSliceSegmentInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH265NaluSliceSegmentInfoKHR(VflVkReader *r, VkVideoEncodeH265NaluSliceSegmentInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeH265RateControlInfoKHR(VflVkWriter *w, const VkVideoEncodeH265RateControlInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265RateControlInfoKHR(VflVkReader *r, VkVideoEncodeH265RateControlInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265QpKHR(VflVkWriter *w, const VkVideoEncodeH265QpKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVideoEncodeH265QpKHR(VflVkReader *r, VkVideoEncodeH265QpKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVideoEncodeH265FrameSizeKHR(VflVkWriter *w, const VkVideoEncodeH265FrameSizeKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVideoEncodeH265FrameSizeKHR(VflVkReader *r, VkVideoEncodeH265FrameSizeKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVideoEncodeH265GopRemainingFrameInfoKHR(VflVkWriter *w, const VkVideoEncodeH265GopRemainingFrameInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265GopRemainingFrameInfoKHR(VflVkReader *r, VkVideoEncodeH265GopRemainingFrameInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265RateControlLayerInfoKHR(VflVkWriter *w, const VkVideoEncodeH265RateControlLayerInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265RateControlLayerInfoKHR(VflVkReader *r, VkVideoEncodeH265RateControlLayerInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265ProfileInfoKHR(VflVkWriter *w, const VkVideoEncodeH265ProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeH265ProfileInfoKHR(VflVkReader *r, VkVideoEncodeH265ProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeH265DpbSlotInfoKHR(VflVkWriter *w, const VkVideoEncodeH265DpbSlotInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeH265DpbSlotInfoKHR(VflVkReader *r, VkVideoEncodeH265DpbSlotInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeAV1CapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeAV1CapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1CapabilitiesKHR(VflVkReader *r, VkVideoEncodeAV1CapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeAV1QualityLevelPropertiesKHR(VflVkWriter *w, const VkVideoEncodeAV1QualityLevelPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1QualityLevelPropertiesKHR(VflVkReader *r, VkVideoEncodeAV1QualityLevelPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeAV1FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeAV1FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeAV1FeaturesKHR(VflVkReader *r, VkPhysicalDeviceVideoEncodeAV1FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeAV1SessionCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1SessionCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1SessionCreateInfoKHR(VflVkReader *r, VkVideoEncodeAV1SessionCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeAV1SessionParametersCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1SessionParametersCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->stdOperatingPointCount); vfl_vk_w_u32(w, _n); if (_n && s->pStdOperatingPoints) vfl_vk_w_bytes(w, s->pStdOperatingPoints, _n * (uint32_t)sizeof(*s->pStdOperatingPoints)); }
}

static void vfl_vk_unpack_VkVideoEncodeAV1SessionParametersCreateInfoKHR(VflVkReader *r, VkVideoEncodeAV1SessionParametersCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStdOperatingPoints)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStdOperatingPoints)); s->pStdOperatingPoints = _p; } else s->pStdOperatingPoints = NULL; }
}
static void vfl_vk_pack_VkVideoEncodeAV1DpbSlotInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1DpbSlotInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeAV1DpbSlotInfoKHR(VflVkReader *r, VkVideoEncodeAV1DpbSlotInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeAV1PictureInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1PictureInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkVideoEncodeAV1PictureInfoKHR(VflVkReader *r, VkVideoEncodeAV1PictureInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkVideoEncodeAV1ProfileInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1ProfileInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1ProfileInfoKHR(VflVkReader *r, VkVideoEncodeAV1ProfileInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeAV1RateControlInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1RateControlInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1RateControlInfoKHR(VflVkReader *r, VkVideoEncodeAV1RateControlInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeAV1QIndexKHR(VflVkWriter *w, const VkVideoEncodeAV1QIndexKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVideoEncodeAV1QIndexKHR(VflVkReader *r, VkVideoEncodeAV1QIndexKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVideoEncodeAV1FrameSizeKHR(VflVkWriter *w, const VkVideoEncodeAV1FrameSizeKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkVideoEncodeAV1FrameSizeKHR(VflVkReader *r, VkVideoEncodeAV1FrameSizeKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkVideoEncodeAV1GopRemainingFrameInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1GopRemainingFrameInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1GopRemainingFrameInfoKHR(VflVkReader *r, VkVideoEncodeAV1GopRemainingFrameInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeAV1RateControlLayerInfoKHR(VflVkWriter *w, const VkVideoEncodeAV1RateControlLayerInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeAV1RateControlLayerInfoKHR(VflVkReader *r, VkVideoEncodeAV1RateControlLayerInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceInheritedViewportScissorFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceInheritedViewportScissorFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceInheritedViewportScissorFeaturesNV(VflVkReader *r, VkPhysicalDeviceInheritedViewportScissorFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferInheritanceViewportScissorInfoNV(VflVkWriter *w, const VkCommandBufferInheritanceViewportScissorInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkCommandBufferInheritanceViewportScissorInfoNV(VflVkReader *r, VkCommandBufferInheritanceViewportScissorInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT(VflVkReader *r, VkPhysicalDeviceYcbcr2Plane444FormatsFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceProvokingVertexFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceProvokingVertexFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceProvokingVertexFeaturesEXT(VflVkReader *r, VkPhysicalDeviceProvokingVertexFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceProvokingVertexPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceProvokingVertexPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceProvokingVertexPropertiesEXT(VflVkReader *r, VkPhysicalDeviceProvokingVertexPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineRasterizationProvokingVertexStateCreateInfoEXT(VflVkWriter *w, const VkPipelineRasterizationProvokingVertexStateCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRasterizationProvokingVertexStateCreateInfoEXT(VflVkReader *r, VkPipelineRasterizationProvokingVertexStateCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeIntraRefreshCapabilitiesKHR(VflVkWriter *w, const VkVideoEncodeIntraRefreshCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeIntraRefreshCapabilitiesKHR(VflVkReader *r, VkVideoEncodeIntraRefreshCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeSessionIntraRefreshCreateInfoKHR(VflVkWriter *w, const VkVideoEncodeSessionIntraRefreshCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeSessionIntraRefreshCreateInfoKHR(VflVkReader *r, VkVideoEncodeSessionIntraRefreshCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeIntraRefreshInfoKHR(VflVkWriter *w, const VkVideoEncodeIntraRefreshInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeIntraRefreshInfoKHR(VflVkReader *r, VkVideoEncodeIntraRefreshInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoReferenceIntraRefreshInfoKHR(VflVkWriter *w, const VkVideoReferenceIntraRefreshInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoReferenceIntraRefreshInfoKHR(VflVkReader *r, VkVideoReferenceIntraRefreshInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR(VflVkReader *r, VkPhysicalDeviceVideoEncodeIntraRefreshFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeDownsampledPicturesFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeDownsampledPicturesFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeDownsampledPicturesFeaturesNV(VflVkReader *r, VkPhysicalDeviceVideoEncodeDownsampledPicturesFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeDownsampledPicturesCapabilitiesNV(VflVkWriter *w, const VkVideoEncodeDownsampledPicturesCapabilitiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeDownsampledPicturesCapabilitiesNV(VflVkReader *r, VkVideoEncodeDownsampledPicturesCapabilitiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeQualityLevelDownsampledPicturesPropertiesNV(VflVkWriter *w, const VkVideoEncodeQualityLevelDownsampledPicturesPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeQualityLevelDownsampledPicturesPropertiesNV(VflVkReader *r, VkVideoEncodeQualityLevelDownsampledPicturesPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeDownsampledPicturesInfoNV(VflVkWriter *w, const VkVideoEncodeDownsampledPicturesInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->downsampledInputPictureCount); vfl_vk_w_u32(w, _n); if (_n && s->pDownsampledInputPictures) vfl_vk_w_bytes(w, s->pDownsampledInputPictures, _n * (uint32_t)sizeof(*s->pDownsampledInputPictures)); }
}

static void vfl_vk_unpack_VkVideoEncodeDownsampledPicturesInfoNV(VflVkReader *r, VkVideoEncodeDownsampledPicturesInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDownsampledInputPictures)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDownsampledInputPictures)); s->pDownsampledInputPictures = _p; } else s->pDownsampledInputPictures = NULL; }
}
static void vfl_vk_pack_VkVideoEncodeDownsampledPicturesSessionCreateInfoNV(VflVkWriter *w, const VkVideoEncodeDownsampledPicturesSessionCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeDownsampledPicturesSessionCreateInfoNV(VflVkReader *r, VkVideoEncodeDownsampledPicturesSessionCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeDownsampledPictureImageCreateInfoNV(VflVkWriter *w, const VkVideoEncodeDownsampledPictureImageCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeDownsampledPictureImageCreateInfoNV(VflVkReader *r, VkVideoEncodeDownsampledPictureImageCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCuModuleCreateInfoNVX(VflVkWriter *w, const VkCuModuleCreateInfoNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dataSize); vfl_vk_w_u32(w, _n); if (_n && s->pData) vfl_vk_w_bytes(w, s->pData, _n * (uint32_t)sizeof(*s->pData)); }
}

static void vfl_vk_unpack_VkCuModuleCreateInfoNVX(VflVkReader *r, VkCuModuleCreateInfoNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pData)); s->pData = _p; } else s->pData = NULL; }
}
static void vfl_vk_pack_VkCuModuleTexturingModeCreateInfoNVX(VflVkWriter *w, const VkCuModuleTexturingModeCreateInfoNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCuModuleTexturingModeCreateInfoNVX(VflVkReader *r, VkCuModuleTexturingModeCreateInfoNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCuFunctionCreateInfoNVX(VflVkWriter *w, const VkCuFunctionCreateInfoNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pName ? (uint32_t)strlen((const char*)s->pName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pName, _n); }
}

static void vfl_vk_unpack_VkCuFunctionCreateInfoNVX(VflVkReader *r, VkCuFunctionCreateInfoNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pName = _p; } else s->pName = NULL; }
}
static void vfl_vk_pack_VkCuLaunchInfoNVX(VflVkWriter *w, const VkCuLaunchInfoNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->paramCount); vfl_vk_w_u32(w, _n); if (_n && s->pParams) vfl_vk_w_bytes(w, s->pParams, _n * (uint32_t)sizeof(*s->pParams)); }
    { uint32_t _n = (uint32_t)(s->extraCount); vfl_vk_w_u32(w, _n); if (_n && s->pExtras) vfl_vk_w_bytes(w, s->pExtras, _n * (uint32_t)sizeof(*s->pExtras)); }
}

static void vfl_vk_unpack_VkCuLaunchInfoNVX(VflVkReader *r, VkCuLaunchInfoNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pParams)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pParams)); s->pParams = _p; } else s->pParams = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pExtras)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pExtras)); s->pExtras = _p; } else s->pExtras = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorBufferFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDescriptorBufferFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorBufferFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDescriptorBufferFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorBufferPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceDescriptorBufferPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorBufferPropertiesEXT(VflVkReader *r, VkPhysicalDeviceDescriptorBufferPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT(VflVkReader *r, VkPhysicalDeviceDescriptorBufferDensityMapPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorAddressInfoEXT(VflVkWriter *w, const VkDescriptorAddressInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorAddressInfoEXT(VflVkReader *r, VkDescriptorAddressInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorBufferBindingInfoEXT(VflVkWriter *w, const VkDescriptorBufferBindingInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorBufferBindingInfoEXT(VflVkReader *r, VkDescriptorBufferBindingInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorBufferBindingPushDescriptorBufferHandleEXT(VflVkWriter *w, const VkDescriptorBufferBindingPushDescriptorBufferHandleEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorBufferBindingPushDescriptorBufferHandleEXT(VflVkReader *r, VkDescriptorBufferBindingPushDescriptorBufferHandleEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorGetInfoEXT(VflVkWriter *w, const VkDescriptorGetInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorGetInfoEXT(VflVkReader *r, VkDescriptorGetInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferCaptureDescriptorDataInfoEXT(VflVkWriter *w, const VkBufferCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferCaptureDescriptorDataInfoEXT(VflVkReader *r, VkBufferCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageCaptureDescriptorDataInfoEXT(VflVkWriter *w, const VkImageCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageCaptureDescriptorDataInfoEXT(VflVkReader *r, VkImageCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageViewCaptureDescriptorDataInfoEXT(VflVkWriter *w, const VkImageViewCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewCaptureDescriptorDataInfoEXT(VflVkReader *r, VkImageViewCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerCaptureDescriptorDataInfoEXT(VflVkWriter *w, const VkSamplerCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerCaptureDescriptorDataInfoEXT(VflVkReader *r, VkSamplerCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureCaptureDescriptorDataInfoEXT(VflVkWriter *w, const VkAccelerationStructureCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureCaptureDescriptorDataInfoEXT(VflVkReader *r, VkAccelerationStructureCaptureDescriptorDataInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkOpaqueCaptureDescriptorDataCreateInfoEXT(VflVkWriter *w, const VkOpaqueCaptureDescriptorDataCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkOpaqueCaptureDescriptorDataCreateInfoEXT(VflVkReader *r, VkOpaqueCaptureDescriptorDataCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceShaderIntegerDotProductFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderIntegerDotProductFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderIntegerDotProductFeatures(VflVkReader *r, VkPhysicalDeviceShaderIntegerDotProductFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderIntegerDotProductFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderIntegerDotProductFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderIntegerDotProductFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderIntegerDotProductFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderIntegerDotProductProperties(VflVkWriter *w, const VkPhysicalDeviceShaderIntegerDotProductProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderIntegerDotProductProperties(VflVkReader *r, VkPhysicalDeviceShaderIntegerDotProductProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderIntegerDotProductPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderIntegerDotProductPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderIntegerDotProductPropertiesKHR(VflVkReader *r, VkPhysicalDeviceShaderIntegerDotProductPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDrmPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceDrmPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDrmPropertiesEXT(VflVkReader *r, VkPhysicalDeviceDrmPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR(VflVkReader *r, VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR(VflVkReader *r, VkPhysicalDeviceFragmentShaderBarycentricPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderFmaFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderFmaFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderFmaFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderFmaFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingMotionBlurFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceRayTracingMotionBlurFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingMotionBlurFeaturesNV(VflVkReader *r, VkPhysicalDeviceRayTracingMotionBlurFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingValidationFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceRayTracingValidationFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingValidationFeaturesNV(VflVkReader *r, VkPhysicalDeviceRayTracingValidationFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV(VflVkReader *r, VkPhysicalDeviceRayTracingLinearSweptSpheresFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureGeometryMotionTrianglesDataNV(VflVkWriter *w, const VkAccelerationStructureGeometryMotionTrianglesDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureGeometryMotionTrianglesDataNV(VflVkReader *r, VkAccelerationStructureGeometryMotionTrianglesDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureMotionInfoNV(VflVkWriter *w, const VkAccelerationStructureMotionInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureMotionInfoNV(VflVkReader *r, VkAccelerationStructureMotionInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSRTDataNV(VflVkWriter *w, const VkSRTDataNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSRTDataNV(VflVkReader *r, VkSRTDataNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAccelerationStructureSRTMotionInstanceNV(VflVkWriter *w, const VkAccelerationStructureSRTMotionInstanceNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAccelerationStructureSRTMotionInstanceNV(VflVkReader *r, VkAccelerationStructureSRTMotionInstanceNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAccelerationStructureMatrixMotionInstanceNV(VflVkWriter *w, const VkAccelerationStructureMatrixMotionInstanceNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAccelerationStructureMatrixMotionInstanceNV(VflVkReader *r, VkAccelerationStructureMatrixMotionInstanceNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAccelerationStructureMotionInstanceNV(VflVkWriter *w, const VkAccelerationStructureMotionInstanceNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAccelerationStructureMotionInstanceNV(VflVkReader *r, VkAccelerationStructureMotionInstanceNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryGetRemoteAddressInfoNV(VflVkWriter *w, const VkMemoryGetRemoteAddressInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryGetRemoteAddressInfoNV(VflVkReader *r, VkMemoryGetRemoteAddressInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT(VflVkReader *r, VkPhysicalDeviceRGBA10X6FormatsFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFormatProperties3(VflVkWriter *w, const VkFormatProperties3 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkFormatProperties3(VflVkReader *r, VkFormatProperties3 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFormatProperties3KHR(VflVkWriter *w, const VkFormatProperties3KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkFormatProperties3KHR(VflVkReader *r, VkFormatProperties3KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkFormatProperties4KHR(VflVkWriter *w, const VkFormatProperties4KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkFormatProperties4KHR(VflVkReader *r, VkFormatProperties4KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrmFormatModifierPropertiesList2EXT(VflVkWriter *w, const VkDrmFormatModifierPropertiesList2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->drmFormatModifierCount); vfl_vk_w_u32(w, _n); if (_n && s->pDrmFormatModifierProperties) vfl_vk_w_bytes(w, s->pDrmFormatModifierProperties, _n * (uint32_t)sizeof(*s->pDrmFormatModifierProperties)); }
}

static void vfl_vk_unpack_VkDrmFormatModifierPropertiesList2EXT(VflVkReader *r, VkDrmFormatModifierPropertiesList2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDrmFormatModifierProperties)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDrmFormatModifierProperties)); s->pDrmFormatModifierProperties = _p; } else s->pDrmFormatModifierProperties = NULL; }
}
static void vfl_vk_pack_VkDrmFormatModifierProperties2EXT(VflVkWriter *w, const VkDrmFormatModifierProperties2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDrmFormatModifierProperties2EXT(VflVkReader *r, VkDrmFormatModifierProperties2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineRenderingCreateInfo(VflVkWriter *w, const VkPipelineRenderingCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachmentFormats) vfl_vk_w_bytes(w, s->pColorAttachmentFormats, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); }
}

static void vfl_vk_unpack_VkPipelineRenderingCreateInfo(VflVkReader *r, VkPipelineRenderingCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachmentFormats)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); s->pColorAttachmentFormats = _p; } else s->pColorAttachmentFormats = NULL; }
}
static void vfl_vk_pack_VkPipelineRenderingCreateInfoKHR(VflVkWriter *w, const VkPipelineRenderingCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineRenderingCreateInfoKHR(VflVkReader *r, VkPipelineRenderingCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderingInfoKHR(VflVkWriter *w, const VkRenderingInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderingInfoKHR(VflVkReader *r, VkRenderingInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderingEndInfoKHR(VflVkWriter *w, const VkRenderingEndInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderingEndInfoKHR(VflVkReader *r, VkRenderingEndInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderingEndInfoEXT(VflVkWriter *w, const VkRenderingEndInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderingEndInfoEXT(VflVkReader *r, VkRenderingEndInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderingAttachmentInfoKHR(VflVkWriter *w, const VkRenderingAttachmentInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderingAttachmentInfoKHR(VflVkReader *r, VkRenderingAttachmentInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderingFragmentShadingRateAttachmentInfoKHR(VflVkWriter *w, const VkRenderingFragmentShadingRateAttachmentInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderingFragmentShadingRateAttachmentInfoKHR(VflVkReader *r, VkRenderingFragmentShadingRateAttachmentInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderingFragmentDensityMapAttachmentInfoEXT(VflVkWriter *w, const VkRenderingFragmentDensityMapAttachmentInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderingFragmentDensityMapAttachmentInfoEXT(VflVkReader *r, VkRenderingFragmentDensityMapAttachmentInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDynamicRenderingFeatures(VflVkWriter *w, const VkPhysicalDeviceDynamicRenderingFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDynamicRenderingFeatures(VflVkReader *r, VkPhysicalDeviceDynamicRenderingFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDynamicRenderingFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceDynamicRenderingFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDynamicRenderingFeaturesKHR(VflVkReader *r, VkPhysicalDeviceDynamicRenderingFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkCommandBufferInheritanceRenderingInfo(VflVkWriter *w, const VkCommandBufferInheritanceRenderingInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachmentFormats) vfl_vk_w_bytes(w, s->pColorAttachmentFormats, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); }
}

static void vfl_vk_unpack_VkCommandBufferInheritanceRenderingInfo(VflVkReader *r, VkCommandBufferInheritanceRenderingInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachmentFormats)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachmentFormats)); s->pColorAttachmentFormats = _p; } else s->pColorAttachmentFormats = NULL; }
}
static void vfl_vk_pack_VkCommandBufferInheritanceRenderingInfoKHR(VflVkWriter *w, const VkCommandBufferInheritanceRenderingInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCommandBufferInheritanceRenderingInfoKHR(VflVkReader *r, VkCommandBufferInheritanceRenderingInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentSampleCountInfoAMD(VflVkWriter *w, const VkAttachmentSampleCountInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachmentSamples) vfl_vk_w_bytes(w, s->pColorAttachmentSamples, _n * (uint32_t)sizeof(*s->pColorAttachmentSamples)); }
}

static void vfl_vk_unpack_VkAttachmentSampleCountInfoAMD(VflVkReader *r, VkAttachmentSampleCountInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachmentSamples)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachmentSamples)); s->pColorAttachmentSamples = _p; } else s->pColorAttachmentSamples = NULL; }
}
static void vfl_vk_pack_VkAttachmentSampleCountInfoNV(VflVkWriter *w, const VkAttachmentSampleCountInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkAttachmentSampleCountInfoNV(VflVkReader *r, VkAttachmentSampleCountInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMultiviewPerViewAttributesInfoNVX(VflVkWriter *w, const VkMultiviewPerViewAttributesInfoNVX *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMultiviewPerViewAttributesInfoNVX(VflVkReader *r, VkMultiviewPerViewAttributesInfoNVX *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageViewMinLodFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceImageViewMinLodFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageViewMinLodFeaturesEXT(VflVkReader *r, VkPhysicalDeviceImageViewMinLodFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageViewMinLodCreateInfoEXT(VflVkWriter *w, const VkImageViewMinLodCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewMinLodCreateInfoEXT(VflVkReader *r, VkImageViewMinLodCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT(VflVkReader *r, VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesARM(VflVkReader *r, VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceLinearColorAttachmentFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceLinearColorAttachmentFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLinearColorAttachmentFeaturesNV(VflVkReader *r, VkPhysicalDeviceLinearColorAttachmentFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT(VflVkReader *r, VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineBinaryFeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePipelineBinaryFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineBinaryFeaturesKHR(VflVkReader *r, VkPhysicalDevicePipelineBinaryFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDevicePipelineBinaryInternalCacheControlKHR(VflVkWriter *w, const VkDevicePipelineBinaryInternalCacheControlKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDevicePipelineBinaryInternalCacheControlKHR(VflVkReader *r, VkDevicePipelineBinaryInternalCacheControlKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineBinaryPropertiesKHR(VflVkWriter *w, const VkPhysicalDevicePipelineBinaryPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineBinaryPropertiesKHR(VflVkReader *r, VkPhysicalDevicePipelineBinaryPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT(VflVkReader *r, VkPhysicalDeviceGraphicsPipelineLibraryPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGraphicsPipelineLibraryCreateInfoEXT(VflVkWriter *w, const VkGraphicsPipelineLibraryCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkGraphicsPipelineLibraryCreateInfoEXT(VflVkReader *r, VkGraphicsPipelineLibraryCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM(VflVkReader *r, VkPhysicalDeviceDataGraphNeuralAcceleratorStatisticsFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineNeuralStatisticsCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineNeuralStatisticsCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineNeuralStatisticsCreateInfoARM(VflVkReader *r, VkDataGraphPipelineNeuralStatisticsCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM(VflVkReader *r, VkDataGraphPipelineSessionNeuralStatisticsCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorExplicitTilingFormatPropertiesARM(VflVkWriter *w, const VkTensorExplicitTilingFormatPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorExplicitTilingFormatPropertiesARM(VflVkReader *r, VkTensorExplicitTilingFormatPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorRollingBackingCreateInfoARM(VflVkWriter *w, const VkTensorRollingBackingCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorRollingBackingCreateInfoARM(VflVkReader *r, VkTensorRollingBackingCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE(VflVkWriter *w, const VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE(VflVkReader *r, VkPhysicalDeviceDescriptorSetHostMappingFeaturesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorSetBindingReferenceVALVE(VflVkWriter *w, const VkDescriptorSetBindingReferenceVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorSetBindingReferenceVALVE(VflVkReader *r, VkDescriptorSetBindingReferenceVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorSetLayoutHostMappingInfoVALVE(VflVkWriter *w, const VkDescriptorSetLayoutHostMappingInfoVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorSetLayoutHostMappingInfoVALVE(VflVkReader *r, VkDescriptorSetLayoutHostMappingInfoVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceNestedCommandBufferFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceNestedCommandBufferFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceNestedCommandBufferFeaturesEXT(VflVkReader *r, VkPhysicalDeviceNestedCommandBufferFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceNestedCommandBufferPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceNestedCommandBufferPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceNestedCommandBufferPropertiesEXT(VflVkReader *r, VkPhysicalDeviceNestedCommandBufferPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderModuleIdentifierFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT(VflVkReader *r, VkPhysicalDeviceShaderModuleIdentifierPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineShaderStageModuleIdentifierCreateInfoEXT(VflVkWriter *w, const VkPipelineShaderStageModuleIdentifierCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->identifierSize); vfl_vk_w_u32(w, _n); if (_n && s->pIdentifier) vfl_vk_w_bytes(w, s->pIdentifier, _n * (uint32_t)sizeof(*s->pIdentifier)); }
}

static void vfl_vk_unpack_VkPipelineShaderStageModuleIdentifierCreateInfoEXT(VflVkReader *r, VkPipelineShaderStageModuleIdentifierCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pIdentifier)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pIdentifier)); s->pIdentifier = _p; } else s->pIdentifier = NULL; }
}
static void vfl_vk_pack_VkImageCompressionControlEXT(VflVkWriter *w, const VkImageCompressionControlEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->compressionControlPlaneCount); vfl_vk_w_u32(w, _n); if (_n && s->pFixedRateFlags) vfl_vk_w_bytes(w, s->pFixedRateFlags, _n * (uint32_t)sizeof(*s->pFixedRateFlags)); }
}

static void vfl_vk_unpack_VkImageCompressionControlEXT(VflVkReader *r, VkImageCompressionControlEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pFixedRateFlags)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pFixedRateFlags)); s->pFixedRateFlags = _p; } else s->pFixedRateFlags = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceImageCompressionControlFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceImageCompressionControlFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageCompressionControlFeaturesEXT(VflVkReader *r, VkPhysicalDeviceImageCompressionControlFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageCompressionPropertiesEXT(VflVkWriter *w, const VkImageCompressionPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageCompressionPropertiesEXT(VflVkReader *r, VkImageCompressionPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT(VflVkReader *r, VkPhysicalDeviceImageCompressionControlSwapchainFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageSubresource2(VflVkWriter *w, const VkImageSubresource2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageSubresource2(VflVkReader *r, VkImageSubresource2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageSubresource2KHR(VflVkWriter *w, const VkImageSubresource2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageSubresource2KHR(VflVkReader *r, VkImageSubresource2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageSubresource2EXT(VflVkWriter *w, const VkImageSubresource2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkImageSubresource2EXT(VflVkReader *r, VkImageSubresource2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubresourceLayout2(VflVkWriter *w, const VkSubresourceLayout2 *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubresourceLayout2(VflVkReader *r, VkSubresourceLayout2 *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSubresourceLayout2KHR(VflVkWriter *w, const VkSubresourceLayout2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubresourceLayout2KHR(VflVkReader *r, VkSubresourceLayout2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSubresourceLayout2EXT(VflVkWriter *w, const VkSubresourceLayout2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSubresourceLayout2EXT(VflVkReader *r, VkSubresourceLayout2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassCreationControlEXT(VflVkWriter *w, const VkRenderPassCreationControlEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderPassCreationControlEXT(VflVkReader *r, VkRenderPassCreationControlEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderPassCreationFeedbackInfoEXT(VflVkWriter *w, const VkRenderPassCreationFeedbackInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderPassCreationFeedbackInfoEXT(VflVkReader *r, VkRenderPassCreationFeedbackInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassCreationFeedbackCreateInfoEXT(VflVkWriter *w, const VkRenderPassCreationFeedbackCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkRenderPassCreationFeedbackCreateInfoEXT(VflVkReader *r, VkRenderPassCreationFeedbackCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkRenderPassSubpassFeedbackInfoEXT(VflVkWriter *w, const VkRenderPassSubpassFeedbackInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderPassSubpassFeedbackInfoEXT(VflVkReader *r, VkRenderPassSubpassFeedbackInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderPassSubpassFeedbackCreateInfoEXT(VflVkWriter *w, const VkRenderPassSubpassFeedbackCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkRenderPassSubpassFeedbackCreateInfoEXT(VflVkReader *r, VkRenderPassSubpassFeedbackCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT(VflVkReader *r, VkPhysicalDeviceSubpassMergeFeedbackFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMicromapBuildInfoEXT(VflVkWriter *w, const VkMicromapBuildInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->usageCountsCount); vfl_vk_w_u32(w, _n); if (_n && s->pUsageCounts) vfl_vk_w_bytes(w, s->pUsageCounts, _n * (uint32_t)sizeof(*s->pUsageCounts)); }
    { uint32_t _n = (uint32_t)(s->usageCountsCount); vfl_vk_w_u32(w, _n); if (_n && s->ppUsageCounts) vfl_vk_w_bytes(w, s->ppUsageCounts, _n * (uint32_t)sizeof(*s->ppUsageCounts)); }
}

static void vfl_vk_unpack_VkMicromapBuildInfoEXT(VflVkReader *r, VkMicromapBuildInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pUsageCounts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pUsageCounts)); s->pUsageCounts = _p; } else s->pUsageCounts = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->ppUsageCounts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->ppUsageCounts)); s->ppUsageCounts = _p; } else s->ppUsageCounts = NULL; }
}
static void vfl_vk_pack_VkAccelerationStructureGeometryMicromapDataKHR(VflVkWriter *w, const VkAccelerationStructureGeometryMicromapDataKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->usageCountsCount); vfl_vk_w_u32(w, _n); if (_n && s->pUsageCounts) vfl_vk_w_bytes(w, s->pUsageCounts, _n * (uint32_t)sizeof(*s->pUsageCounts)); }
    { uint32_t _n = (uint32_t)(s->usageCountsCount); vfl_vk_w_u32(w, _n); if (_n && s->ppUsageCounts) vfl_vk_w_bytes(w, s->ppUsageCounts, _n * (uint32_t)sizeof(*s->ppUsageCounts)); }
}

static void vfl_vk_unpack_VkAccelerationStructureGeometryMicromapDataKHR(VflVkReader *r, VkAccelerationStructureGeometryMicromapDataKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pUsageCounts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pUsageCounts)); s->pUsageCounts = _p; } else s->pUsageCounts = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->ppUsageCounts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->ppUsageCounts)); s->ppUsageCounts = _p; } else s->ppUsageCounts = NULL; }
}
static void vfl_vk_pack_VkMicromapCreateInfoEXT(VflVkWriter *w, const VkMicromapCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMicromapCreateInfoEXT(VflVkReader *r, VkMicromapCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMicromapVersionInfoEXT(VflVkWriter *w, const VkMicromapVersionInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkMicromapVersionInfoEXT(VflVkReader *r, VkMicromapVersionInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkCopyMicromapInfoEXT(VflVkWriter *w, const VkCopyMicromapInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyMicromapInfoEXT(VflVkReader *r, VkCopyMicromapInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyMicromapToMemoryInfoEXT(VflVkWriter *w, const VkCopyMicromapToMemoryInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyMicromapToMemoryInfoEXT(VflVkReader *r, VkCopyMicromapToMemoryInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyMemoryToMicromapInfoEXT(VflVkWriter *w, const VkCopyMemoryToMicromapInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCopyMemoryToMicromapInfoEXT(VflVkReader *r, VkCopyMemoryToMicromapInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMicromapBuildSizesInfoEXT(VflVkWriter *w, const VkMicromapBuildSizesInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMicromapBuildSizesInfoEXT(VflVkReader *r, VkMicromapBuildSizesInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMicromapUsageKHR(VflVkWriter *w, const VkMicromapUsageKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMicromapUsageKHR(VflVkReader *r, VkMicromapUsageKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMicromapUsageEXT(VflVkWriter *w, const VkMicromapUsageEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMicromapUsageEXT(VflVkReader *r, VkMicromapUsageEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMicromapTriangleKHR(VflVkWriter *w, const VkMicromapTriangleKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMicromapTriangleKHR(VflVkReader *r, VkMicromapTriangleKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMicromapTriangleEXT(VflVkWriter *w, const VkMicromapTriangleEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMicromapTriangleEXT(VflVkReader *r, VkMicromapTriangleEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceOpacityMicromapFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceOpacityMicromapFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceOpacityMicromapFeaturesKHR(VflVkReader *r, VkPhysicalDeviceOpacityMicromapFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceOpacityMicromapFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceOpacityMicromapFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceOpacityMicromapFeaturesEXT(VflVkReader *r, VkPhysicalDeviceOpacityMicromapFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceOpacityMicromapPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceOpacityMicromapPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceOpacityMicromapPropertiesKHR(VflVkReader *r, VkPhysicalDeviceOpacityMicromapPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceOpacityMicromapPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceOpacityMicromapPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceOpacityMicromapPropertiesEXT(VflVkReader *r, VkPhysicalDeviceOpacityMicromapPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureTrianglesOpacityMicromapKHR(VflVkWriter *w, const VkAccelerationStructureTrianglesOpacityMicromapKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureTrianglesOpacityMicromapKHR(VflVkReader *r, VkAccelerationStructureTrianglesOpacityMicromapKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureTrianglesOpacityMicromapEXT(VflVkWriter *w, const VkAccelerationStructureTrianglesOpacityMicromapEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->usageCountsCount); vfl_vk_w_u32(w, _n); if (_n && s->pUsageCounts) vfl_vk_w_bytes(w, s->pUsageCounts, _n * (uint32_t)sizeof(*s->pUsageCounts)); }
    { uint32_t _n = (uint32_t)(s->usageCountsCount); vfl_vk_w_u32(w, _n); if (_n && s->ppUsageCounts) vfl_vk_w_bytes(w, s->ppUsageCounts, _n * (uint32_t)sizeof(*s->ppUsageCounts)); }
}

static void vfl_vk_unpack_VkAccelerationStructureTrianglesOpacityMicromapEXT(VflVkReader *r, VkAccelerationStructureTrianglesOpacityMicromapEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pUsageCounts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pUsageCounts)); s->pUsageCounts = _p; } else s->pUsageCounts = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->ppUsageCounts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->ppUsageCounts)); s->ppUsageCounts = _p; } else s->ppUsageCounts = NULL; }
}
static void vfl_vk_pack_VkPipelinePropertiesIdentifierEXT(VflVkWriter *w, const VkPipelinePropertiesIdentifierEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelinePropertiesIdentifierEXT(VflVkReader *r, VkPipelinePropertiesIdentifierEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelinePropertiesFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePipelinePropertiesFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelinePropertiesFeaturesEXT(VflVkReader *r, VkPhysicalDevicePipelinePropertiesFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD(VflVkWriter *w, const VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD(VflVkReader *r, VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderEarlyAndLateFragmentTestsFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalMemoryAcquireUnmodifiedEXT(VflVkWriter *w, const VkExternalMemoryAcquireUnmodifiedEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalMemoryAcquireUnmodifiedEXT(VflVkReader *r, VkExternalMemoryAcquireUnmodifiedEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT(VflVkReader *r, VkPhysicalDeviceNonSeamlessCubeMapFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineRobustnessFeatures(VflVkWriter *w, const VkPhysicalDevicePipelineRobustnessFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineRobustnessFeatures(VflVkReader *r, VkPhysicalDevicePipelineRobustnessFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineRobustnessFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePipelineRobustnessFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineRobustnessFeaturesEXT(VflVkReader *r, VkPhysicalDevicePipelineRobustnessFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPipelineRobustnessCreateInfo(VflVkWriter *w, const VkPipelineRobustnessCreateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineRobustnessCreateInfo(VflVkReader *r, VkPipelineRobustnessCreateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineRobustnessCreateInfoEXT(VflVkWriter *w, const VkPipelineRobustnessCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPipelineRobustnessCreateInfoEXT(VflVkReader *r, VkPipelineRobustnessCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePipelineRobustnessProperties(VflVkWriter *w, const VkPhysicalDevicePipelineRobustnessProperties *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineRobustnessProperties(VflVkReader *r, VkPhysicalDevicePipelineRobustnessProperties *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineRobustnessPropertiesEXT(VflVkWriter *w, const VkPhysicalDevicePipelineRobustnessPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineRobustnessPropertiesEXT(VflVkReader *r, VkPhysicalDevicePipelineRobustnessPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkImageViewSampleWeightCreateInfoQCOM(VflVkWriter *w, const VkImageViewSampleWeightCreateInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageViewSampleWeightCreateInfoQCOM(VflVkReader *r, VkImageViewSampleWeightCreateInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceShaderMultipleWaitQueuesFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM(VflVkWriter *w, const VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM(VflVkReader *r, VkPhysicalDeviceShaderMultipleWaitQueuesPropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageProcessingFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceImageProcessingFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageProcessingFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceImageProcessingFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageProcessingPropertiesQCOM(VflVkWriter *w, const VkPhysicalDeviceImageProcessingPropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageProcessingPropertiesQCOM(VflVkReader *r, VkPhysicalDeviceImageProcessingPropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTilePropertiesFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceTilePropertiesFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTilePropertiesFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceTilePropertiesFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTilePropertiesQCOM(VflVkWriter *w, const VkTilePropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTilePropertiesQCOM(VflVkReader *r, VkTilePropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTileMemoryBindInfoQCOM(VflVkWriter *w, const VkTileMemoryBindInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTileMemoryBindInfoQCOM(VflVkReader *r, VkTileMemoryBindInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceAmigoProfilingFeaturesSEC(VflVkWriter *w, const VkPhysicalDeviceAmigoProfilingFeaturesSEC *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceAmigoProfilingFeaturesSEC(VflVkReader *r, VkPhysicalDeviceAmigoProfilingFeaturesSEC *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAmigoProfilingSubmitInfoSEC(VflVkWriter *w, const VkAmigoProfilingSubmitInfoSEC *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAmigoProfilingSubmitInfoSEC(VflVkReader *r, VkAmigoProfilingSubmitInfoSEC *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT(VflVkReader *r, VkPhysicalDeviceAttachmentFeedbackLoopLayoutFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDepthClampZeroOneFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDepthClampZeroOneFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthClampZeroOneFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDepthClampZeroOneFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkAttachmentFeedbackLoopInfoEXT(VflVkWriter *w, const VkAttachmentFeedbackLoopInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAttachmentFeedbackLoopInfoEXT(VflVkReader *r, VkAttachmentFeedbackLoopInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceAddressBindingReportFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceAddressBindingReportFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceAddressBindingReportFeaturesEXT(VflVkReader *r, VkPhysicalDeviceAddressBindingReportFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderingAttachmentFlagsInfoKHR(VflVkWriter *w, const VkRenderingAttachmentFlagsInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderingAttachmentFlagsInfoKHR(VflVkReader *r, VkRenderingAttachmentFlagsInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkResolveImageModeInfoKHR(VflVkWriter *w, const VkResolveImageModeInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkResolveImageModeInfoKHR(VflVkReader *r, VkResolveImageModeInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceAddressBindingCallbackDataEXT(VflVkWriter *w, const VkDeviceAddressBindingCallbackDataEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceAddressBindingCallbackDataEXT(VflVkReader *r, VkDeviceAddressBindingCallbackDataEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceOpticalFlowFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceOpticalFlowFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceOpticalFlowFeaturesNV(VflVkReader *r, VkPhysicalDeviceOpticalFlowFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceOpticalFlowPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceOpticalFlowPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceOpticalFlowPropertiesNV(VflVkReader *r, VkPhysicalDeviceOpticalFlowPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkOpticalFlowImageFormatInfoNV(VflVkWriter *w, const VkOpticalFlowImageFormatInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkOpticalFlowImageFormatInfoNV(VflVkReader *r, VkOpticalFlowImageFormatInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkOpticalFlowImageFormatPropertiesNV(VflVkWriter *w, const VkOpticalFlowImageFormatPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkOpticalFlowImageFormatPropertiesNV(VflVkReader *r, VkOpticalFlowImageFormatPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkOpticalFlowSessionCreateInfoNV(VflVkWriter *w, const VkOpticalFlowSessionCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkOpticalFlowSessionCreateInfoNV(VflVkReader *r, VkOpticalFlowSessionCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkOpticalFlowSessionCreatePrivateDataInfoNV(VflVkWriter *w, const VkOpticalFlowSessionCreatePrivateDataInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkOpticalFlowSessionCreatePrivateDataInfoNV(VflVkReader *r, VkOpticalFlowSessionCreatePrivateDataInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkOpticalFlowExecuteInfoNV(VflVkWriter *w, const VkOpticalFlowExecuteInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkOpticalFlowExecuteInfoNV(VflVkReader *r, VkOpticalFlowExecuteInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceFaultFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceFaultFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFaultFeaturesEXT(VflVkReader *r, VkPhysicalDeviceFaultFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceApplicationDriverStateFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceApplicationDriverStateFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceApplicationDriverStateFeaturesNV(VflVkReader *r, VkPhysicalDeviceApplicationDriverStateFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceApplicationDriverStatePropertiesNV(VflVkWriter *w, const VkPhysicalDeviceApplicationDriverStatePropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceApplicationDriverStatePropertiesNV(VflVkReader *r, VkPhysicalDeviceApplicationDriverStatePropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkApplicationDriverStateRestoreInfoNV(VflVkWriter *w, const VkApplicationDriverStateRestoreInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->restoreDataSize); vfl_vk_w_u32(w, _n); if (_n && s->pRestoreData) vfl_vk_w_bytes(w, s->pRestoreData, _n * (uint32_t)sizeof(*s->pRestoreData)); }
}

static void vfl_vk_unpack_VkApplicationDriverStateRestoreInfoNV(VflVkReader *r, VkApplicationDriverStateRestoreInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRestoreData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRestoreData)); s->pRestoreData = _p; } else s->pRestoreData = NULL; }
}
static void vfl_vk_pack_VkDeviceFaultAddressInfoKHR(VflVkWriter *w, const VkDeviceFaultAddressInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceFaultAddressInfoKHR(VflVkReader *r, VkDeviceFaultAddressInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceFaultAddressInfoEXT(VflVkWriter *w, const VkDeviceFaultAddressInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceFaultAddressInfoEXT(VflVkReader *r, VkDeviceFaultAddressInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceFaultVendorInfoKHR(VflVkWriter *w, const VkDeviceFaultVendorInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceFaultVendorInfoKHR(VflVkReader *r, VkDeviceFaultVendorInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceFaultVendorInfoEXT(VflVkWriter *w, const VkDeviceFaultVendorInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceFaultVendorInfoEXT(VflVkReader *r, VkDeviceFaultVendorInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceFaultInfoKHR(VflVkWriter *w, const VkDeviceFaultInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceFaultInfoKHR(VflVkReader *r, VkDeviceFaultInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceFaultDebugInfoKHR(VflVkWriter *w, const VkDeviceFaultDebugInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->vendorBinarySize); vfl_vk_w_u32(w, _n); if (_n && s->pVendorBinaryData) vfl_vk_w_bytes(w, s->pVendorBinaryData, _n * (uint32_t)sizeof(*s->pVendorBinaryData)); }
}

static void vfl_vk_unpack_VkDeviceFaultDebugInfoKHR(VflVkReader *r, VkDeviceFaultDebugInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pVendorBinaryData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pVendorBinaryData)); s->pVendorBinaryData = _p; } else s->pVendorBinaryData = NULL; }
}
static void vfl_vk_pack_VkDeviceFaultCountsEXT(VflVkWriter *w, const VkDeviceFaultCountsEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceFaultCountsEXT(VflVkReader *r, VkDeviceFaultCountsEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceFaultInfoEXT(VflVkWriter *w, const VkDeviceFaultInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDeviceFaultInfoEXT(VflVkReader *r, VkDeviceFaultInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDeviceFaultVendorBinaryHeaderVersionOneKHR(VflVkWriter *w, const VkDeviceFaultVendorBinaryHeaderVersionOneKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceFaultVendorBinaryHeaderVersionOneKHR(VflVkReader *r, VkDeviceFaultVendorBinaryHeaderVersionOneKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceFaultVendorBinaryHeaderVersionOneEXT(VflVkWriter *w, const VkDeviceFaultVendorBinaryHeaderVersionOneEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceFaultVendorBinaryHeaderVersionOneEXT(VflVkReader *r, VkDeviceFaultVendorBinaryHeaderVersionOneEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceFaultFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceFaultFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFaultFeaturesKHR(VflVkReader *r, VkPhysicalDeviceFaultFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFaultPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceFaultPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFaultPropertiesKHR(VflVkReader *r, VkPhysicalDeviceFaultPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesEXT(VflVkReader *r, VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR(VflVkReader *r, VkPhysicalDevicePipelineLibraryGroupHandlesFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDepthBiasInfoEXT(VflVkWriter *w, const VkDepthBiasInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDepthBiasInfoEXT(VflVkReader *r, VkDepthBiasInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDepthBiasRepresentationInfoEXT(VflVkWriter *w, const VkDepthBiasRepresentationInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDepthBiasRepresentationInfoEXT(VflVkReader *r, VkDepthBiasRepresentationInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDecompressMemoryRegionNV(VflVkWriter *w, const VkDecompressMemoryRegionNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDecompressMemoryRegionNV(VflVkReader *r, VkDecompressMemoryRegionNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDecompressMemoryRegionEXT(VflVkWriter *w, const VkDecompressMemoryRegionEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDecompressMemoryRegionEXT(VflVkReader *r, VkDecompressMemoryRegionEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDecompressMemoryInfoEXT(VflVkWriter *w, const VkDecompressMemoryInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkDecompressMemoryInfoEXT(VflVkReader *r, VkDecompressMemoryInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM(VflVkReader *r, VkPhysicalDeviceShaderCoreBuiltinsPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM(VflVkReader *r, VkPhysicalDeviceShaderCoreBuiltinsFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFrameBoundaryEXT(VflVkWriter *w, const VkFrameBoundaryEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->imageCount); vfl_vk_w_u32(w, _n); if (_n && s->pImages) vfl_vk_w_bytes(w, s->pImages, _n * (uint32_t)sizeof(*s->pImages)); }
    { uint32_t _n = (uint32_t)(s->bufferCount); vfl_vk_w_u32(w, _n); if (_n && s->pBuffers) vfl_vk_w_bytes(w, s->pBuffers, _n * (uint32_t)sizeof(*s->pBuffers)); }
    { uint32_t _n = (uint32_t)(s->tagSize); vfl_vk_w_u32(w, _n); if (_n && s->pTag) vfl_vk_w_bytes(w, s->pTag, _n * (uint32_t)sizeof(*s->pTag)); }
}

static void vfl_vk_unpack_VkFrameBoundaryEXT(VflVkReader *r, VkFrameBoundaryEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImages)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImages)); s->pImages = _p; } else s->pImages = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBuffers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBuffers)); s->pBuffers = _p; } else s->pBuffers = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTag)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTag)); s->pTag = _p; } else s->pTag = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceFrameBoundaryFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceFrameBoundaryFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFrameBoundaryFeaturesEXT(VflVkReader *r, VkPhysicalDeviceFrameBoundaryFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDynamicRenderingUnusedAttachmentsFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR(VflVkReader *r, VkPhysicalDeviceInternallySynchronizedQueuesFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfacePresentModeKHR(VflVkWriter *w, const VkSurfacePresentModeKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfacePresentModeKHR(VflVkReader *r, VkSurfacePresentModeKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfacePresentModeEXT(VflVkWriter *w, const VkSurfacePresentModeEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSurfacePresentModeEXT(VflVkReader *r, VkSurfacePresentModeEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSurfacePresentScalingCapabilitiesKHR(VflVkWriter *w, const VkSurfacePresentScalingCapabilitiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSurfacePresentScalingCapabilitiesKHR(VflVkReader *r, VkSurfacePresentScalingCapabilitiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSurfacePresentScalingCapabilitiesEXT(VflVkWriter *w, const VkSurfacePresentScalingCapabilitiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSurfacePresentScalingCapabilitiesEXT(VflVkReader *r, VkSurfacePresentScalingCapabilitiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSurfacePresentModeCompatibilityKHR(VflVkWriter *w, const VkSurfacePresentModeCompatibilityKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->presentModeCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentModes) vfl_vk_w_bytes(w, s->pPresentModes, _n * (uint32_t)sizeof(*s->pPresentModes)); }
}

static void vfl_vk_unpack_VkSurfacePresentModeCompatibilityKHR(VflVkReader *r, VkSurfacePresentModeCompatibilityKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentModes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentModes)); s->pPresentModes = _p; } else s->pPresentModes = NULL; }
}
static void vfl_vk_pack_VkSurfacePresentModeCompatibilityEXT(VflVkWriter *w, const VkSurfacePresentModeCompatibilityEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSurfacePresentModeCompatibilityEXT(VflVkReader *r, VkSurfacePresentModeCompatibilityEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR(VflVkReader *r, VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSwapchainMaintenance1FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceSwapchainMaintenance1FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceSwapchainMaintenance1FeaturesEXT(VflVkReader *r, VkPhysicalDeviceSwapchainMaintenance1FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSwapchainPresentFenceInfoKHR(VflVkWriter *w, const VkSwapchainPresentFenceInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pFences) vfl_vk_w_bytes(w, s->pFences, _n * (uint32_t)sizeof(*s->pFences)); }
}

static void vfl_vk_unpack_VkSwapchainPresentFenceInfoKHR(VflVkReader *r, VkSwapchainPresentFenceInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pFences)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pFences)); s->pFences = _p; } else s->pFences = NULL; }
}
static void vfl_vk_pack_VkSwapchainPresentFenceInfoEXT(VflVkWriter *w, const VkSwapchainPresentFenceInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSwapchainPresentFenceInfoEXT(VflVkReader *r, VkSwapchainPresentFenceInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSwapchainPresentModesCreateInfoKHR(VflVkWriter *w, const VkSwapchainPresentModesCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->presentModeCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentModes) vfl_vk_w_bytes(w, s->pPresentModes, _n * (uint32_t)sizeof(*s->pPresentModes)); }
}

static void vfl_vk_unpack_VkSwapchainPresentModesCreateInfoKHR(VflVkReader *r, VkSwapchainPresentModesCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentModes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentModes)); s->pPresentModes = _p; } else s->pPresentModes = NULL; }
}
static void vfl_vk_pack_VkSwapchainPresentModesCreateInfoEXT(VflVkWriter *w, const VkSwapchainPresentModesCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSwapchainPresentModesCreateInfoEXT(VflVkReader *r, VkSwapchainPresentModesCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSwapchainPresentModeInfoKHR(VflVkWriter *w, const VkSwapchainPresentModeInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->swapchainCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentModes) vfl_vk_w_bytes(w, s->pPresentModes, _n * (uint32_t)sizeof(*s->pPresentModes)); }
}

static void vfl_vk_unpack_VkSwapchainPresentModeInfoKHR(VflVkReader *r, VkSwapchainPresentModeInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentModes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentModes)); s->pPresentModes = _p; } else s->pPresentModes = NULL; }
}
static void vfl_vk_pack_VkSwapchainPresentModeInfoEXT(VflVkWriter *w, const VkSwapchainPresentModeInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSwapchainPresentModeInfoEXT(VflVkReader *r, VkSwapchainPresentModeInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSwapchainPresentScalingCreateInfoKHR(VflVkWriter *w, const VkSwapchainPresentScalingCreateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainPresentScalingCreateInfoKHR(VflVkReader *r, VkSwapchainPresentScalingCreateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainPresentScalingCreateInfoEXT(VflVkWriter *w, const VkSwapchainPresentScalingCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkSwapchainPresentScalingCreateInfoEXT(VflVkReader *r, VkSwapchainPresentScalingCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkReleaseSwapchainImagesInfoKHR(VflVkWriter *w, const VkReleaseSwapchainImagesInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->imageIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pImageIndices) vfl_vk_w_bytes(w, s->pImageIndices, _n * (uint32_t)sizeof(*s->pImageIndices)); }
}

static void vfl_vk_unpack_VkReleaseSwapchainImagesInfoKHR(VflVkReader *r, VkReleaseSwapchainImagesInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pImageIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pImageIndices)); s->pImageIndices = _p; } else s->pImageIndices = NULL; }
}
static void vfl_vk_pack_VkReleaseSwapchainImagesInfoEXT(VflVkWriter *w, const VkReleaseSwapchainImagesInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkReleaseSwapchainImagesInfoEXT(VflVkReader *r, VkReleaseSwapchainImagesInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDepthBiasControlFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDepthBiasControlFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthBiasControlFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDepthBiasControlFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT(VflVkReader *r, VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV(VflVkReader *r, VkPhysicalDeviceRayTracingInvocationReorderFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT(VflVkReader *r, VkPhysicalDeviceRayTracingInvocationReorderPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV(VflVkReader *r, VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV(VflVkReader *r, VkPhysicalDeviceExtendedSparseAddressSpaceFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV(VflVkWriter *w, const VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV(VflVkReader *r, VkPhysicalDeviceExtendedSparseAddressSpacePropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDirectDriverLoadingInfoLUNARG(VflVkWriter *w, const VkDirectDriverLoadingInfoLUNARG *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDirectDriverLoadingInfoLUNARG(VflVkReader *r, VkDirectDriverLoadingInfoLUNARG *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDirectDriverLoadingListLUNARG(VflVkWriter *w, const VkDirectDriverLoadingListLUNARG *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->driverCount); vfl_vk_w_u32(w, _n); if (_n && s->pDrivers) vfl_vk_w_bytes(w, s->pDrivers, _n * (uint32_t)sizeof(*s->pDrivers)); }
}

static void vfl_vk_unpack_VkDirectDriverLoadingListLUNARG(VflVkReader *r, VkDirectDriverLoadingListLUNARG *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDrivers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDrivers)); s->pDrivers = _p; } else s->pDrivers = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR(VflVkReader *r, VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceImageSubresourceInfo(VflVkWriter *w, const VkDeviceImageSubresourceInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDeviceImageSubresourceInfo(VflVkReader *r, VkDeviceImageSubresourceInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDeviceImageSubresourceInfoKHR(VflVkWriter *w, const VkDeviceImageSubresourceInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceImageSubresourceInfoKHR(VflVkReader *r, VkDeviceImageSubresourceInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderCorePropertiesARM(VflVkWriter *w, const VkPhysicalDeviceShaderCorePropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderCorePropertiesARM(VflVkReader *r, VkPhysicalDeviceShaderCorePropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM(VflVkWriter *w, const VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->perViewRenderAreaCount); vfl_vk_w_u32(w, _n); if (_n && s->pPerViewRenderAreas) vfl_vk_w_bytes(w, s->pPerViewRenderAreas, _n * (uint32_t)sizeof(*s->pPerViewRenderAreas)); }
}

static void vfl_vk_unpack_VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM(VflVkReader *r, VkMultiviewPerViewRenderAreasRenderPassBeginInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPerViewRenderAreas)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPerViewRenderAreas)); s->pPerViewRenderAreas = _p; } else s->pPerViewRenderAreas = NULL; }
}
static void vfl_vk_pack_VkQueryLowLatencySupportNV(VflVkWriter *w, const VkQueryLowLatencySupportNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkQueryLowLatencySupportNV(VflVkReader *r, VkQueryLowLatencySupportNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkMemoryMapInfo(VflVkWriter *w, const VkMemoryMapInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryMapInfo(VflVkReader *r, VkMemoryMapInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryMapInfoKHR(VflVkWriter *w, const VkMemoryMapInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryMapInfoKHR(VflVkReader *r, VkMemoryMapInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkMemoryUnmapInfo(VflVkWriter *w, const VkMemoryUnmapInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryUnmapInfo(VflVkReader *r, VkMemoryUnmapInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryUnmapInfoKHR(VflVkWriter *w, const VkMemoryUnmapInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkMemoryUnmapInfoKHR(VflVkReader *r, VkMemoryUnmapInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderObjectFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderObjectFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderObjectFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderObjectFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderObjectPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderObjectPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderObjectPropertiesEXT(VflVkReader *r, VkPhysicalDeviceShaderObjectPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkShaderCreateInfoEXT(VflVkWriter *w, const VkShaderCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->codeSize); vfl_vk_w_u32(w, _n); if (_n && s->pCode) vfl_vk_w_bytes(w, s->pCode, _n * (uint32_t)sizeof(*s->pCode)); }
    { uint32_t _n = s->pName ? (uint32_t)strlen((const char*)s->pName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pName, _n); }
    { uint32_t _n = (uint32_t)(s->setLayoutCount); vfl_vk_w_u32(w, _n); if (_n && s->pSetLayouts) vfl_vk_w_bytes(w, s->pSetLayouts, _n * (uint32_t)sizeof(*s->pSetLayouts)); }
    { uint32_t _n = (uint32_t)(s->pushConstantRangeCount); vfl_vk_w_u32(w, _n); if (_n && s->pPushConstantRanges) vfl_vk_w_bytes(w, s->pPushConstantRanges, _n * (uint32_t)sizeof(*s->pPushConstantRanges)); }
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkShaderCreateInfoEXT(VflVkReader *r, VkShaderCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCode)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCode)); s->pCode = _p; } else s->pCode = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pName = _p; } else s->pName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSetLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSetLayouts)); s->pSetLayouts = _p; } else s->pSetLayouts = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPushConstantRanges)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPushConstantRanges)); s->pPushConstantRanges = _p; } else s->pPushConstantRanges = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceShaderTileImageFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderTileImageFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderTileImageFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderTileImageFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderTileImagePropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderTileImagePropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderTileImagePropertiesEXT(VflVkReader *r, VkPhysicalDeviceShaderTileImagePropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixFeaturesKHR(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCooperativeMatrixPropertiesKHR(VflVkWriter *w, const VkCooperativeMatrixPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCooperativeMatrixPropertiesKHR(VflVkReader *r, VkCooperativeMatrixPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixInfo2EXT(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixInfo2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixInfo2EXT(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixInfo2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCooperativeMatrixProperties2EXT(VflVkWriter *w, const VkCooperativeMatrixProperties2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCooperativeMatrixProperties2EXT(VflVkReader *r, VkCooperativeMatrixProperties2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixPropertiesKHR(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixConversionFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceAntiLagFeaturesAMD(VflVkWriter *w, const VkPhysicalDeviceAntiLagFeaturesAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceAntiLagFeaturesAMD(VflVkReader *r, VkPhysicalDeviceAntiLagFeaturesAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAntiLagDataAMD(VflVkWriter *w, const VkAntiLagDataAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkAntiLagDataAMD(VflVkReader *r, VkAntiLagDataAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkAntiLagPresentationInfoAMD(VflVkWriter *w, const VkAntiLagPresentationInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAntiLagPresentationInfoAMD(VflVkReader *r, VkAntiLagPresentationInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindMemoryStatus(VflVkWriter *w, const VkBindMemoryStatus *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkBindMemoryStatus(VflVkReader *r, VkBindMemoryStatus *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceTileMemoryHeapFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceTileMemoryHeapFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTileMemoryHeapFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceTileMemoryHeapFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTileMemoryHeapPropertiesQCOM(VflVkWriter *w, const VkPhysicalDeviceTileMemoryHeapPropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTileMemoryHeapPropertiesQCOM(VflVkReader *r, VkPhysicalDeviceTileMemoryHeapPropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTileMemorySizeInfoQCOM(VflVkWriter *w, const VkTileMemorySizeInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTileMemorySizeInfoQCOM(VflVkReader *r, VkTileMemorySizeInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTileMemoryRequirementsQCOM(VflVkWriter *w, const VkTileMemoryRequirementsQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTileMemoryRequirementsQCOM(VflVkReader *r, VkTileMemoryRequirementsQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindMemoryStatusKHR(VflVkWriter *w, const VkBindMemoryStatusKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindMemoryStatusKHR(VflVkReader *r, VkBindMemoryStatusKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkBindDescriptorSetsInfo(VflVkWriter *w, const VkBindDescriptorSetsInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->descriptorSetCount); vfl_vk_w_u32(w, _n); if (_n && s->pDescriptorSets) vfl_vk_w_bytes(w, s->pDescriptorSets, _n * (uint32_t)sizeof(*s->pDescriptorSets)); }
    { uint32_t _n = (uint32_t)(s->dynamicOffsetCount); vfl_vk_w_u32(w, _n); if (_n && s->pDynamicOffsets) vfl_vk_w_bytes(w, s->pDynamicOffsets, _n * (uint32_t)sizeof(*s->pDynamicOffsets)); }
}

static void vfl_vk_unpack_VkBindDescriptorSetsInfo(VflVkReader *r, VkBindDescriptorSetsInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDescriptorSets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDescriptorSets)); s->pDescriptorSets = _p; } else s->pDescriptorSets = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDynamicOffsets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDynamicOffsets)); s->pDynamicOffsets = _p; } else s->pDynamicOffsets = NULL; }
}
static void vfl_vk_pack_VkBindDescriptorSetsInfoKHR(VflVkWriter *w, const VkBindDescriptorSetsInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkBindDescriptorSetsInfoKHR(VflVkReader *r, VkBindDescriptorSetsInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPushConstantsInfo(VflVkWriter *w, const VkPushConstantsInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->size); vfl_vk_w_u32(w, _n); if (_n && s->pValues) vfl_vk_w_bytes(w, s->pValues, _n * (uint32_t)sizeof(*s->pValues)); }
}

static void vfl_vk_unpack_VkPushConstantsInfo(VflVkReader *r, VkPushConstantsInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pValues)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pValues)); s->pValues = _p; } else s->pValues = NULL; }
}
static void vfl_vk_pack_VkPushConstantsInfoKHR(VflVkWriter *w, const VkPushConstantsInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPushConstantsInfoKHR(VflVkReader *r, VkPushConstantsInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPushDescriptorSetInfo(VflVkWriter *w, const VkPushDescriptorSetInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->descriptorWriteCount); vfl_vk_w_u32(w, _n); if (_n && s->pDescriptorWrites) vfl_vk_w_bytes(w, s->pDescriptorWrites, _n * (uint32_t)sizeof(*s->pDescriptorWrites)); }
}

static void vfl_vk_unpack_VkPushDescriptorSetInfo(VflVkReader *r, VkPushDescriptorSetInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDescriptorWrites)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDescriptorWrites)); s->pDescriptorWrites = _p; } else s->pDescriptorWrites = NULL; }
}
static void vfl_vk_pack_VkPushDescriptorSetInfoKHR(VflVkWriter *w, const VkPushDescriptorSetInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPushDescriptorSetInfoKHR(VflVkReader *r, VkPushDescriptorSetInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPushDescriptorSetWithTemplateInfo(VflVkWriter *w, const VkPushDescriptorSetWithTemplateInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkPushDescriptorSetWithTemplateInfo(VflVkReader *r, VkPushDescriptorSetWithTemplateInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPushDescriptorSetWithTemplateInfoKHR(VflVkWriter *w, const VkPushDescriptorSetWithTemplateInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPushDescriptorSetWithTemplateInfoKHR(VflVkReader *r, VkPushDescriptorSetWithTemplateInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkSetDescriptorBufferOffsetsInfoEXT(VflVkWriter *w, const VkSetDescriptorBufferOffsetsInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->setCount); vfl_vk_w_u32(w, _n); if (_n && s->pBufferIndices) vfl_vk_w_bytes(w, s->pBufferIndices, _n * (uint32_t)sizeof(*s->pBufferIndices)); }
    { uint32_t _n = (uint32_t)(s->setCount); vfl_vk_w_u32(w, _n); if (_n && s->pOffsets) vfl_vk_w_bytes(w, s->pOffsets, _n * (uint32_t)sizeof(*s->pOffsets)); }
}

static void vfl_vk_unpack_VkSetDescriptorBufferOffsetsInfoEXT(VflVkReader *r, VkSetDescriptorBufferOffsetsInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pBufferIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pBufferIndices)); s->pBufferIndices = _p; } else s->pBufferIndices = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pOffsets)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pOffsets)); s->pOffsets = _p; } else s->pOffsets = NULL; }
}
static void vfl_vk_pack_VkBindDescriptorBufferEmbeddedSamplersInfoEXT(VflVkWriter *w, const VkBindDescriptorBufferEmbeddedSamplersInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindDescriptorBufferEmbeddedSamplersInfoEXT(VflVkReader *r, VkBindDescriptorBufferEmbeddedSamplersInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCubicClampFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceCubicClampFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCubicClampFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceCubicClampFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceYcbcrDegammaFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceYcbcrDegammaFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceYcbcrDegammaFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceYcbcrDegammaFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM(VflVkWriter *w, const VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM(VflVkReader *r, VkSamplerYcbcrConversionYcbcrDegammaCreateInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCubicWeightsFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceCubicWeightsFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCubicWeightsFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceCubicWeightsFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerCubicWeightsCreateInfoQCOM(VflVkWriter *w, const VkSamplerCubicWeightsCreateInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerCubicWeightsCreateInfoQCOM(VflVkReader *r, VkSamplerCubicWeightsCreateInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBlitImageCubicWeightsInfoQCOM(VflVkWriter *w, const VkBlitImageCubicWeightsInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBlitImageCubicWeightsInfoQCOM(VflVkReader *r, VkBlitImageCubicWeightsInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageProcessing2FeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceImageProcessing2FeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageProcessing2FeaturesQCOM(VflVkReader *r, VkPhysicalDeviceImageProcessing2FeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageProcessing2PropertiesQCOM(VflVkWriter *w, const VkPhysicalDeviceImageProcessing2PropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageProcessing2PropertiesQCOM(VflVkReader *r, VkPhysicalDeviceImageProcessing2PropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSamplerBlockMatchWindowCreateInfoQCOM(VflVkWriter *w, const VkSamplerBlockMatchWindowCreateInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerBlockMatchWindowCreateInfoQCOM(VflVkReader *r, VkSamplerBlockMatchWindowCreateInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageProcessing3FeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceImageProcessing3FeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageProcessing3FeaturesQCOM(VflVkReader *r, VkPhysicalDeviceImageProcessing3FeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV(VflVkReader *r, VkPhysicalDeviceDescriptorPoolOverallocationFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceLayeredDriverPropertiesMSFT(VflVkWriter *w, const VkPhysicalDeviceLayeredDriverPropertiesMSFT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceLayeredDriverPropertiesMSFT(VflVkReader *r, VkPhysicalDeviceLayeredDriverPropertiesMSFT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePerStageDescriptorSetFeaturesNV(VflVkWriter *w, const VkPhysicalDevicePerStageDescriptorSetFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePerStageDescriptorSetFeaturesNV(VflVkReader *r, VkPhysicalDevicePerStageDescriptorSetFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkLatencySleepModeInfoNV(VflVkWriter *w, const VkLatencySleepModeInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkLatencySleepModeInfoNV(VflVkReader *r, VkLatencySleepModeInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkLatencySleepInfoNV(VflVkWriter *w, const VkLatencySleepInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkLatencySleepInfoNV(VflVkReader *r, VkLatencySleepInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSetLatencyMarkerInfoNV(VflVkWriter *w, const VkSetLatencyMarkerInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSetLatencyMarkerInfoNV(VflVkReader *r, VkSetLatencyMarkerInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkGetLatencyMarkerInfoNV(VflVkWriter *w, const VkGetLatencyMarkerInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->timingCount); vfl_vk_w_u32(w, _n); if (_n && s->pTimings) vfl_vk_w_bytes(w, s->pTimings, _n * (uint32_t)sizeof(*s->pTimings)); }
}

static void vfl_vk_unpack_VkGetLatencyMarkerInfoNV(VflVkReader *r, VkGetLatencyMarkerInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTimings)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTimings)); s->pTimings = _p; } else s->pTimings = NULL; }
}
static void vfl_vk_pack_VkLatencyTimingsFrameReportNV(VflVkWriter *w, const VkLatencyTimingsFrameReportNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkLatencyTimingsFrameReportNV(VflVkReader *r, VkLatencyTimingsFrameReportNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkOutOfBandQueueTypeInfoNV(VflVkWriter *w, const VkOutOfBandQueueTypeInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkOutOfBandQueueTypeInfoNV(VflVkReader *r, VkOutOfBandQueueTypeInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkLatencySubmissionPresentIdNV(VflVkWriter *w, const VkLatencySubmissionPresentIdNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkLatencySubmissionPresentIdNV(VflVkReader *r, VkLatencySubmissionPresentIdNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSwapchainLatencyCreateInfoNV(VflVkWriter *w, const VkSwapchainLatencyCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSwapchainLatencyCreateInfoNV(VflVkReader *r, VkSwapchainLatencyCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkLatencySurfaceCapabilitiesNV(VflVkWriter *w, const VkLatencySurfaceCapabilitiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->presentModeCount); vfl_vk_w_u32(w, _n); if (_n && s->pPresentModes) vfl_vk_w_bytes(w, s->pPresentModes, _n * (uint32_t)sizeof(*s->pPresentModes)); }
}

static void vfl_vk_unpack_VkLatencySurfaceCapabilitiesNV(VflVkReader *r, VkLatencySurfaceCapabilitiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pPresentModes)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pPresentModes)); s->pPresentModes = _p; } else s->pPresentModes = NULL; }
}
static void vfl_vk_pack_VkDeviceQueueShaderCoreControlCreateInfoARM(VflVkWriter *w, const VkDeviceQueueShaderCoreControlCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceQueueShaderCoreControlCreateInfoARM(VflVkReader *r, VkDeviceQueueShaderCoreControlCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSchedulingControlsFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceSchedulingControlsFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSchedulingControlsFeaturesARM(VflVkReader *r, VkPhysicalDeviceSchedulingControlsFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSchedulingControlsPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceSchedulingControlsPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSchedulingControlsPropertiesARM(VflVkReader *r, VkPhysicalDeviceSchedulingControlsPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM(VflVkReader *r, VkPhysicalDeviceSchedulingControlsDispatchParametersPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDispatchParametersARM(VflVkWriter *w, const VkDispatchParametersARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDispatchParametersARM(VflVkReader *r, VkDispatchParametersARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG(VflVkWriter *w, const VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG(VflVkReader *r, VkPhysicalDeviceRelaxedLineRasterizationFeaturesIMG *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRenderPassStripedFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceRenderPassStripedFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRenderPassStripedFeaturesARM(VflVkReader *r, VkPhysicalDeviceRenderPassStripedFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRenderPassStripedPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceRenderPassStripedPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRenderPassStripedPropertiesARM(VflVkReader *r, VkPhysicalDeviceRenderPassStripedPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderPassStripeInfoARM(VflVkWriter *w, const VkRenderPassStripeInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderPassStripeInfoARM(VflVkReader *r, VkRenderPassStripeInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderPassStripeBeginInfoARM(VflVkWriter *w, const VkRenderPassStripeBeginInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stripeInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pStripeInfos) vfl_vk_w_bytes(w, s->pStripeInfos, _n * (uint32_t)sizeof(*s->pStripeInfos)); }
}

static void vfl_vk_unpack_VkRenderPassStripeBeginInfoARM(VflVkReader *r, VkRenderPassStripeBeginInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStripeInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStripeInfos)); s->pStripeInfos = _p; } else s->pStripeInfos = NULL; }
}
static void vfl_vk_pack_VkRenderPassStripeSubmitInfoARM(VflVkWriter *w, const VkRenderPassStripeSubmitInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->stripeSemaphoreInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pStripeSemaphoreInfos) vfl_vk_w_bytes(w, s->pStripeSemaphoreInfos, _n * (uint32_t)sizeof(*s->pStripeSemaphoreInfos)); }
}

static void vfl_vk_unpack_VkRenderPassStripeSubmitInfoARM(VflVkReader *r, VkRenderPassStripeSubmitInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStripeSemaphoreInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStripeSemaphoreInfos)); s->pStripeSemaphoreInfos = _p; } else s->pStripeSemaphoreInfos = NULL; }
}
static void vfl_vk_pack_VkPhysicalDevicePipelineOpacityMicromapFeaturesARM(VflVkWriter *w, const VkPhysicalDevicePipelineOpacityMicromapFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineOpacityMicromapFeaturesARM(VflVkReader *r, VkPhysicalDevicePipelineOpacityMicromapFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSubgroupRotateFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderSubgroupRotateFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSubgroupRotateFeatures(VflVkReader *r, VkPhysicalDeviceShaderSubgroupRotateFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSubgroupRotateFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderSubgroupRotateFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSubgroupRotateFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderSubgroupRotateFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderExpectAssumeFeatures(VflVkWriter *w, const VkPhysicalDeviceShaderExpectAssumeFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderExpectAssumeFeatures(VflVkReader *r, VkPhysicalDeviceShaderExpectAssumeFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderExpectAssumeFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderExpectAssumeFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderExpectAssumeFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderExpectAssumeFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderFloatControls2Features(VflVkWriter *w, const VkPhysicalDeviceShaderFloatControls2Features *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderFloatControls2Features(VflVkReader *r, VkPhysicalDeviceShaderFloatControls2Features *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderFloatControls2FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderFloatControls2FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderFloatControls2FeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderFloatControls2FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDynamicRenderingLocalReadFeatures(VflVkWriter *w, const VkPhysicalDeviceDynamicRenderingLocalReadFeatures *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDynamicRenderingLocalReadFeatures(VflVkReader *r, VkPhysicalDeviceDynamicRenderingLocalReadFeatures *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDynamicRenderingLocalReadFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceDynamicRenderingLocalReadFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDynamicRenderingLocalReadFeaturesKHR(VflVkReader *r, VkPhysicalDeviceDynamicRenderingLocalReadFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderingAttachmentLocationInfo(VflVkWriter *w, const VkRenderingAttachmentLocationInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachmentLocations) vfl_vk_w_bytes(w, s->pColorAttachmentLocations, _n * (uint32_t)sizeof(*s->pColorAttachmentLocations)); }
}

static void vfl_vk_unpack_VkRenderingAttachmentLocationInfo(VflVkReader *r, VkRenderingAttachmentLocationInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachmentLocations)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachmentLocations)); s->pColorAttachmentLocations = _p; } else s->pColorAttachmentLocations = NULL; }
}
static void vfl_vk_pack_VkRenderingAttachmentLocationInfoKHR(VflVkWriter *w, const VkRenderingAttachmentLocationInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderingAttachmentLocationInfoKHR(VflVkReader *r, VkRenderingAttachmentLocationInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkRenderingInputAttachmentIndexInfo(VflVkWriter *w, const VkRenderingInputAttachmentIndexInfo *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->colorAttachmentCount); vfl_vk_w_u32(w, _n); if (_n && s->pColorAttachmentInputIndices) vfl_vk_w_bytes(w, s->pColorAttachmentInputIndices, _n * (uint32_t)sizeof(*s->pColorAttachmentInputIndices)); }
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkRenderingInputAttachmentIndexInfo(VflVkReader *r, VkRenderingInputAttachmentIndexInfo *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pColorAttachmentInputIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pColorAttachmentInputIndices)); s->pColorAttachmentInputIndices = _p; } else s->pColorAttachmentInputIndices = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkRenderingInputAttachmentIndexInfoKHR(VflVkWriter *w, const VkRenderingInputAttachmentIndexInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkRenderingInputAttachmentIndexInfoKHR(VflVkReader *r, VkRenderingInputAttachmentIndexInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceShaderQuadControlFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderQuadControlFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderQuadControlFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderQuadControlFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV(VflVkReader *r, VkPhysicalDeviceShaderAtomicFloat16VectorFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMapMemoryPlacedFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceMapMemoryPlacedFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMapMemoryPlacedFeaturesEXT(VflVkReader *r, VkPhysicalDeviceMapMemoryPlacedFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceMapMemoryPlacedPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceMapMemoryPlacedPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceMapMemoryPlacedPropertiesEXT(VflVkReader *r, VkPhysicalDeviceMapMemoryPlacedPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryMapPlacedInfoEXT(VflVkWriter *w, const VkMemoryMapPlacedInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkMemoryMapPlacedInfoEXT(VflVkReader *r, VkMemoryMapPlacedInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceShaderBfloat16FeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderBfloat16FeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderBfloat16FeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderBfloat16FeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceRawAccessChainsFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceRawAccessChainsFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceRawAccessChainsFeaturesNV(VflVkReader *r, VkPhysicalDeviceRawAccessChainsFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCommandBufferInheritanceFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCommandBufferInheritanceFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCommandBufferInheritanceFeaturesNV(VflVkReader *r, VkPhysicalDeviceCommandBufferInheritanceFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageAlignmentControlFeaturesMESA(VflVkWriter *w, const VkPhysicalDeviceImageAlignmentControlFeaturesMESA *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageAlignmentControlFeaturesMESA(VflVkReader *r, VkPhysicalDeviceImageAlignmentControlFeaturesMESA *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageAlignmentControlPropertiesMESA(VflVkWriter *w, const VkPhysicalDeviceImageAlignmentControlPropertiesMESA *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageAlignmentControlPropertiesMESA(VflVkReader *r, VkPhysicalDeviceImageAlignmentControlPropertiesMESA *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageAlignmentControlCreateInfoMESA(VflVkWriter *w, const VkImageAlignmentControlCreateInfoMESA *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageAlignmentControlCreateInfoMESA(VflVkReader *r, VkImageAlignmentControlCreateInfoMESA *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderReplicatedCompositesFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePresentModeFifoLatestReadyFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePresentModeFifoLatestReadyFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDevicePresentModeFifoLatestReadyFeaturesEXT(VflVkReader *r, VkPhysicalDevicePresentModeFifoLatestReadyFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR(VflVkWriter *w, const VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR(VflVkReader *r, VkPhysicalDevicePresentModeFifoLatestReadyFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDepthClampRangeEXT(VflVkWriter *w, const VkDepthClampRangeEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDepthClampRangeEXT(VflVkReader *r, VkDepthClampRangeEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrix2FeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrix2FeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrix2FeaturesNV(VflVkReader *r, VkPhysicalDeviceCooperativeMatrix2FeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrix2PropertiesNV(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrix2PropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrix2PropertiesNV(VflVkReader *r, VkPhysicalDeviceCooperativeMatrix2PropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCooperativeMatrixFlexibleDimensionsPropertiesNV(VflVkWriter *w, const VkCooperativeMatrixFlexibleDimensionsPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCooperativeMatrixFlexibleDimensionsPropertiesNV(VflVkReader *r, VkCooperativeMatrixFlexibleDimensionsPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixDecodeVectorFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceHdrVividFeaturesHUAWEI(VflVkWriter *w, const VkPhysicalDeviceHdrVividFeaturesHUAWEI *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceHdrVividFeaturesHUAWEI(VflVkReader *r, VkPhysicalDeviceHdrVividFeaturesHUAWEI *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE(VflVkWriter *w, const VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE(VflVkReader *r, VkPhysicalDeviceHdrSmpteSt209450FeaturesGOOGLE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT(VflVkReader *r, VkPhysicalDeviceVertexAttributeRobustnessFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDepthClampZeroOneFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceDepthClampZeroOneFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDepthClampZeroOneFeaturesKHR(VflVkReader *r, VkPhysicalDeviceDepthClampZeroOneFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeVectorFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceCooperativeVectorFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeVectorFeaturesNV(VflVkReader *r, VkPhysicalDeviceCooperativeVectorFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeVectorFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceCooperativeVectorFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeVectorFeaturesEXT(VflVkReader *r, VkPhysicalDeviceCooperativeVectorFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCooperativeVectorPropertiesEXT(VflVkWriter *w, const VkCooperativeVectorPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkCooperativeVectorPropertiesEXT(VflVkReader *r, VkCooperativeVectorPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCooperativeVectorPropertiesNV(VflVkWriter *w, const VkCooperativeVectorPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkCooperativeVectorPropertiesNV(VflVkReader *r, VkCooperativeVectorPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeVectorPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceCooperativeVectorPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeVectorPropertiesEXT(VflVkReader *r, VkPhysicalDeviceCooperativeVectorPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeVectorPropertiesNV(VflVkWriter *w, const VkPhysicalDeviceCooperativeVectorPropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeVectorPropertiesNV(VflVkReader *r, VkPhysicalDeviceCooperativeVectorPropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkConvertCooperativeVectorMatrixInfoEXT(VflVkWriter *w, const VkConvertCooperativeVectorMatrixInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkConvertCooperativeVectorMatrixInfoEXT(VflVkReader *r, VkConvertCooperativeVectorMatrixInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkConvertCooperativeVectorMatrixInfoNV(VflVkWriter *w, const VkConvertCooperativeVectorMatrixInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkConvertCooperativeVectorMatrixInfoNV(VflVkReader *r, VkConvertCooperativeVectorMatrixInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceTileShadingFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceTileShadingFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTileShadingFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceTileShadingFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTileShadingPropertiesQCOM(VflVkWriter *w, const VkPhysicalDeviceTileShadingPropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTileShadingPropertiesQCOM(VflVkReader *r, VkPhysicalDeviceTileShadingPropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderPassTileShadingCreateInfoQCOM(VflVkWriter *w, const VkRenderPassTileShadingCreateInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkRenderPassTileShadingCreateInfoQCOM(VflVkReader *r, VkRenderPassTileShadingCreateInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerTileBeginInfoQCOM(VflVkWriter *w, const VkPerTileBeginInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerTileBeginInfoQCOM(VflVkReader *r, VkPerTileBeginInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerTileEndInfoQCOM(VflVkWriter *w, const VkPerTileEndInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerTileEndInfoQCOM(VflVkReader *r, VkPerTileEndInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDispatchTileInfoQCOM(VflVkWriter *w, const VkDispatchTileInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDispatchTileInfoQCOM(VflVkReader *r, VkDispatchTileInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapLayeredPropertiesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE(VflVkWriter *w, const VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE(VflVkReader *r, VkPhysicalDeviceFragmentDensityMapLayeredFeaturesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPipelineFragmentDensityMapLayeredCreateInfoVALVE(VflVkWriter *w, const VkPipelineFragmentDensityMapLayeredCreateInfoVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPipelineFragmentDensityMapLayeredCreateInfoVALVE(VflVkReader *r, VkPipelineFragmentDensityMapLayeredCreateInfoVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSetPresentConfigNV(VflVkWriter *w, const VkSetPresentConfigNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSetPresentConfigNV(VflVkReader *r, VkSetPresentConfigNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePresentMeteringFeaturesNV(VflVkWriter *w, const VkPhysicalDevicePresentMeteringFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePresentMeteringFeaturesNV(VflVkReader *r, VkPhysicalDevicePresentMeteringFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalComputeQueueDeviceCreateInfoNV(VflVkWriter *w, const VkExternalComputeQueueDeviceCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalComputeQueueDeviceCreateInfoNV(VflVkReader *r, VkExternalComputeQueueDeviceCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalComputeQueueCreateInfoNV(VflVkWriter *w, const VkExternalComputeQueueCreateInfoNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalComputeQueueCreateInfoNV(VflVkReader *r, VkExternalComputeQueueCreateInfoNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalComputeQueueDataParamsNV(VflVkWriter *w, const VkExternalComputeQueueDataParamsNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalComputeQueueDataParamsNV(VflVkReader *r, VkExternalComputeQueueDataParamsNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalComputeQueuePropertiesNV(VflVkWriter *w, const VkPhysicalDeviceExternalComputeQueuePropertiesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalComputeQueuePropertiesNV(VflVkReader *r, VkPhysicalDeviceExternalComputeQueuePropertiesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderUniformBufferUnsizedArrayFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE(VflVkWriter *w, const VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE(VflVkReader *r, VkPhysicalDeviceShaderMixedFloatDotProductFeaturesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT(VflVkWriter *w, const VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT(VflVkReader *r, VkPhysicalDevicePrimitiveRestartIndexFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceFormatPackFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceFormatPackFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceFormatPackFeaturesARM(VflVkReader *r, VkPhysicalDeviceFormatPackFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceThrottleHintFeaturesSEC(VflVkWriter *w, const VkPhysicalDeviceThrottleHintFeaturesSEC *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceThrottleHintFeaturesSEC(VflVkReader *r, VkPhysicalDeviceThrottleHintFeaturesSEC *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkThrottleHintSubmitInfoSEC(VflVkWriter *w, const VkThrottleHintSubmitInfoSEC *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkThrottleHintSubmitInfoSEC(VflVkReader *r, VkThrottleHintSubmitInfoSEC *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorDescriptionARM(VflVkWriter *w, const VkTensorDescriptionARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dimensionCount); vfl_vk_w_u32(w, _n); if (_n && s->pDimensions) vfl_vk_w_bytes(w, s->pDimensions, _n * (uint32_t)sizeof(*s->pDimensions)); }
    { uint32_t _n = (uint32_t)(s->dimensionCount); vfl_vk_w_u32(w, _n); if (_n && s->pStrides) vfl_vk_w_bytes(w, s->pStrides, _n * (uint32_t)sizeof(*s->pStrides)); }
}

static void vfl_vk_unpack_VkTensorDescriptionARM(VflVkReader *r, VkTensorDescriptionARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDimensions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDimensions)); s->pDimensions = _p; } else s->pDimensions = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pStrides)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pStrides)); s->pStrides = _p; } else s->pStrides = NULL; }
}
static void vfl_vk_pack_VkTensorCreateInfoARM(VflVkWriter *w, const VkTensorCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->queueFamilyIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pQueueFamilyIndices) vfl_vk_w_bytes(w, s->pQueueFamilyIndices, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); }
}

static void vfl_vk_unpack_VkTensorCreateInfoARM(VflVkReader *r, VkTensorCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pQueueFamilyIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pQueueFamilyIndices)); s->pQueueFamilyIndices = _p; } else s->pQueueFamilyIndices = NULL; }
}
static void vfl_vk_pack_VkTensorViewCreateInfoARM(VflVkWriter *w, const VkTensorViewCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorViewCreateInfoARM(VflVkReader *r, VkTensorViewCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorMemoryRequirementsInfoARM(VflVkWriter *w, const VkTensorMemoryRequirementsInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorMemoryRequirementsInfoARM(VflVkReader *r, VkTensorMemoryRequirementsInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindTensorMemoryInfoARM(VflVkWriter *w, const VkBindTensorMemoryInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindTensorMemoryInfoARM(VflVkReader *r, VkBindTensorMemoryInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkWriteDescriptorSetTensorARM(VflVkWriter *w, const VkWriteDescriptorSetTensorARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->tensorViewCount); vfl_vk_w_u32(w, _n); if (_n && s->pTensorViews) vfl_vk_w_bytes(w, s->pTensorViews, _n * (uint32_t)sizeof(*s->pTensorViews)); }
}

static void vfl_vk_unpack_VkWriteDescriptorSetTensorARM(VflVkReader *r, VkWriteDescriptorSetTensorARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTensorViews)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTensorViews)); s->pTensorViews = _p; } else s->pTensorViews = NULL; }
}
static void vfl_vk_pack_VkTensorFormatPropertiesARM(VflVkWriter *w, const VkTensorFormatPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorFormatPropertiesARM(VflVkReader *r, VkTensorFormatPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTensorPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceTensorPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTensorPropertiesARM(VflVkReader *r, VkPhysicalDeviceTensorPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorMemoryBarrierARM(VflVkWriter *w, const VkTensorMemoryBarrierARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorMemoryBarrierARM(VflVkReader *r, VkTensorMemoryBarrierARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorDependencyInfoARM(VflVkWriter *w, const VkTensorDependencyInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->tensorMemoryBarrierCount); vfl_vk_w_u32(w, _n); if (_n && s->pTensorMemoryBarriers) vfl_vk_w_bytes(w, s->pTensorMemoryBarriers, _n * (uint32_t)sizeof(*s->pTensorMemoryBarriers)); }
}

static void vfl_vk_unpack_VkTensorDependencyInfoARM(VflVkReader *r, VkTensorDependencyInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTensorMemoryBarriers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTensorMemoryBarriers)); s->pTensorMemoryBarriers = _p; } else s->pTensorMemoryBarriers = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceTensorFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceTensorFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTensorFeaturesARM(VflVkReader *r, VkPhysicalDeviceTensorFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceTensorMemoryRequirementsARM(VflVkWriter *w, const VkDeviceTensorMemoryRequirementsARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDeviceTensorMemoryRequirementsARM(VflVkReader *r, VkDeviceTensorMemoryRequirementsARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkCopyTensorInfoARM(VflVkWriter *w, const VkCopyTensorInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyTensorInfoARM(VflVkReader *r, VkCopyTensorInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkTensorCopyARM(VflVkWriter *w, const VkTensorCopyARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dimensionCount); vfl_vk_w_u32(w, _n); if (_n && s->pSrcOffset) vfl_vk_w_bytes(w, s->pSrcOffset, _n * (uint32_t)sizeof(*s->pSrcOffset)); }
    { uint32_t _n = (uint32_t)(s->dimensionCount); vfl_vk_w_u32(w, _n); if (_n && s->pDstOffset) vfl_vk_w_bytes(w, s->pDstOffset, _n * (uint32_t)sizeof(*s->pDstOffset)); }
    { uint32_t _n = (uint32_t)(s->dimensionCount); vfl_vk_w_u32(w, _n); if (_n && s->pExtent) vfl_vk_w_bytes(w, s->pExtent, _n * (uint32_t)sizeof(*s->pExtent)); }
}

static void vfl_vk_unpack_VkTensorCopyARM(VflVkReader *r, VkTensorCopyARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pSrcOffset)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pSrcOffset)); s->pSrcOffset = _p; } else s->pSrcOffset = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pDstOffset)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pDstOffset)); s->pDstOffset = _p; } else s->pDstOffset = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pExtent)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pExtent)); s->pExtent = _p; } else s->pExtent = NULL; }
}
static void vfl_vk_pack_VkMemoryDedicatedAllocateInfoTensorARM(VflVkWriter *w, const VkMemoryDedicatedAllocateInfoTensorARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryDedicatedAllocateInfoTensorARM(VflVkReader *r, VkMemoryDedicatedAllocateInfoTensorARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorBufferTensorPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceDescriptorBufferTensorPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorBufferTensorPropertiesARM(VflVkReader *r, VkPhysicalDeviceDescriptorBufferTensorPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorBufferTensorFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceDescriptorBufferTensorFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorBufferTensorFeaturesARM(VflVkReader *r, VkPhysicalDeviceDescriptorBufferTensorFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorCaptureDescriptorDataInfoARM(VflVkWriter *w, const VkTensorCaptureDescriptorDataInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorCaptureDescriptorDataInfoARM(VflVkReader *r, VkTensorCaptureDescriptorDataInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkTensorViewCaptureDescriptorDataInfoARM(VflVkWriter *w, const VkTensorViewCaptureDescriptorDataInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTensorViewCaptureDescriptorDataInfoARM(VflVkReader *r, VkTensorViewCaptureDescriptorDataInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorGetTensorInfoARM(VflVkWriter *w, const VkDescriptorGetTensorInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorGetTensorInfoARM(VflVkReader *r, VkDescriptorGetTensorInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkFrameBoundaryTensorsARM(VflVkWriter *w, const VkFrameBoundaryTensorsARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->tensorCount); vfl_vk_w_u32(w, _n); if (_n && s->pTensors) vfl_vk_w_bytes(w, s->pTensors, _n * (uint32_t)sizeof(*s->pTensors)); }
}

static void vfl_vk_unpack_VkFrameBoundaryTensorsARM(VflVkReader *r, VkFrameBoundaryTensorsARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pTensors)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pTensors)); s->pTensors = _p; } else s->pTensors = NULL; }
}
static void vfl_vk_pack_VkPhysicalDeviceExternalTensorInfoARM(VflVkWriter *w, const VkPhysicalDeviceExternalTensorInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalTensorInfoARM(VflVkReader *r, VkPhysicalDeviceExternalTensorInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkExternalTensorPropertiesARM(VflVkWriter *w, const VkExternalTensorPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalTensorPropertiesARM(VflVkReader *r, VkExternalTensorPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkExternalMemoryTensorCreateInfoARM(VflVkWriter *w, const VkExternalMemoryTensorCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkExternalMemoryTensorCreateInfoARM(VflVkReader *r, VkExternalMemoryTensorCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderFloat8FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderFloat8FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderFloat8FeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderFloat8FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDataGraphFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceDataGraphFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDataGraphFeaturesARM(VflVkReader *r, VkPhysicalDeviceDataGraphFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM(VflVkWriter *w, const VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM(VflVkReader *r, VkDataGraphPipelineConstantTensorSemiStructuredSparsityInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineConstantARM(VflVkWriter *w, const VkDataGraphPipelineConstantARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDataGraphPipelineConstantARM(VflVkReader *r, VkDataGraphPipelineConstantARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDataGraphPipelineResourceInfoARM(VflVkWriter *w, const VkDataGraphPipelineResourceInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineResourceInfoARM(VflVkReader *r, VkDataGraphPipelineResourceInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineResourceInfoImageLayoutARM(VflVkWriter *w, const VkDataGraphPipelineResourceInfoImageLayoutARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineResourceInfoImageLayoutARM(VflVkReader *r, VkDataGraphPipelineResourceInfoImageLayoutARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineCompilerControlCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineCompilerControlCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pVendorOptions ? (uint32_t)strlen((const char*)s->pVendorOptions) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pVendorOptions, _n); }
}

static void vfl_vk_unpack_VkDataGraphPipelineCompilerControlCreateInfoARM(VflVkReader *r, VkDataGraphPipelineCompilerControlCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pVendorOptions = _p; } else s->pVendorOptions = NULL; }
}
static void vfl_vk_pack_VkDataGraphPipelineCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->resourceInfoCount); vfl_vk_w_u32(w, _n); if (_n && s->pResourceInfos) vfl_vk_w_bytes(w, s->pResourceInfos, _n * (uint32_t)sizeof(*s->pResourceInfos)); }
}

static void vfl_vk_unpack_VkDataGraphPipelineCreateInfoARM(VflVkReader *r, VkDataGraphPipelineCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pResourceInfos)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pResourceInfos)); s->pResourceInfos = _p; } else s->pResourceInfos = NULL; }
}
static void vfl_vk_pack_VkDataGraphPipelineShaderModuleCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineShaderModuleCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = s->pName ? (uint32_t)strlen((const char*)s->pName) + 1 : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pName, _n); }
    vfl_vk_w_u32(w, 0);
    { uint32_t _n = (uint32_t)(s->constantCount); vfl_vk_w_u32(w, _n); if (_n && s->pConstants) vfl_vk_w_bytes(w, s->pConstants, _n * (uint32_t)sizeof(*s->pConstants)); }
}

static void vfl_vk_unpack_VkDataGraphPipelineShaderModuleCreateInfoARM(VflVkReader *r, VkDataGraphPipelineShaderModuleCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->pName = _p; } else s->pName = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pConstants)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pConstants)); s->pConstants = _p; } else s->pConstants = NULL; }
}
static void vfl_vk_pack_VkDataGraphPipelineSessionCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineSessionCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineSessionCreateInfoARM(VflVkReader *r, VkDataGraphPipelineSessionCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineSessionBindPointRequirementsInfoARM(VflVkWriter *w, const VkDataGraphPipelineSessionBindPointRequirementsInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineSessionBindPointRequirementsInfoARM(VflVkReader *r, VkDataGraphPipelineSessionBindPointRequirementsInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineSessionBindPointRequirementARM(VflVkWriter *w, const VkDataGraphPipelineSessionBindPointRequirementARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineSessionBindPointRequirementARM(VflVkReader *r, VkDataGraphPipelineSessionBindPointRequirementARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineSessionMemoryRequirementsInfoARM(VflVkWriter *w, const VkDataGraphPipelineSessionMemoryRequirementsInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineSessionMemoryRequirementsInfoARM(VflVkReader *r, VkDataGraphPipelineSessionMemoryRequirementsInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindDataGraphPipelineSessionMemoryInfoARM(VflVkWriter *w, const VkBindDataGraphPipelineSessionMemoryInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindDataGraphPipelineSessionMemoryInfoARM(VflVkReader *r, VkBindDataGraphPipelineSessionMemoryInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineInfoARM(VflVkWriter *w, const VkDataGraphPipelineInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineInfoARM(VflVkReader *r, VkDataGraphPipelineInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelinePropertyQueryResultARM(VflVkWriter *w, const VkDataGraphPipelinePropertyQueryResultARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->dataSize); vfl_vk_w_u32(w, _n); if (_n && s->pData) vfl_vk_w_bytes(w, s->pData, _n * (uint32_t)sizeof(*s->pData)); }
}

static void vfl_vk_unpack_VkDataGraphPipelinePropertyQueryResultARM(VflVkReader *r, VkDataGraphPipelinePropertyQueryResultARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pData)); s->pData = _p; } else s->pData = NULL; }
}
static void vfl_vk_pack_VkDataGraphPipelineIdentifierCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineIdentifierCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->identifierSize); vfl_vk_w_u32(w, _n); if (_n && s->pIdentifier) vfl_vk_w_bytes(w, s->pIdentifier, _n * (uint32_t)sizeof(*s->pIdentifier)); }
}

static void vfl_vk_unpack_VkDataGraphPipelineIdentifierCreateInfoARM(VflVkReader *r, VkDataGraphPipelineIdentifierCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pIdentifier)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pIdentifier)); s->pIdentifier = _p; } else s->pIdentifier = NULL; }
}
static void vfl_vk_pack_VkDataGraphPipelineDispatchInfoARM(VflVkWriter *w, const VkDataGraphPipelineDispatchInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineDispatchInfoARM(VflVkReader *r, VkDataGraphPipelineDispatchInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDataGraphProcessingEngineARM(VflVkWriter *w, const VkPhysicalDeviceDataGraphProcessingEngineARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDataGraphProcessingEngineARM(VflVkReader *r, VkPhysicalDeviceDataGraphProcessingEngineARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkPhysicalDeviceDataGraphOperationSupportARM(VflVkWriter *w, const VkPhysicalDeviceDataGraphOperationSupportARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkPhysicalDeviceDataGraphOperationSupportARM(VflVkReader *r, VkPhysicalDeviceDataGraphOperationSupportARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyDataGraphPropertiesARM(VflVkWriter *w, const VkQueueFamilyDataGraphPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyDataGraphPropertiesARM(VflVkReader *r, VkQueueFamilyDataGraphPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM(VflVkWriter *w, const VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM(VflVkReader *r, VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueueFamilyDataGraphProcessingEnginePropertiesARM(VflVkWriter *w, const VkQueueFamilyDataGraphProcessingEnginePropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyDataGraphProcessingEnginePropertiesARM(VflVkReader *r, VkQueueFamilyDataGraphProcessingEnginePropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphProcessingEngineCreateInfoARM(VflVkWriter *w, const VkDataGraphProcessingEngineCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->processingEngineCount); vfl_vk_w_u32(w, _n); if (_n && s->pProcessingEngines) vfl_vk_w_bytes(w, s->pProcessingEngines, _n * (uint32_t)sizeof(*s->pProcessingEngines)); }
}

static void vfl_vk_unpack_VkDataGraphProcessingEngineCreateInfoARM(VflVkReader *r, VkDataGraphProcessingEngineCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pProcessingEngines)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pProcessingEngines)); s->pProcessingEngines = _p; } else s->pProcessingEngines = NULL; }
}
static void vfl_vk_pack_VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC(VflVkWriter *w, const VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC(VflVkReader *r, VkPhysicalDevicePipelineCacheIncrementalModeFeaturesSEC *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineBuiltinModelCreateInfoQCOM(VflVkWriter *w, const VkDataGraphPipelineBuiltinModelCreateInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDataGraphPipelineBuiltinModelCreateInfoQCOM(VflVkReader *r, VkDataGraphPipelineBuiltinModelCreateInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceDataGraphModelFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceDataGraphModelFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDataGraphModelFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceDataGraphModelFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderUntypedPointersFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderUntypedPointersFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderUntypedPointersFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderUntypedPointersFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE(VflVkWriter *w, const VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE(VflVkReader *r, VkPhysicalDeviceVideoEncodeRgbConversionFeaturesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeRgbConversionCapabilitiesVALVE(VflVkWriter *w, const VkVideoEncodeRgbConversionCapabilitiesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeRgbConversionCapabilitiesVALVE(VflVkReader *r, VkVideoEncodeRgbConversionCapabilitiesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeProfileRgbConversionInfoVALVE(VflVkWriter *w, const VkVideoEncodeProfileRgbConversionInfoVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeProfileRgbConversionInfoVALVE(VflVkReader *r, VkVideoEncodeProfileRgbConversionInfoVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkVideoEncodeSessionRgbConversionCreateInfoVALVE(VflVkWriter *w, const VkVideoEncodeSessionRgbConversionCreateInfoVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkVideoEncodeSessionRgbConversionCreateInfoVALVE(VflVkReader *r, VkVideoEncodeSessionRgbConversionCreateInfoVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShader64BitIndexingFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShader64BitIndexingFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShader64BitIndexingFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShader64BitIndexingFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerfHintInfoQCOM(VflVkWriter *w, const VkPerfHintInfoQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerfHintInfoQCOM(VflVkReader *r, VkPerfHintInfoQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceQueuePerfHintFeaturesQCOM(VflVkWriter *w, const VkPhysicalDeviceQueuePerfHintFeaturesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceQueuePerfHintFeaturesQCOM(VflVkReader *r, VkPhysicalDeviceQueuePerfHintFeaturesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceQueuePerfHintPropertiesQCOM(VflVkWriter *w, const VkPhysicalDeviceQueuePerfHintPropertiesQCOM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceQueuePerfHintPropertiesQCOM(VflVkReader *r, VkPhysicalDeviceQueuePerfHintPropertiesQCOM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePerformanceCountersByRegionFeaturesARM(VflVkWriter *w, const VkPhysicalDevicePerformanceCountersByRegionFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePerformanceCountersByRegionFeaturesARM(VflVkReader *r, VkPhysicalDevicePerformanceCountersByRegionFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDevicePerformanceCountersByRegionPropertiesARM(VflVkWriter *w, const VkPhysicalDevicePerformanceCountersByRegionPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDevicePerformanceCountersByRegionPropertiesARM(VflVkReader *r, VkPhysicalDevicePerformanceCountersByRegionPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceCounterARM(VflVkWriter *w, const VkPerformanceCounterARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceCounterARM(VflVkReader *r, VkPerformanceCounterARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPerformanceCounterDescriptionARM(VflVkWriter *w, const VkPerformanceCounterDescriptionARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPerformanceCounterDescriptionARM(VflVkReader *r, VkPerformanceCounterDescriptionARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkRenderPassPerformanceCountersByRegionBeginInfoARM(VflVkWriter *w, const VkRenderPassPerformanceCountersByRegionBeginInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->counterAddressCount); vfl_vk_w_u32(w, _n); if (_n && s->pCounterAddresses) vfl_vk_w_bytes(w, s->pCounterAddresses, _n * (uint32_t)sizeof(*s->pCounterAddresses)); }
    { uint32_t _n = (uint32_t)(s->counterIndexCount); vfl_vk_w_u32(w, _n); if (_n && s->pCounterIndices) vfl_vk_w_bytes(w, s->pCounterIndices, _n * (uint32_t)sizeof(*s->pCounterIndices)); }
}

static void vfl_vk_unpack_VkRenderPassPerformanceCountersByRegionBeginInfoARM(VflVkReader *r, VkRenderPassPerformanceCountersByRegionBeginInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCounterAddresses)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCounterAddresses)); s->pCounterAddresses = _p; } else s->pCounterAddresses = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pCounterIndices)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCounterIndices)); s->pCounterIndices = _p; } else s->pCounterIndices = NULL; }
}
static void vfl_vk_pack_VkComputeOccupancyPriorityParametersNV(VflVkWriter *w, const VkComputeOccupancyPriorityParametersNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkComputeOccupancyPriorityParametersNV(VflVkReader *r, VkComputeOccupancyPriorityParametersNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV(VflVkWriter *w, const VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV(VflVkReader *r, VkPhysicalDeviceComputeOccupancyPriorityFeaturesNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderLongVectorFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderLongVectorFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderLongVectorFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderLongVectorFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderLongVectorPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderLongVectorPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderLongVectorPropertiesEXT(VflVkReader *r, VkPhysicalDeviceShaderLongVectorPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT(VflVkReader *r, VkPhysicalDeviceTextureCompressionASTC3DFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderSubgroupPartitionedFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkHostAddressRangeEXT(VflVkWriter *w, const VkHostAddressRangeEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->size); vfl_vk_w_u32(w, _n); if (_n && s->address) vfl_vk_w_bytes(w, s->address, _n * (uint32_t)sizeof(*s->address)); }
}

static void vfl_vk_unpack_VkHostAddressRangeEXT(VflVkReader *r, VkHostAddressRangeEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->address)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->address)); s->address = _p; } else s->address = NULL; }
}
static void vfl_vk_pack_VkHostAddressRangeConstEXT(VflVkWriter *w, const VkHostAddressRangeConstEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    { uint32_t _n = (uint32_t)(s->size); vfl_vk_w_u32(w, _n); if (_n && s->address) vfl_vk_w_bytes(w, s->address, _n * (uint32_t)sizeof(*s->address)); }
}

static void vfl_vk_unpack_VkHostAddressRangeConstEXT(VflVkReader *r, VkHostAddressRangeConstEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->address)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->address)); s->address = _p; } else s->address = NULL; }
}
static void vfl_vk_pack_VkTexelBufferDescriptorInfoEXT(VflVkWriter *w, const VkTexelBufferDescriptorInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkTexelBufferDescriptorInfoEXT(VflVkReader *r, VkTexelBufferDescriptorInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageDescriptorInfoEXT(VflVkWriter *w, const VkImageDescriptorInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkImageDescriptorInfoEXT(VflVkReader *r, VkImageDescriptorInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkResourceDescriptorInfoEXT(VflVkWriter *w, const VkResourceDescriptorInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkResourceDescriptorInfoEXT(VflVkReader *r, VkResourceDescriptorInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindHeapInfoEXT(VflVkWriter *w, const VkBindHeapInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindHeapInfoEXT(VflVkReader *r, VkBindHeapInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPushDataInfoEXT(VflVkWriter *w, const VkPushDataInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPushDataInfoEXT(VflVkReader *r, VkPushDataInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDescriptorMappingSourceConstantOffsetEXT(VflVkWriter *w, const VkDescriptorMappingSourceConstantOffsetEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDescriptorMappingSourceConstantOffsetEXT(VflVkReader *r, VkDescriptorMappingSourceConstantOffsetEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDescriptorMappingSourcePushIndexEXT(VflVkWriter *w, const VkDescriptorMappingSourcePushIndexEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDescriptorMappingSourcePushIndexEXT(VflVkReader *r, VkDescriptorMappingSourcePushIndexEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDescriptorMappingSourceIndirectIndexEXT(VflVkWriter *w, const VkDescriptorMappingSourceIndirectIndexEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDescriptorMappingSourceIndirectIndexEXT(VflVkReader *r, VkDescriptorMappingSourceIndirectIndexEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDescriptorMappingSourceIndirectIndexArrayEXT(VflVkWriter *w, const VkDescriptorMappingSourceIndirectIndexArrayEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDescriptorMappingSourceIndirectIndexArrayEXT(VflVkReader *r, VkDescriptorMappingSourceIndirectIndexArrayEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDescriptorMappingSourceHeapDataEXT(VflVkWriter *w, const VkDescriptorMappingSourceHeapDataEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorMappingSourceHeapDataEXT(VflVkReader *r, VkDescriptorMappingSourceHeapDataEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorMappingSourceShaderRecordIndexEXT(VflVkWriter *w, const VkDescriptorMappingSourceShaderRecordIndexEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkDescriptorMappingSourceShaderRecordIndexEXT(VflVkReader *r, VkDescriptorMappingSourceShaderRecordIndexEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkDescriptorMappingSourceIndirectAddressEXT(VflVkWriter *w, const VkDescriptorMappingSourceIndirectAddressEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDescriptorMappingSourceIndirectAddressEXT(VflVkReader *r, VkDescriptorMappingSourceIndirectAddressEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDescriptorSetAndBindingMappingEXT(VflVkWriter *w, const VkDescriptorSetAndBindingMappingEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDescriptorSetAndBindingMappingEXT(VflVkReader *r, VkDescriptorSetAndBindingMappingEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkShaderDescriptorSetAndBindingMappingInfoEXT(VflVkWriter *w, const VkShaderDescriptorSetAndBindingMappingInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->mappingCount); vfl_vk_w_u32(w, _n); if (_n && s->pMappings) vfl_vk_w_bytes(w, s->pMappings, _n * (uint32_t)sizeof(*s->pMappings)); }
}

static void vfl_vk_unpack_VkShaderDescriptorSetAndBindingMappingInfoEXT(VflVkReader *r, VkShaderDescriptorSetAndBindingMappingInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pMappings)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pMappings)); s->pMappings = _p; } else s->pMappings = NULL; }
}
static void vfl_vk_pack_VkSamplerCustomBorderColorIndexCreateInfoEXT(VflVkWriter *w, const VkSamplerCustomBorderColorIndexCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSamplerCustomBorderColorIndexCreateInfoEXT(VflVkReader *r, VkSamplerCustomBorderColorIndexCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkOpaqueCaptureDataCreateInfoEXT(VflVkWriter *w, const VkOpaqueCaptureDataCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkOpaqueCaptureDataCreateInfoEXT(VflVkReader *r, VkOpaqueCaptureDataCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkIndirectCommandsLayoutPushDataTokenNV(VflVkWriter *w, const VkIndirectCommandsLayoutPushDataTokenNV *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkIndirectCommandsLayoutPushDataTokenNV(VflVkReader *r, VkIndirectCommandsLayoutPushDataTokenNV *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkSubsampledImageFormatPropertiesEXT(VflVkWriter *w, const VkSubsampledImageFormatPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkSubsampledImageFormatPropertiesEXT(VflVkReader *r, VkSubsampledImageFormatPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSplitBarrierFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderSplitBarrierFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSplitBarrierFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderSplitBarrierFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderSplitBarrierPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderSplitBarrierPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderSplitBarrierPropertiesEXT(VflVkReader *r, VkPhysicalDeviceShaderSplitBarrierPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorHeapFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceDescriptorHeapFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorHeapFeaturesEXT(VflVkReader *r, VkPhysicalDeviceDescriptorHeapFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorHeapPropertiesEXT(VflVkWriter *w, const VkPhysicalDeviceDescriptorHeapPropertiesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorHeapPropertiesEXT(VflVkReader *r, VkPhysicalDeviceDescriptorHeapPropertiesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCommandBufferInheritanceDescriptorHeapInfoEXT(VflVkWriter *w, const VkCommandBufferInheritanceDescriptorHeapInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    vfl_vk_w_u32(w, 0);
    vfl_vk_w_u32(w, 0);
}

static void vfl_vk_unpack_VkCommandBufferInheritanceDescriptorHeapInfoEXT(VflVkReader *r, VkCommandBufferInheritanceDescriptorHeapInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }
}
static void vfl_vk_pack_VkPhysicalDeviceDescriptorHeapTensorPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceDescriptorHeapTensorPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDescriptorHeapTensorPropertiesARM(VflVkReader *r, VkPhysicalDeviceDescriptorHeapTensorPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderInstrumentationFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceShaderInstrumentationFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderInstrumentationFeaturesARM(VflVkReader *r, VkPhysicalDeviceShaderInstrumentationFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderInstrumentationPropertiesARM(VflVkWriter *w, const VkPhysicalDeviceShaderInstrumentationPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderInstrumentationPropertiesARM(VflVkReader *r, VkPhysicalDeviceShaderInstrumentationPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkShaderInstrumentationCreateInfoARM(VflVkWriter *w, const VkShaderInstrumentationCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkShaderInstrumentationCreateInfoARM(VflVkReader *r, VkShaderInstrumentationCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkShaderInstrumentationMetricDescriptionARM(VflVkWriter *w, const VkShaderInstrumentationMetricDescriptionARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkShaderInstrumentationMetricDescriptionARM(VflVkReader *r, VkShaderInstrumentationMetricDescriptionARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkShaderInstrumentationMetricDataHeaderARM(VflVkWriter *w, const VkShaderInstrumentationMetricDataHeaderARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkShaderInstrumentationMetricDataHeaderARM(VflVkReader *r, VkShaderInstrumentationMetricDataHeaderARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceAddressRangeKHR(VflVkWriter *w, const VkDeviceAddressRangeKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceAddressRangeKHR(VflVkReader *r, VkDeviceAddressRangeKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceAddressRangeEXT(VflVkWriter *w, const VkDeviceAddressRangeEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDeviceAddressRangeEXT(VflVkReader *r, VkDeviceAddressRangeEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkDeviceMemoryCopyKHR(VflVkWriter *w, const VkDeviceMemoryCopyKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceMemoryCopyKHR(VflVkReader *r, VkDeviceMemoryCopyKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyDeviceMemoryInfoKHR(VflVkWriter *w, const VkCopyDeviceMemoryInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyDeviceMemoryInfoKHR(VflVkReader *r, VkCopyDeviceMemoryInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkDeviceMemoryImageCopyKHR(VflVkWriter *w, const VkDeviceMemoryImageCopyKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDeviceMemoryImageCopyKHR(VflVkReader *r, VkDeviceMemoryImageCopyKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkCopyDeviceMemoryImageInfoKHR(VflVkWriter *w, const VkCopyDeviceMemoryImageInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->regionCount); vfl_vk_w_u32(w, _n); if (_n && s->pRegions) vfl_vk_w_bytes(w, s->pRegions, _n * (uint32_t)sizeof(*s->pRegions)); }
}

static void vfl_vk_unpack_VkCopyDeviceMemoryImageInfoKHR(VflVkReader *r, VkCopyDeviceMemoryImageInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pRegions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pRegions)); s->pRegions = _p; } else s->pRegions = NULL; }
}
static void vfl_vk_pack_VkMemoryRangeBarriersInfoKHR(VflVkWriter *w, const VkMemoryRangeBarriersInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->memoryRangeBarrierCount); vfl_vk_w_u32(w, _n); if (_n && s->pMemoryRangeBarriers) vfl_vk_w_bytes(w, s->pMemoryRangeBarriers, _n * (uint32_t)sizeof(*s->pMemoryRangeBarriers)); }
}

static void vfl_vk_unpack_VkMemoryRangeBarriersInfoKHR(VflVkReader *r, VkMemoryRangeBarriersInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pMemoryRangeBarriers)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pMemoryRangeBarriers)); s->pMemoryRangeBarriers = _p; } else s->pMemoryRangeBarriers = NULL; }
}
static void vfl_vk_pack_VkMemoryRangeBarrierKHR(VflVkWriter *w, const VkMemoryRangeBarrierKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryRangeBarrierKHR(VflVkReader *r, VkMemoryRangeBarrierKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR(VflVkReader *r, VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT(VflVkReader *r, VkPhysicalDeviceVertexAddressBindingUnrestrictedFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkConditionalRenderingBeginInfo2EXT(VflVkWriter *w, const VkConditionalRenderingBeginInfo2EXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkConditionalRenderingBeginInfo2EXT(VflVkReader *r, VkConditionalRenderingBeginInfo2EXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkAccelerationStructureCreateInfo2KHR(VflVkWriter *w, const VkAccelerationStructureCreateInfo2KHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkAccelerationStructureCreateInfo2KHR(VflVkReader *r, VkAccelerationStructureCreateInfo2KHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindIndexBuffer3InfoKHR(VflVkWriter *w, const VkBindIndexBuffer3InfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindIndexBuffer3InfoKHR(VflVkReader *r, VkBindIndexBuffer3InfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindVertexBuffer3InfoKHR(VflVkWriter *w, const VkBindVertexBuffer3InfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindVertexBuffer3InfoKHR(VflVkReader *r, VkBindVertexBuffer3InfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrawIndirect2InfoKHR(VflVkWriter *w, const VkDrawIndirect2InfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDrawIndirect2InfoKHR(VflVkReader *r, VkDrawIndirect2InfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDrawIndirectCount2InfoKHR(VflVkWriter *w, const VkDrawIndirectCount2InfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDrawIndirectCount2InfoKHR(VflVkReader *r, VkDrawIndirectCount2InfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDispatchIndirect2InfoKHR(VflVkWriter *w, const VkDispatchIndirect2InfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDispatchIndirect2InfoKHR(VflVkReader *r, VkDispatchIndirect2InfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBindTransformFeedbackBuffer2InfoEXT(VflVkWriter *w, const VkBindTransformFeedbackBuffer2InfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBindTransformFeedbackBuffer2InfoEXT(VflVkReader *r, VkBindTransformFeedbackBuffer2InfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkMemoryMarkerInfoAMD(VflVkWriter *w, const VkMemoryMarkerInfoAMD *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkMemoryMarkerInfoAMD(VflVkReader *r, VkMemoryMarkerInfoAMD *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderConstantDataFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderConstantDataFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderConstantDataFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderConstantDataFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderAbortFeaturesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderAbortFeaturesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderAbortFeaturesKHR(VflVkReader *r, VkPhysicalDeviceShaderAbortFeaturesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderAbortPropertiesKHR(VflVkWriter *w, const VkPhysicalDeviceShaderAbortPropertiesKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderAbortPropertiesKHR(VflVkReader *r, VkPhysicalDeviceShaderAbortPropertiesKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDeviceFaultShaderAbortMessageInfoKHR(VflVkWriter *w, const VkDeviceFaultShaderAbortMessageInfoKHR *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->messageDataSize); vfl_vk_w_u32(w, _n); if (_n && s->pMessageData) vfl_vk_w_bytes(w, s->pMessageData, _n * (uint32_t)sizeof(*s->pMessageData)); }
}

static void vfl_vk_unpack_VkDeviceFaultShaderAbortMessageInfoKHR(VflVkReader *r, VkDeviceFaultShaderAbortMessageInfoKHR *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pMessageData)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pMessageData)); s->pMessageData = _p; } else s->pMessageData = NULL; }
}
static void vfl_vk_pack_VkDataGraphTOSANameQualityARM(VflVkWriter *w, const VkDataGraphTOSANameQualityARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
}

static void vfl_vk_unpack_VkDataGraphTOSANameQualityARM(VflVkReader *r, VkDataGraphTOSANameQualityARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
}
static void vfl_vk_pack_VkQueueFamilyDataGraphTOSAPropertiesARM(VflVkWriter *w, const VkQueueFamilyDataGraphTOSAPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->profileCount); vfl_vk_w_u32(w, _n); if (_n && s->pProfiles) vfl_vk_w_bytes(w, s->pProfiles, _n * (uint32_t)sizeof(*s->pProfiles)); }
    { uint32_t _n = (uint32_t)(s->extensionCount); vfl_vk_w_u32(w, _n); if (_n && s->pExtensions) vfl_vk_w_bytes(w, s->pExtensions, _n * (uint32_t)sizeof(*s->pExtensions)); }
}

static void vfl_vk_unpack_VkQueueFamilyDataGraphTOSAPropertiesARM(VflVkReader *r, VkQueueFamilyDataGraphTOSAPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pProfiles)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pProfiles)); s->pProfiles = _p; } else s->pProfiles = NULL; }
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pExtensions)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pExtensions)); s->pExtensions = _p; } else s->pExtensions = NULL; }
}
static void vfl_vk_pack_VkDataGraphPipelineSingleNodeConnectionARM(VflVkWriter *w, const VkDataGraphPipelineSingleNodeConnectionARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineSingleNodeConnectionARM(VflVkReader *r, VkDataGraphPipelineSingleNodeConnectionARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM(VflVkReader *r, VkPhysicalDeviceDataGraphOpticalFlowFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkQueueFamilyDataGraphOpticalFlowPropertiesARM(VflVkWriter *w, const VkQueueFamilyDataGraphOpticalFlowPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkQueueFamilyDataGraphOpticalFlowPropertiesARM(VflVkReader *r, VkQueueFamilyDataGraphOpticalFlowPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphOpticalFlowImageFormatInfoARM(VflVkWriter *w, const VkDataGraphOpticalFlowImageFormatInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphOpticalFlowImageFormatInfoARM(VflVkReader *r, VkDataGraphOpticalFlowImageFormatInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphOpticalFlowImageFormatPropertiesARM(VflVkWriter *w, const VkDataGraphOpticalFlowImageFormatPropertiesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphOpticalFlowImageFormatPropertiesARM(VflVkReader *r, VkDataGraphOpticalFlowImageFormatPropertiesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineSingleNodeCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineSingleNodeCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
    { uint32_t _n = (uint32_t)(s->connectionCount); vfl_vk_w_u32(w, _n); if (_n && s->pConnections) vfl_vk_w_bytes(w, s->pConnections, _n * (uint32_t)sizeof(*s->pConnections)); }
}

static void vfl_vk_unpack_VkDataGraphPipelineSingleNodeCreateInfoARM(VflVkReader *r, VkDataGraphPipelineSingleNodeCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n) { void *_p = malloc(_n * sizeof(*s->pConnections)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pConnections)); s->pConnections = _p; } else s->pConnections = NULL; }
}
static void vfl_vk_pack_VkDataGraphPipelineOpticalFlowCreateInfoARM(VflVkWriter *w, const VkDataGraphPipelineOpticalFlowCreateInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineOpticalFlowCreateInfoARM(VflVkReader *r, VkDataGraphPipelineOpticalFlowCreateInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkDataGraphPipelineOpticalFlowDispatchInfoARM(VflVkWriter *w, const VkDataGraphPipelineOpticalFlowDispatchInfoARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkDataGraphPipelineOpticalFlowDispatchInfoARM(VflVkReader *r, VkDataGraphPipelineOpticalFlowDispatchInfoARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceImageTilingControlFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceImageTilingControlFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceImageTilingControlFeaturesEXT(VflVkReader *r, VkPhysicalDeviceImageTilingControlFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkImageTilingControlCreateInfoEXT(VflVkWriter *w, const VkImageTilingControlCreateInfoEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkImageTilingControlCreateInfoEXT(VflVkReader *r, VkImageTilingControlCreateInfoEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT(VflVkReader *r, VkPhysicalDeviceShaderOCPMicroscalingTypesFeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE(VflVkWriter *w, const VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE(VflVkReader *r, VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentFeaturesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE(VflVkWriter *w, const VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE(VflVkReader *r, VkPhysicalDeviceBufferDeviceAddressAllocationAlignmentPropertiesVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkBufferDeviceAddressAlignmentAllocateInfoVALVE(VflVkWriter *w, const VkBufferDeviceAddressAlignmentAllocateInfoVALVE *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkBufferDeviceAddressAlignmentAllocateInfoVALVE(VflVkReader *r, VkBufferDeviceAddressAlignmentAllocateInfoVALVE *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceInfoPropertiesINTEL(VflVkWriter *w, const VkPhysicalDeviceInfoPropertiesINTEL *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceInfoPropertiesINTEL(VflVkReader *r, VkPhysicalDeviceInfoPropertiesINTEL *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM(VflVkWriter *w, const VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM(VflVkReader *r, VkPhysicalDeviceCooperativeMatrixLayoutsFeaturesARM *s) {
    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));
    s->pNext = vfl_vk_unpack_pnext(r);
}
static void vfl_vk_pack_VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT(VflVkWriter *w, const VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT *s) {
    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));
    vfl_vk_pack_pnext(w, s->pNext);
}

static void vfl_vk_unpack_VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT(VflVkReader *r, VkPhysicalDeviceExternalSemaphoreDrmSyncobjFeaturesEXT *s) {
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
