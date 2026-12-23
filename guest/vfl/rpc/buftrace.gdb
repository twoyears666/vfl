set pagination off
set breakpoint pending on
b vkCreateBuffer
commands
silent
printf "[BUF] size=%llu usage=%u\n", *(unsigned long long *)($x1 + 24), *(unsigned int *)($x1 + 48)
continue
end
b vkAllocateMemory
commands
silent
printf "[ALLOC] size=%llu idx=%u\n", *(unsigned long long *)($x1 + 24), *(unsigned int *)($x1 + 24)
continue
end
run
