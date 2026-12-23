#!/bin/sh
cd /home/test/vk2 || exit 1
python3 - <<'PY'
p='vk_gen_codec.c'
s=open(p).read()
if '#include <stdio.h>' not in s:
    s='#include <stdio.h>\n'+s
old='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0; if (_n) { void *_p = malloc(_n * sizeof(*s->pCopySrcLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); s->pCopySrcLayouts = _p; } else s->pCopySrcLayouts = NULL; }'''
new='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0;
      fprintf(stderr, "[HIC] s=%p src c=%u n=%u\\n", (void*)s, s->copySrcLayoutCount, _n);
      if (_n) { void *_p = malloc(_n * sizeof(*s->pCopySrcLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); s->pCopySrcLayouts = _p; } else s->pCopySrcLayouts = NULL; }'''
n=s.count(old); s=s.replace(old,new)
old2='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0; if (_n) { void *_p = malloc(_n * sizeof(*s->pCopyDstLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); s->pCopyDstLayouts = _p; } else s->pCopyDstLayouts = NULL; }'''
new2='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0;
      fprintf(stderr, "[HIC] s=%p dst c=%u n=%u\\n", (void*)s, s->copyDstLayoutCount, _n);
      if (_n) { void *_p = malloc(_n * sizeof(*s->pCopyDstLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); s->pCopyDstLayouts = _p; } else s->pCopyDstLayouts = NULL; }'''
n2=s.count(old2); s=s.replace(old2,new2)
old3='''    { uint32_t _n = s->pCopySrcLayouts ? (uint32_t)(s->copySrcLayoutCount) : 0; vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pCopySrcLayouts, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); }'''
new3='''    { uint32_t _n = s->pCopySrcLayouts ? (uint32_t)(s->copySrcLayoutCount) : 0;
      fprintf(stderr, "[HICPK] s=%p ptr=%p c=%u n=%u\\n", (void*)s, (void*)s->pCopySrcLayouts, s->copySrcLayoutCount, _n);
      vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->pCopySrcLayouts, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); }'''
n3=s.count(old3); s=s.replace(old3,new3)
open(p,'w').write(s)
print('patched', n, n2, n3)
PY
gcc -shared -fPIC -O2 -Wl,-Bsymbolic -o libvulkan_vfl.so libvulkan_vfl.c vfl_vk_rpc_client.c vk_handle_map.c vk_gen_stubs.c -ldl 2>&1 | head -3
echo BUILD=$?
