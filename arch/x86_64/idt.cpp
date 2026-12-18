#include <cstdint>
#include "idt.hpp"

static IDTEntry idt[256];

void idt_set_gate(uint8_t vector, void *handler) {
    auto address = (uint64_t)handler;

    idt[vector].offset_low = address & 0xFFFF;
    idt[vector].offset_mid = (address >> 16) & 0xFFFF;
    idt[vector].offset_high = (address >> 32) & 0xFFFFFFFF;

    idt[vector].selector = 0x08;
    idt[vector].ist = 0;
    idt[vector].type_attr = 0x8E;
    idt[vector].reserved = 0;
}

void idt_init() {
    IDTR idtr;

    idtr.limit = sizeof(idt) - 1;
    idtr.base = (uint64_t)idt;

    //yeah this is ugly
    //TODO: refactor this for the love of god
    idt_set_gate(0, reinterpret_cast<void*>(isr0));
    idt_set_gate(1, reinterpret_cast<void*>(isr1));
    idt_set_gate(2, reinterpret_cast<void*>(isr2));
    idt_set_gate(3, reinterpret_cast<void*>(isr3));
    idt_set_gate(4, reinterpret_cast<void*>(isr4));
    idt_set_gate(5, reinterpret_cast<void*>(isr5));
    idt_set_gate(6, reinterpret_cast<void*>(isr6));
    idt_set_gate(7, reinterpret_cast<void*>(isr7));
    idt_set_gate(8, reinterpret_cast<void*>(isr8));
    idt_set_gate(9, reinterpret_cast<void*>(isr9));
    idt_set_gate(10, reinterpret_cast<void*>(isr10));
    idt_set_gate(11, reinterpret_cast<void*>(isr11));
    idt_set_gate(12, reinterpret_cast<void*>(isr12));
    idt_set_gate(13, reinterpret_cast<void*>(isr13));
    idt_set_gate(14, reinterpret_cast<void*>(isr14));
    idt_set_gate(16, reinterpret_cast<void*>(isr16));
    idt_set_gate(17, reinterpret_cast<void*>(isr17));
    idt_set_gate(18, reinterpret_cast<void*>(isr18));
    idt_set_gate(19, reinterpret_cast<void*>(isr19));
    idt_set_gate(20, reinterpret_cast<void*>(isr20));
    idt_set_gate(21, reinterpret_cast<void*>(isr21));
    idt_set_gate(28, reinterpret_cast<void*>(isr28));
    idt_set_gate(29, reinterpret_cast<void*>(isr29));
    idt_set_gate(30, reinterpret_cast<void*>(isr30));

    idt_load(&idtr);
}

char* int_as_string(uint64_t num) {   //temporary function for writing integers.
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

char* int_as_hex(uint64_t num) {  //same as int_as_string, just in hexadecimal.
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

void print_cstring(const char* message, int& vga_spot) {    //same as int_as_string, temporary vga printing function that needs to be removed later.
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

    uint64_t cr0, cr2, cr3, cr4;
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

void handle_process_crash(InterruptFrame& frame) {

    uint8_t cpl = frame.cs & 0x3;

    if (cpl == 0) { //if it's a kernel error, then panic.
        panic(frame);
    }

    //TODO: Terminate the offending process.
}

void handle_overflow(InterruptFrame& frame) {
    uint8_t cpl = frame.cs & 0x3;

    if (cpl == 0) { //if it's a kernel error, then panic.
        panic(frame);
    }

    //TODO: if they handle the exception, send a floating point exception to the process(probably SIGFPE, make it linux compatible so I don't have to make a cross-compiler).
    //else, Terminate the offending process.
}

extern "C" void interrupt_handler(InterruptFrame* frame)
{
    const auto vector = static_cast<IDTVector>(frame->vector);

    switch (vector) {
        case IDTVector::DIVIDE_BY_ZERO:
        case IDTVector::BOUND_RANGE:
        case IDTVector::INVALID_OPCODE:
        case IDTVector::GENERAL_PROTECTION:
        case IDTVector::x87_FPE:
        case IDTVector::ALIGNMENT_CHECK:
        case IDTVector::SIMD_FPE:
        case IDTVector::CONTROL_PROTECTION:
            handle_process_crash(*frame);
            break;
        case IDTVector::OVERFLOW:
            break;
        default:
            panic(*frame);
    }
}