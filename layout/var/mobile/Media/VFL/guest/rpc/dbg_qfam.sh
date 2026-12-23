#!/bin/sh
cd /home/test/vk2 || exit 1
cp vk_gen_stubs.c vk_gen_stubs.c.bak
python3 - <<'PY'
p='vk_gen_stubs.c'
s=open(p).read()
if '#include <stdio.h>' not in s:
    s='#include <stdio.h>\n'+s
old='''    { uint32_t _n = (uint32_t)((*pQueueFamilyPropertyCount)); vfl_vk_w_u32(&w, _n); }'''
new='''    { uint32_t _n = (uint32_t)((*pQueueFamilyPropertyCount)); vfl_vk_w_u32(&w, _n);
      fprintf(stderr, "[GQF] cntptr=%p cnt=%u\\n", (void*)pQueueFamilyPropertyCount, _n); }'''
assert old in s
s=s.replace(old,new,1)
open(p,'w').write(s)
print('dbg patched')
PY
gcc -shared -fPIC -O2 -Wl,-Bsymbolic -o libvulkan_vfl.so libvulkan_vfl.c vfl_vk_rpc_client.c vk_handle_map.c vk_gen_stubs.c -ldl
echo BUILD=$?
