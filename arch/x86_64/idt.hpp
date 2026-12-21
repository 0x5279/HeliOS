//
// Created by megag on 12/17/26.
//
#pragma once

#include <cstdint>

#ifndef HELIOS_IDT_HPP
#define HELIOS_IDT_HPP

enum class IDTVector {
    DIVIDE_BY_ZERO = 0,
    DEBUG = 1,
    NON_MASKABLE_INTERRUPT = 2,
    BREAKPOINT = 3,
    OVERFLOW = 4,
    BOUND_RANGE = 5,
    INVALID_OPCODE = 6,
    DEVICE_NOT_AVAILABLE = 7,
    DOUBLE_FAULT = 8,
    COPROCESSOR_SEGMENT_OVERRUN = 9,
    INVALID_TSS = 10,
    SEGMENT_NOT_PRESENT = 11,
    STACK_SEGMENT_FAULT = 12,
    GENERAL_PROTECTION = 13,
    PAGE_FAULT = 14,
    x87_FPE = 16,
    ALIGNMENT_CHECK = 17,
    MACHINE_CHECK = 18,
    SIMD_FPE = 19,
    VIRTUALIZATION_ERROR = 20,
    CONTROL_PROTECTION = 21,
    HYPERVISOR_INJECTION = 28,
    VMM_COMMUNICATION = 29,
    SECURITY_EXCEPTION = 30,
    KEYBOARD_INTERRUPT = 33,
};

struct IDTEntry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attr;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t reserved;
} __attribute__((packed));

struct IDTR {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

struct InterruptFrame {
    uint64_t r15;
    uint64_t r14;
    uint64_t r13;
    uint64_t r12;
    uint64_t r11;
    uint64_t r10;
    uint64_t r9;
    uint64_t r8;
    uint64_t rdi;
    uint64_t rsi;
    uint64_t rbp;
    uint64_t rdx;
    uint64_t rcx;
    uint64_t rbx;
    uint64_t rax;

    uint64_t vector;
    uint64_t error_code;

    uint64_t rflags;
    uint64_t cs;
    uint64_t rip;

};

void idt_init();
void idt_set_gate(uint8_t vector, void* handler);

extern "C" void idt_load(IDTR* idtr);
extern "C" void interrupt_handler(InterruptFrame* frame);

//exceptions
extern "C" void isr0();
extern "C" void isr1();
extern "C" void isr2();
extern "C" void isr3();
extern "C" void isr4();
extern "C" void isr5();
extern "C" void isr6();
extern "C" void isr7();
extern "C" void isr8();
extern "C" void isr9();
extern "C" void isr10();
extern "C" void isr11();
extern "C" void isr12();
extern "C" void isr13();
extern "C" void isr14();
extern "C" void isr16();
extern "C" void isr17();
extern "C" void isr18();
extern "C" void isr19();
extern "C" void isr20();
extern "C" void isr21();
extern "C" void isr28();
extern "C" void isr29();
extern "C" void isr30();
extern "C" void keyboard_isr();

#endif //HELIOS_IDT_HPP
