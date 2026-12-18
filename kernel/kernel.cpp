#include <cstdint>
#include "../arch/x86_64/idt.hpp"

extern "C" void kernel_main() {
    idt_init();

    volatile uint16_t* vga = (uint16_t*)0xB8000;

    int garbage = 10 / 0;

    while (true)
    {
        asm volatile ("hlt");
    }

}
