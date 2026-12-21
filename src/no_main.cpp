#include <cstddef>
// g++ -O2 -nostdlib -fno-stack-protector no_main.cpp -o no_main
extern "C" void _start() {
    static constexpr char msg[] = "Hello, World!\n";

    long ret = 1; // __NR_write
    asm volatile(
        "syscall"
        : "+a"(ret)
        : "D"(1), "S"(msg), "d"(sizeof(msg) - 1)
        : "rcx", "r11", "memory"
    );

    ret = 60; // __NR_exit
    long status = 0;
    asm volatile(
        "syscall"
        : "+a"(ret)
        : "D"(status)
        : "rcx", "r11", "memory"
    );

    __builtin_unreachable();
}
