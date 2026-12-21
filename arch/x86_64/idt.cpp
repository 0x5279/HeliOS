#include <cstdint>

#include "idt.hpp"
#include "../../kernel/kernelutils.hpp"
#include "../../drivers/keyboard/keyboard.hpp"
#include "../../drivers/vga/vga.hpp"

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

struct IDTGate {
    uint8_t vector;
    void (*handler)();
};

void idt_init() {
    IDTR idtr;

    idtr.limit = sizeof(idt) - 1;
    idtr.base = (uint64_t)idt;

    IDTGate exceptions[] {   // a vector of all the idt exceptions. Makes it look a little cleaner.
        {0, isr0},
        {1, isr1},
        {2, isr2},
        {3, isr3},
        {4, isr4},
        {5, isr5},
        {6, isr6},
        {7, isr7},
        {8, isr8},
        {9, isr9},
        {10, isr10},
        {11, isr11},
        {12, isr12},
        {13, isr13},
        {14, isr14},
        {16, isr16},
        {17, isr17},
        {18, isr18},
        {19, isr19},
        {20, isr20},
        {21, isr21},
        {28, isr28},
        {29, isr29},
        {30, isr30},
    };

    for (auto& exception : exceptions) {
        idt_set_gate(exception.vector, reinterpret_cast<void*>(exception.handler));
    }

    IDTGate interrupts[] {
        {33, keyboard_isr},
    };

    for (auto& interrupt : interrupts) {
        idt_set_gate(interrupt.vector, reinterpret_cast<void*>(interrupt.handler));
    }

    idt_load(&idtr);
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

void handle_keyboard_interrupt(InterruptFrame& frame) {
    Keyboard.push_scancode(inb(0x60));

    outb(0x20, 0x20);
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
        case IDTVector::KEYBOARD_INTERRUPT:
            handle_keyboard_interrupt(*frame);
            break;
        default:
            panic(*frame);
    }
}