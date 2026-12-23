set pagination off
set breakpoint pending on
b vkAllocateMemory
commands
silent
finish
printf "[ALLOC_OUT] %p\n", *(void **)$x3
continue
end
b vkMapMemory
commands
silent
printf "[MAP] mem=%p off=%lld size=%lld\n", (void *)$x1, (long long)$x2, (long long)$x3
continue
end
run
