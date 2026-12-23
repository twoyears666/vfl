set pagination off
set breakpoint pending on
b vkAllocateMemory
commands
silent
printf "[ALLOC] %p\n", *(void **)$x3
continue
end
b vkMapMemory
commands
silent
printf "[MAP] mem=%p\n", (void *)$x1
continue
end
run
