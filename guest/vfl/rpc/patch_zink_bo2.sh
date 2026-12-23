#!/bin/sh
cd /home/test/mesa-25.0.7 || exit 1
python3 - <<'PY'
p='src/gallium/drivers/zink/zink_bo.c'
s=open(p).read()
old='''   fprintf(stderr, "[ZINK_BO] size=%llu heap=%u type=%u ret=%p\\n",
           (unsigned long long)size, heap, mem_type_idx, __builtin_return_address(0));'''
new='''   fprintf(stderr, "[ZINK_BO] size=%llu heap=%u type=%u align=%u caller1=%p caller2=%p minMapAlign=%zu\\n",
           (unsigned long long)size, heap, mem_type_idx, alignment,
           __builtin_return_address(1), __builtin_return_address(2),
           screen->info.props.limits.minMemoryMapAlignment);'''
assert old in s
s=s.replace(old,new,1)
open(p,'w').write(s)
print('patched2')
PY
ninja -C build src/gallium/targets/osmesa/libOSMesa.so.8.0.0 2>&1 | tail -4
