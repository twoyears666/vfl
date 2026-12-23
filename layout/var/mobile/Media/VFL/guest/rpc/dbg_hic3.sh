#!/bin/sh
cd /home/test/vk2 || exit 1
python3 - <<'PY'
p='vk_gen_codec.c'
s=open(p).read()
old='''    { uint32_t _n = s->pCopySrcLayouts ? (uint32_t)(s->copySrcLayoutCount) : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pCopySrcLayouts, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); }'''
new='''    { uint32_t _n = s->pCopySrcLayouts ? (uint32_t)(s->copySrcLayoutCount) : 0;
      fprintf(stderr, "[HICPK] ptr=%p count=%u n=%u\\n", (void*)s->pCopySrcLayouts, s->copySrcLayoutCount, _n);
      vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pCopySrcLayouts, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); }'''
n=s.count(old); s=s.replace(old,new)
open(p,'w').write(s)
print('pack patched', n)
PY
gcc -shared -fPIC -O2 -Wl,-Bsymbolic -o libvulkan_vfl.so libvulkan_vfl.c vfl_vk_rpc_client.c vk_handle_map.c vk_gen_stubs.c -ldl 2>&1 | head -4
echo BUILD=$?
