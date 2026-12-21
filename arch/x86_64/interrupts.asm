bits 64

section .text

global keyboard_isr

extern interrupt_handler

keyboard_isr:

    ;add dummy error code
    push qword 0

    ;push the interrupt vector
    push qword 33

    ; Save general-purpose registers
    push rax
    push rbx
    push rcx
    push rdx
    push rbp
    push rsi
    push rdi
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15

    ; Preserve the stack position
    mov rbx, rsp

    ; Align stack for the C++ call
    and rsp, -16

    mov rdi, rbx
    call interrupt_handler

    ; Restore original stack position
    mov rsp, rbx

    ; Restore registers
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rdi
    pop rsi
    pop rbp
    pop rdx
    pop rcx
    pop rbx
    pop rax

    add rsp, 16
    iretq
