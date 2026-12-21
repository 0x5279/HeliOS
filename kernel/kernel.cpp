#include <cstdint>

#include "kernelinfo.h"
#include "kernelutils.hpp"
#include "../drivers/keyboard/keyboard.hpp"
#include "../arch/x86_64/idt.hpp"
#include "../drivers/vga/vga.hpp"

using constructor = void (*)();

extern "C" constructor __init_array_start[], __init_array_end[];

extern "C" void run_global_constructors() {
    for (auto p = __init_array_start; p != __init_array_end; ++p) (*p)();
}

extern "C" void kernel_main() {
    idt_init();
    pic_remap();

    outb(0x21, 0xFD);   //enable IRQ1 only

    VGA.put_str("HeliOS version ");
    VGA.put_str(HELIOS_VERSION);
    VGA.put_str(" - Developed by 0x5279\n");

    asm volatile ("sti");

    shut_down();

}
