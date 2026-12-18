bits 64

section .text

global idt_load

; exceptions
global isr0
global isr1
global isr2
global isr3
global isr4
global isr5
global isr6
global isr7
global isr8
global isr9
global isr10
global isr13
global isr14
global isr11
global isr12
global isr13
global isr14
global isr16
global isr17
global isr18
global isr19
global isr20
global isr21
global isr28
global isr29
global isr30

extern interrupt_handler

; Load the IDT register
idt_load:
    lidt [rdi]
    ret

; Interrupt vector 0: Divide error
isr0:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 0
    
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

; Interrupt vector 1: Debug Trap
isr1:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 1
    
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

; Interrupt vector 2: Non-Maskable Interrupt
isr2:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 2
    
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

; Interrupt vector 3: Breakpoint
isr3:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 3
    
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

; Interrupt vector 4: Overflow
isr4:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 4
    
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

; Interrupt vector 5: Bound Range Exceeded
isr5:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 5
    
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

; Interrupt vector 6: Invalid Opcode
isr6:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 6
    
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

; Interrupt vector 7: Device Not Available
isr7:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 7
    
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

; Interrupt vector 8: Double Fault
isr8:
    
    ;push the interrupt vector
    push qword 8
    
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

; Interrupt vector 9: Coprocessor Segment Overrun (might be unused)
isr9:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 9
    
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

; Interrupt vector 10: Invalid TSS
isr10:
    
    ;push the interrupt vector
    push qword 10
    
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

; Interrupt vector 11: Segment Not Present
isr11:
    
    ;push the interrupt vector
    push qword 11
    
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

; Interrupt vector 12: Stack-Segment fault
isr12:
    
    ;push the interrupt vector
    push qword 12
    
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

; Interrupt vector 13: General Protection Fault
isr13:
    
    ;push the interrupt vector
    push qword 13
    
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

; Interrupt vector 14: Page Fault
isr14:
    
    ;push the interrupt vector
    push qword 14
    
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

; Interrupt vector 16: x87 Floating Point Error
isr16:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 16
    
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

; Interrupt vector 17: Alignment Check
isr17:
    
    ;push the interrupt vector
    push qword 17
    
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

; Interrupt vector 18: Machine Check
isr18:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 18
    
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

; Interrupt vector 19: SIMD Floating-Point
isr19:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 19
    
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

; Interrupt vector 20: Virtualization Exception
isr20:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 20
    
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

; Interrupt vector 21: Control Protection
isr21:
    
    ;push the interrupt vector
    push qword 21
    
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

; Interrupt vector 28: Hypervisor Injection
isr28:
    ;add dummy error code
push qword 0

;push the interrupt vector
    push qword 28
    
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

; Interrupt vector 29: VIMM Communication
isr29:
    
    ;push the interrupt vector
    push qword 29
    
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

; Interrupt vector 30: Security Exception
isr30:
    
    ;push the interrupt vector
    push qword 30
    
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
