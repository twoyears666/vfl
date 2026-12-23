#!/bin/sh
cd /home/test/vk2 || exit 1
cp vk_gen_codec.c.bak vk_gen_codec.c
python3 - <<'PY'
p='vk_gen_codec.c'
s=open(p).read()
s='#include <stdio.h>\n'+s
old='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0; if (_n) { void *_p = malloc(_n * sizeof(*s->pCopySrcLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); s->pCopySrcLayouts = _p; } else s->pCopySrcLayouts = NULL; }'''
new='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0;
      fprintf(stderr, "[HIC] src count_struct=%u stream_n=%u\\n", s->copySrcLayoutCount, _n);
      if (_n) { void *_p = malloc(_n * sizeof(*s->pCopySrcLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopySrcLayouts)); s->pCopySrcLayouts = _p; } else s->pCopySrcLayouts = NULL; }'''
n=s.count(old)
s=s.replace(old,new)
old2='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0; if (_n) { void *_p = malloc(_n * sizeof(*s->pCopyDstLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); s->pCopyDstLayouts = _p; } else s->pCopyDstLayouts = NULL; }'''
new2='''    { uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0;
      fprintf(stderr, "[HIC] dst count_struct=%u stream_n=%u\\n", s->copyDstLayoutCount, _n);
      if (_n) { void *_p = malloc(_n * sizeof(*s->pCopyDstLayouts)); vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->pCopyDstLayouts)); s->pCopyDstLayouts = _p; } else s->pCopyDstLayouts = NULL; }'''
n2=s.count(old2)
s=s.replace(old2,new2)
open(p,'w').write(s)
print('patched occurrences', n, n2)
PY
gcc -shared -fPIC -O2 -Wl,-Bsymbolic -o libvulkan_vfl.so libvulkan_vfl.c vfl_vk_rpc_client.c vk_handle_map.c vk_gen_stubs.c -ldl 2>&1 | head -4
echo BUILD=$?
