#!/bin/sh
cat > /tmp/memtypes.c <<'EOF'
#include <stdio.h>
#include <vulkan/vulkan.h>
int main(void){
  VkInstance i; VkInstanceCreateInfo ci={.sType=VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
  vkCreateInstance(&ci,0,&i);
  uint32_t n=0; vkEnumeratePhysicalDevices(i,&n,0); VkPhysicalDevice pd; vkEnumeratePhysicalDevices(i,&n,&pd);
  VkPhysicalDeviceMemoryProperties mp; vkGetPhysicalDeviceMemoryProperties(pd,&mp);
  printf("heaps=%u types=%u\n",mp.memoryHeapCount,mp.memoryTypeCount);
  for(uint32_t h=0;h<mp.memoryHeapCount;h++) printf("heap %u size=%llu flags=%u\n",h,(unsigned long long)mp.memoryHeaps[h].size,mp.memoryHeaps[h].flags);
  for(uint32_t t=0;t<mp.memoryTypeCount;t++) printf("type %u heap=%u flags=0x%x\n",t,mp.memoryTypes[t].heapIndex,mp.memoryTypes[t].propertyFlags);
}
EOF
gcc -o /tmp/memtypes /tmp/memtypes.c -lvulkan
/tmp/memtypes
