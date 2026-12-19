#include <cstdint>

#include "idt.hpp"
#include "../../kernel/kernelutils.hpp"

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