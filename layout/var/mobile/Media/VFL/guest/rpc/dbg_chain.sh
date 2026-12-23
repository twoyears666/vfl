#!/bin/sh
cd /home/test/vk2 || exit 1
python3 - <<'PY'
p='vk_gen_codec.c'
s=open(p).read()
if '#include <stdio.h>' not in s:
    s='#include <stdio.h>\n'+s
old='''        if (cur_orig) {
            uint8_t *p = cur_orig;
            for (int _k = 0; p && _k < 32; ++_k) {'''
new='''        if (cur_orig && i < 3) {
            uint8_t *p = cur_orig;
            fprintf(stderr, "[CHAIN] head=%p st=%u nodes:", (void*)cur_orig, st);
            for (int _k = 0; p && _k < 12; ++_k) { uint32_t ost; memcpy(&ost, p, 4); fprintf(stderr, " %u", ost); memcpy(&p, p + 8, 8); }
            fprintf(stderr, "\\n");
        }
        if (cur_orig) {
            uint8_t *p = cur_orig;
            for (int _k = 0; p && _k < 32; ++_k) {'''
assert old in s
s=s.replace(old,new,1)
open(p,'w').write(s)
print('chain dbg patched')
PY
gcc -shared -fPIC -O2 -Wl,-Bsymbolic -o libvulkan_vfl.so libvulkan_vfl.c vfl_vk_rpc_client.c vk_handle_map.c vk_gen_stubs.c -ldl 2>&1 | head -3
echo BUILD=$?
