#!/bin/sh
cd /home/test/mesa-25.0.7 || exit 1
python3 - <<'PY'
p='src/gallium/drivers/zink/zink_bo.c'
s=open(p).read()
if '[ZINK_BO]' not in s:
    old='''bo_create_internal(struct zink_screen *screen,
                   uint64_t size,
                   unsigned alignment,
                   enum zink_heap heap,
                   unsigned mem_type_idx,
                   unsigned flags,
                   const void *pNext)
{'''
    assert old in s
    s=s.replace(old, old+'''
   fprintf(stderr, "[ZINK_BO] size=%llu heap=%u type=%u ret=%p\\n",
           (unsigned long long)size, heap, mem_type_idx, __builtin_return_address(0));''',1)
    open(p,'w').write(s)
print('patched')
PY
ninja -C build src/gallium/targets/osmesa/libOSMesa.so.8.0.0 2>&1 | tail -5
