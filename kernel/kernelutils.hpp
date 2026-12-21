#pragma once

#include <cstdint>
#include "../arch/x86_64/idt.hpp"

inline void outb(uint16_t port, uint8_t value) {
    asm volatile(
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );
}

inline uint8_t inb(uint16_t port) {
    uint8_t result;
    asm volatile(
        "inb %1, %0"
        : "=a"(result)
        : "Nd"(port)
    );
    return result;
}

inline char* int_as_string(uint64_t num) {   //temporary function for writing integers.
                                    //TODO: remove ts </3
    static char buffer[32];
    static char reversed_buffer[32];
    int index = 0;

    do {
        reversed_buffer[index++] = '0' + (num % 10);
        num /= 10;
    }while (num != 0 && index < 31);

    for (int i = index; i > 0; i--) {
        buffer[index - i] = reversed_buffer[i - 1];
    }

    buffer[index] = '\0';

    return buffer;
}

inline char* int_as_hex(uint64_t num) {  //same as int_as_string, just in hexadecimal.
    static char buffer[32];
    static char reversed_buffer[32];

    int index = 0;
    do {
        int digit = num % 16;
        num /= 16;
        if (digit < 10) {
            reversed_buffer[index] = '0' + digit;
        }else {
            reversed_buffer[index] = 'A' + digit - 10;
        }
        index++;
    }while (index < 16);

    reversed_buffer[index++] = 'x';
    reversed_buffer[index++] = '0';

    for (int i = index; i > 0; i--) {
        buffer[index - i] = reversed_buffer[i - 1];
    }

    buffer[index] = '\0';

    return buffer;
}

inline void print_cstring(const char* message, int& vga_spot) {    //same as int_as_string, temporary vga printing function that needs to be removed later.
    volatile auto* vga =
        reinterpret_cast<volatile uint16_t*>(0xB8000);

    int i = 0;
    int vga_offset = 0;

    while (message[i] != '\0') {
        if (message[i] == '\n') {
            vga_spot = (vga_spot/80) + 1;
            vga_spot *= 80;

            vga_offset = 0;
        }else {
            if (vga_spot + vga_offset >= 2000) {return;}    //quick vga bounds check

            vga[vga_offset + vga_spot] = message[i] | (0x07 << 8);
            vga_offset++;
        }
        i++;
    }

    vga_spot += vga_offset;
}

static void panic(InterruptFrame& frame) {
    asm volatile ("cli");

    int vga_spot = 0;

    volatile auto* vga =
        reinterpret_cast<volatile uint16_t*>(0xB8000);

    for (int i = 0; i < 2000; i++) {
        vga[i] = ' ' | (0x07 << 8);;
    }

    const char* message = "Kernel Panic!\n\nDiagnostics:\nVector Code: ";
    const char* code = int_as_string(frame.vector);

    print_cstring(message, vga_spot);
    print_cstring(code, vga_spot);

    switch (static_cast<IDTVector>(frame.vector)) {
        case IDTVector::DIVIDE_BY_ZERO:
            print_cstring(" (Divide By Zero)\n", vga_spot);
            break;
        case IDTVector::DEBUG:
            print_cstring(" (Debug)\n", vga_spot);
            break;
        case IDTVector::NON_MASKABLE_INTERRUPT:
            print_cstring(" (Non-Maskable Interrupt)\n", vga_spot);
            break;
        case IDTVector::BREAKPOINT:
            print_cstring(" (Breakpoint)\n", vga_spot);
            break;
        case IDTVector::OVERFLOW:
            print_cstring(" (Overflow)\n", vga_spot);
            break;
        case IDTVector::BOUND_RANGE:
            print_cstring(" (Bound Range Exceeded)\n", vga_spot);
            break;
        case IDTVector::INVALID_OPCODE:
            print_cstring(" (Invalid Opcode)\n", vga_spot);
            break;
        case IDTVector::DEVICE_NOT_AVAILABLE:
            print_cstring(" (Device Not Available)\n", vga_spot);
            break;
        case IDTVector::DOUBLE_FAULT:
            print_cstring(" (Double Fault)\n", vga_spot);
            break;
        case IDTVector::COPROCESSOR_SEGMENT_OVERRUN:
            print_cstring(" (Coprocessor Segment Overrun)\n", vga_spot);
            break;
        case IDTVector::INVALID_TSS:
            print_cstring(" (Invalid TSS)\n", vga_spot);
            break;
        case IDTVector::SEGMENT_NOT_PRESENT:
            print_cstring(" (Segment Not Present)\n", vga_spot);
            break;
        case IDTVector::STACK_SEGMENT_FAULT:
            print_cstring(" (Stack Segment Fault)\n", vga_spot);
            break;
        case IDTVector::GENERAL_PROTECTION:
            print_cstring(" (General Protection Fault)\n", vga_spot);
            break;
        case IDTVector::PAGE_FAULT:
            print_cstring(" (Page Fault)\n", vga_spot);
            break;
        case IDTVector::MACHINE_CHECK:
            print_cstring(" (Machine Check)\n", vga_spot);
            break;
        case IDTVector::SECURITY_EXCEPTION:
            print_cstring(" (Security Exception)\n", vga_spot);
            break;
        default:
            print_cstring(" (Undefined interrupt, fatal by default)\n", vga_spot);
            break;
    }

    uint64_t cr0;
    uint64_t cr2;
    uint64_t cr3;
    uint64_t cr4;
    asm volatile ("mov %%cr0, %0" : "=r"(cr0));
    asm volatile ("mov %%cr2, %0" : "=r"(cr2));
    asm volatile ("mov %%cr3, %0" : "=r"(cr3));
    asm volatile ("mov %%cr4, %0" : "=r"(cr4));

    const char* error_code = int_as_hex(frame.error_code);
    print_cstring("Error Code:  ", vga_spot);
    print_cstring(error_code, vga_spot);
    print_cstring("  CR0: ", vga_spot);
    print_cstring(int_as_hex(cr0), vga_spot);
    print_cstring("\n", vga_spot);

    const char* rflags = int_as_hex(frame.rflags);
    print_cstring("rflags:      ", vga_spot);
    print_cstring(rflags, vga_spot);
    print_cstring("  CR2: ", vga_spot);
    print_cstring(int_as_hex(cr2), vga_spot);
    print_cstring("\n", vga_spot);

    const char* rip = int_as_hex(frame.rip);
    print_cstring("rip:         ", vga_spot);
    print_cstring(rip, vga_spot);
    print_cstring("  CR3: ", vga_spot);
    print_cstring(int_as_hex(cr3), vga_spot);
    print_cstring("\n", vga_spot);

    const char* cs = int_as_hex(frame.cs);
    print_cstring("cs:          ", vga_spot);
    print_cstring(cs, vga_spot);
    print_cstring("  CR4: ", vga_spot);
    print_cstring(int_as_hex(cr4), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("\nRegisters:\n", vga_spot);

    print_cstring("rax: ", vga_spot);
    print_cstring(int_as_hex(frame.rax), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("rbx: ", vga_spot);
    print_cstring(int_as_hex(frame.rbx), vga_spot);
    print_cstring("        If you believe this to be an OS error:", vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("rcx: ", vga_spot);
    print_cstring(int_as_hex(frame.rcx), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("rdx: ", vga_spot);
    print_cstring(int_as_hex(frame.rdx), vga_spot);
    print_cstring("        First, send a picture or text copy of this", vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("rbp: ", vga_spot);
    print_cstring(int_as_hex(frame.rbp), vga_spot);
    print_cstring("          screen to the developer.", vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("rdi: ", vga_spot);
    print_cstring(int_as_hex(frame.rdi), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("rsi: ", vga_spot);
    print_cstring(int_as_hex(frame.rsi), vga_spot);
    print_cstring("        If you can figure out anything about it on", vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r8:  ", vga_spot);
    print_cstring(int_as_hex(frame.r8), vga_spot);
    print_cstring("          your own, then please send what you find,", vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r9:  ", vga_spot);
    print_cstring(int_as_hex(frame.r9), vga_spot);
    print_cstring("          too.", vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r10: ", vga_spot);
    print_cstring(int_as_hex(frame.r10), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r11: ", vga_spot);
    print_cstring(int_as_hex(frame.r11), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r12: ", vga_spot);
    print_cstring(int_as_hex(frame.r12), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r13: ", vga_spot);
    print_cstring(int_as_hex(frame.r13), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r14: ", vga_spot);
    print_cstring(int_as_hex(frame.r14), vga_spot);
    print_cstring("\n", vga_spot);

    print_cstring("r15: ", vga_spot);
    print_cstring(int_as_hex(frame.r15), vga_spot);
    print_cstring("\n", vga_spot);

    while (true) {
        asm volatile ("hlt");
    }
}

static void io_wait() {
    outb(0x80, 0);
}

static void pic_remap() {
    outb(0x20, 0x11); io_wait(); // Initialize master
    outb(0xA0, 0x11); io_wait(); // Initialize slave
    outb(0x21, 0x20); io_wait(); // Master vectors 0x20–0x27
    outb(0xA1, 0x28); io_wait(); // Slave vectors 0x28-0x2F
    outb(0x21, 0x04); io_wait(); // Slave on master IRQ2
    outb(0xA1, 0x02); io_wait(); // Slave cascade identity
    outb(0x21, 0x01); io_wait(); // 8086 mode
    outb(0xA1, 0x01); io_wait();
    outb(0x21, 0xFF);            // Mask all master IRQs
    outb(0xA1, 0xFF);            // Mask all slave IRQs
}

static void shut_down() {
    while (true) asm volatile ("hlt");
}