#!/bin/sh
cd /home/test/vk2 || exit 1
python3 - <<'PY'
p='vk_gen_codec.c'
s=open(p).read()
old='''      fprintf(stderr, "[HIC] src count_struct=%u stream_n=%u\\n", s->copySrcLayoutCount, _n);'''
new='''      fprintf(stderr, "[HIC] s=%p src count_struct=%u stream_n=%u\\n", (void*)s, s->copySrcLayoutCount, _n);'''
s=s.replace(old,new)
old2='''      fprintf(stderr, "[HICPK] ptr=%p count=%u n=%u\\n", (void*)s->pCopySrcLayouts, s->copySrcLayoutCount, _n);'''
new2='''      fprintf(stderr, "[HICPK] s=%p ptr=%p count=%u n=%u\\n", (void*)s, (void*)s->pCopySrcLayouts, s->copySrcLayoutCount, _n);'''
s=s.replace(old2,new2)
open(p,'w').write(s)
print('addr prints patched')
PY
gcc -shared -fPIC -O2 -Wl,-Bsymbolic -o libvulkan_vfl.so libvulkan_vfl.c vfl_vk_rpc_client.c vk_handle_map.c vk_gen_stubs.c -ldl 2>&1 | head -3
echo BUILD=$?
