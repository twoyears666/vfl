/* 描述符更新模板 pData 重建：guest 句柄 → host 句柄。
 * guest 传 VK_NULL_HANDLE 的必填字段（buffer/imageView/bufferView）用 host 侧
 * 一次性创建的哑对象替换，避免 MoltenVK 解引用 NULL 导致 VMM 崩溃；
 * 非零 guest 句柄若镜像查不到（映射失败），返回 -1 让调用方跳过这次更新。
 */
typedef struct { uint32_t type, count, offset, stride; } VflHostDescEntry;
typedef struct { uint64_t id; uint32_t count; VflHostDescEntry e[16]; } VflHostDescTmpl;
static VflHostDescTmpl g_vfl_desc_tmpl[256];
static uint32_t g_vfl_desc_tmpl_n;
static VkBuffer g_dummy_buf = VK_NULL_HANDLE;
static VkDeviceMemory g_dummy_buf_mem = VK_NULL_HANDLE;
static VkBufferView g_dummy_buf_view = VK_NULL_HANDLE;
static VkImageView g_dummy_img_view = VK_NULL_HANDLE;
static VkDeviceMemory g_dummy_img_mem = VK_NULL_HANDLE;
static VkSampler g_dummy_sampler = VK_NULL_HANDLE;
static int g_dummy_ready = 0;

void VFLVkForgetDescriptorTemplate(uint64_t id) {
    for (uint32_t i = 0; i < g_vfl_desc_tmpl_n; ++i)
        if (g_vfl_desc_tmpl[i].id == id) {
            g_vfl_desc_tmpl[i] = g_vfl_desc_tmpl[--g_vfl_desc_tmpl_n];
            return;
        }
}

static int vfl_desc_dummy_init(void) {
    if (g_dummy_ready) return g_dummy_buf != VK_NULL_HANDLE;
    g_dummy_ready = 1;
    VkDevice dev = VFLVkHostDevice();
    VkPhysicalDevice pd = VFLVkHostPhysical();
    if (!dev || !pd) return 0;
    VkPhysicalDeviceMemoryProperties mp;
    memset(&mp, 0, sizeof(mp));
    void *fn_mp = VFLVkGenLookup("vkGetPhysicalDeviceMemoryProperties");
    if (fn_mp) ((void(*)(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties*))fn_mp)(pd, &mp);
    uint32_t mtype = 0;
    for (uint32_t i = 0; i < mp.memoryTypeCount; ++i)
        if (mp.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) { mtype = i; break; }

    VkBufferCreateInfo bci;
    memset(&bci, 0, sizeof(bci));
    bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bci.size = 4096;
    bci.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT |
                VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    void *fn_cb = VFLVkGenLookup("vkCreateBuffer");
    void *fn_ab = VFLVkGenLookup("vkAllocateMemory");
    void *fn_bb = VFLVkGenLookup("vkBindBufferMemory");
    if (!fn_cb || !fn_ab || !fn_bb) return 0;
    if (((VkResult(*)(VkDevice, const VkBufferCreateInfo*, const void*, VkBuffer*))fn_cb)(
            dev, &bci, NULL, &g_dummy_buf) != VK_SUCCESS) return 0;
    VkMemoryRequirements req; memset(&req, 0, sizeof(req));
    void *fn_bmr = VFLVkGenLookup("vkGetBufferMemoryRequirements");
    if (fn_bmr) ((void(*)(VkDevice, VkBuffer, VkMemoryRequirements*))fn_bmr)(dev, g_dummy_buf, &req);
    VkMemoryAllocateInfo mai; memset(&mai, 0, sizeof(mai));
    mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    mai.allocationSize = req.size ? req.size : 4096;
    mai.memoryTypeIndex = mtype;
    if (((VkResult(*)(VkDevice, const VkMemoryAllocateInfo*, const void*, VkDeviceMemory*))fn_ab)(
            dev, &mai, NULL, &g_dummy_buf_mem) != VK_SUCCESS) return 0;
    ((VkResult(*)(VkDevice, VkBuffer, VkDeviceMemory, VkDeviceSize))fn_bb)(
        dev, g_dummy_buf, g_dummy_buf_mem, 0);
    void *fn_cbv = VFLVkGenLookup("vkCreateBufferView");
    if (fn_cbv) {
        VkBufferViewCreateInfo bvi; memset(&bvi, 0, sizeof(bvi));
        bvi.sType = VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO;
        bvi.buffer = g_dummy_buf; bvi.format = VK_FORMAT_R32_UINT; bvi.range = 256;
        ((VkResult(*)(VkDevice, const VkBufferViewCreateInfo*, const void*, VkBufferView*))fn_cbv)(
            dev, &bvi, NULL, &g_dummy_buf_view);
    }
    /* 1x1 哑图像 + 视图 */
    VkImageCreateInfo ici; memset(&ici, 0, sizeof(ici));
    ici.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    ici.imageType = VK_IMAGE_TYPE_2D;
    ici.format = VK_FORMAT_R8G8B8A8_UNORM;
    ici.extent = (VkExtent3D){1, 1, 1};
    ici.mipLevels = 1; ici.arrayLayers = 1; ici.samples = VK_SAMPLE_COUNT_1_BIT;
    ici.tiling = VK_IMAGE_TILING_OPTIMAL;
    ici.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    ici.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    void *fn_ci = VFLVkGenLookup("vkCreateImage");
    void *fn_iv = VFLVkGenLookup("vkCreateImageView");
    void *fn_cs = VFLVkGenLookup("vkCreateSampler");
    if (fn_ci && fn_iv) {
        VkImage img = VK_NULL_HANDLE;
        if (((VkResult(*)(VkDevice, const VkImageCreateInfo*, const void*, VkImage*))fn_ci)(
                dev, &ici, NULL, &img) == VK_SUCCESS) {
            void *fn_imr = VFLVkGenLookup("vkGetImageMemoryRequirements");
            VkMemoryRequirements ireq; memset(&ireq, 0, sizeof(ireq));
            if (fn_imr) ((void(*)(VkDevice, VkImage, VkMemoryRequirements*))fn_imr)(dev, img, &ireq);
            VkMemoryAllocateInfo imai; memset(&imai, 0, sizeof(imai));
            imai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            imai.allocationSize = ireq.size ? ireq.size : 4096;
            imai.memoryTypeIndex = mtype;
            if (((VkResult(*)(VkDevice, const VkMemoryAllocateInfo*, const void*, VkDeviceMemory*))fn_ab)(
                    dev, &imai, NULL, &g_dummy_img_mem) == VK_SUCCESS) {
                void *fn_bi = VFLVkGenLookup("vkBindImageMemory");
                if (fn_bi) ((void(*)(VkDevice, VkImage, VkDeviceMemory, VkDeviceSize))fn_bi)(
                    dev, img, g_dummy_img_mem, 0);
                VkImageViewCreateInfo ivi; memset(&ivi, 0, sizeof(ivi));
                ivi.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
                ivi.image = img; ivi.viewType = VK_IMAGE_VIEW_TYPE_2D; ivi.format = ici.format;
                ivi.subresourceRange = (VkImageSubresourceRange){VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
                ((VkResult(*)(VkDevice, const VkImageViewCreateInfo*, const void*, VkImageView*))fn_iv)(
                    dev, &ivi, NULL, &g_dummy_img_view);
            }
        }
    }
    if (fn_cs) {
        VkSamplerCreateInfo sci; memset(&sci, 0, sizeof(sci));
        sci.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        sci.magFilter = VK_FILTER_NEAREST; sci.minFilter = VK_FILTER_NEAREST;
        sci.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        sci.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        sci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        ((VkResult(*)(VkDevice, const VkSamplerCreateInfo*, const void*, VkSampler*))fn_cs)(
            dev, &sci, NULL, &g_dummy_sampler);
    }
    return g_dummy_buf != VK_NULL_HANDLE;
}

static uint32_t vfl_host_desc_elem_size(uint32_t t) {
    switch (t) {
    case VK_DESCRIPTOR_TYPE_SAMPLER: case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
    case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE: case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
    case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT: return 16;
    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC: return 24;
    case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER: return 8;
    case VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK: return 1;
    case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR: case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_NV: return 8;
    default: return 0;
    }
}
void VFLVkRecordDescriptorTemplate(uint64_t id, const VkDescriptorUpdateTemplateCreateInfo *ci) {
    if (!ci || !ci->pDescriptorUpdateEntries || g_vfl_desc_tmpl_n >= 256) return;
    VflHostDescTmpl *t = &g_vfl_desc_tmpl[g_vfl_desc_tmpl_n];
    t->id = id; t->count = ci->descriptorUpdateEntryCount;
    if (t->count > 16) t->count = 16;
    for (uint32_t i = 0; i < t->count; ++i) {
        t->e[i].type = (uint32_t)ci->pDescriptorUpdateEntries[i].descriptorType;
        t->e[i].count = ci->pDescriptorUpdateEntries[i].descriptorCount;
        t->e[i].offset = ci->pDescriptorUpdateEntries[i].offset;
        t->e[i].stride = ci->pDescriptorUpdateEntries[i].stride;
    }
    g_vfl_desc_tmpl_n++;
}
/* MoltenVK 的 VkBuffer/VkImageView/VkSampler 都是堆指针；小于 0x1000 的值
 * 说明 pData 布局（stride/offset/类型）与模板定义不一致，不能传给 MoltenVK。 */
static int vfl_host_handle_plausible(uint64_t h) {
    return h >= 0x10000ULL && h < 0x0001000000000000ULL;
}

static int vfl_host_desc_convert(uint32_t type, uint8_t *elem) {
    switch (type) {
    case VK_DESCRIPTOR_TYPE_SAMPLER: case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
    case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE: case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
    case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT: {
        uint64_t a, b; memcpy(&a, elem, 8); memcpy(&b, elem + 8, 8);
        if (a) { a = VFLVkMirrorGet(a); if (!a) return -1; }
        else if (type == VK_DESCRIPTOR_TYPE_SAMPLER) a = (uint64_t)g_dummy_sampler;
        if (b) { b = VFLVkMirrorGet(b); if (!b) return -1; }
        else if (type != VK_DESCRIPTOR_TYPE_SAMPLER) {
            if (!vfl_desc_dummy_init() || !g_dummy_img_view) return -1;
            b = (uint64_t)g_dummy_img_view;
        }
        if (!vfl_host_handle_plausible(a) || !vfl_host_handle_plausible(b)) {
            if (vfl_hook_logf) vfl_hook_logf("[VFL VK] desc image handle bogus a=%llu b=%llu type=%u",
                (unsigned long long)a, (unsigned long long)b, type);
            return -1;
        }
        memcpy(elem, &a, 8); memcpy(elem + 8, &b, 8); break; }
    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC: {
        uint64_t a; memcpy(&a, elem, 8);
        if (a) { a = VFLVkMirrorGet(a); if (!a) return -1; }
        else {
            if (!vfl_desc_dummy_init()) return -1;
            a = (uint64_t)g_dummy_buf;
            uint64_t range = 0;
            memcpy(&range, elem + 16, 8);
            if (range == ~0ULL || range > 4096) { range = 4096; memcpy(elem + 16, &range, 8); }
        }
        if (!vfl_host_handle_plausible(a)) {
            if (vfl_hook_logf) vfl_hook_logf("[VFL VK] desc buffer handle bogus a=%llu type=%u",
                (unsigned long long)a, type);
            return -1;
        }
        memcpy(elem, &a, 8); break; }
    case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER: {
        uint64_t a; memcpy(&a, elem, 8);
        if (a) { a = VFLVkMirrorGet(a); if (!a) return -1; }
        else {
            if (!vfl_desc_dummy_init() || !g_dummy_buf_view) return -1;
            a = (uint64_t)g_dummy_buf_view;
        }
        if (!vfl_host_handle_plausible(a)) {
            if (vfl_hook_logf) vfl_hook_logf("[VFL VK] desc texel handle bogus a=%llu type=%u",
                (unsigned long long)a, type);
            return -1;
        }
        memcpy(elem, &a, 8); break; }
    default: break;
    }
    return 0;
}
static void *VFLVkBuildDescriptorData(uint64_t id, const uint8_t *blob, uint32_t blobLen) {
    VflHostDescTmpl *t = NULL;
    for (uint32_t i = 0; i < g_vfl_desc_tmpl_n; ++i)
        if (g_vfl_desc_tmpl[i].id == id) { t = &g_vfl_desc_tmpl[i]; break; }
    if (!t || !blob || blobLen < 4) return NULL;
    if (vfl_hook_logf) {
        /* 仅首次记录某一模板的条目布局，帮助定位 pData 错位 */
        static uint64_t logged[64];
        static uint32_t logged_n;
        int seen = 0;
        for (uint32_t k = 0; k < logged_n; ++k) if (logged[k] == id) { seen = 1; break; }
        if (!seen && logged_n < 64) {
            logged[logged_n++] = id;
            for (uint32_t i = 0; i < t->count; ++i)
                vfl_hook_logf("[VFL VK] desc tmpl %llu entry%u type=%u count=%u off=%u stride=%u",
                    (unsigned long long)id, i, t->e[i].type, t->e[i].count,
                    t->e[i].offset, t->e[i].stride);
        }
    }
    uint32_t size = 0;
    for (uint32_t i = 0; i < t->count; ++i) {
        uint32_t esz = vfl_host_desc_elem_size(t->e[i].type);
        uint32_t step = t->e[i].stride ? t->e[i].stride : esz;
        uint32_t end = t->e[i].offset + (esz ? (t->e[i].count - 1) * step + esz : 0);
        if (end > size) size = end;
    }
    if (!size || size > 4u * 1024u * 1024u) return NULL;
    uint8_t *buf = calloc(1, size);
    if (!buf) return NULL;
    uint32_t off = 4;
    for (uint32_t i = 0; i < t->count; ++i) {
        if (off + 4 > blobLen) { free(buf); return NULL; }
        uint32_t n; memcpy(&n, blob + off, 4); off += 4;
        if (n > t->e[i].count) n = t->e[i].count;
        uint32_t esz = vfl_host_desc_elem_size(t->e[i].type);
        uint32_t step = t->e[i].stride ? t->e[i].stride : esz;
        uint32_t bytes = esz ? n * esz : 0;
        if (!bytes) continue;
        if (off + bytes > blobLen) { free(buf); return NULL; }
        uint8_t *dst = buf + t->e[i].offset;
        if (t->e[i].offset + bytes <= size) {
            if (step == esz) memcpy(dst, blob + off, bytes);
            else for (uint32_t k = 0; k < n; ++k) memcpy(dst + k * step, blob + off + k * esz, esz);
            for (uint32_t k = 0; k < n; ++k)
                if (vfl_host_desc_convert(t->e[i].type, dst + k * step) != 0) {
                    if (vfl_hook_logf) vfl_hook_logf(
                        "[VFL VK] desc template convert failed (tmpl=%llu entry=%u type=%u k=%u)",
                        (unsigned long long)id, i, t->e[i].type, k);
                    free(buf); return NULL;
                }
        }
        off += bytes;
    }
    return buf;
}

/* 桌面图像追踪：imageView → image，vkCmdBeginRendering 记录当前 color attachment。
 * host 直接从该 VkImage 读回像素送 App，避免 GPU→guest→vsock→App 的绕路。 */
extern void VFLVkSetLastColorImageId(uint64_t id);
static uint64_t g_vfl_iv_img[256][2];
static uint32_t g_vfl_iv_n = 0;
void VFLVkNoteImageView(uint64_t iv_id, uint64_t img_id) {
    if (!iv_id) return;
    for (uint32_t i = 0; i < g_vfl_iv_n; ++i)
        if (g_vfl_iv_img[i][0] == iv_id) { g_vfl_iv_img[i][1] = img_id; return; }
    if (g_vfl_iv_n < 256) {
        g_vfl_iv_img[g_vfl_iv_n][0] = iv_id;
        g_vfl_iv_img[g_vfl_iv_n++][1] = img_id;
    }
}
uint64_t VFLVkImageViewImage(uint64_t iv_id) {
    for (uint32_t i = 0; i < g_vfl_iv_n; ++i)
        if (g_vfl_iv_img[i][0] == iv_id) return g_vfl_iv_img[i][1];
    return 0;
}
