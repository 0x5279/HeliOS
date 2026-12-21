; boot/boot.asm

bits 32

section .multiboot
align 8

header_start:
    dd 0xE85250D6
    dd 0
    dd header_end - header_start
    dd -(0xE85250D6 + 0 + (header_end - header_start))

    ; End tag
    dw 0
    dw 0
    dd 8

header_end:


section .bss
align 4096

; Page tables
pml4:
    resb 4096

pdpt:
    resb 4096

pd:
    resb 4096

; 16 KiB kernel stack
align 16
stack_bottom:
    resb 16384
stack_top:


section .data

align 8

gdt64:
    dq 0x0000000000000000    ; Null descriptor
    dq 0x00AF9A000000FFFF    ; 64-bit code segment
    dq 0x00AF92000000FFFF    ; Data segment

gdt64_end:

gdt64_pointer:
    dw gdt64_end - gdt64 - 1
    dd gdt64


section .text

global _start
extern run_global_constructors
extern kernel_main

_start:

    ; ------------------------------------------------
    ; Set up a temporary 32-bit stack
    ; ------------------------------------------------

    mov esp, stack_top


    ; ------------------------------------------------
    ; Set up identity-mapped page tables
    ;
    ; PML4 -> PDPT -> PD
    ; PD maps the first 2 MiB using a 2 MiB page
    ; ------------------------------------------------

    mov eax, pdpt
    or eax, 0x03
    mov [pml4], eax

    mov eax, pd
    or eax, 0x03
    mov [pdpt], eax

    ; Present + writable + huge page
    mov eax, 0x83
    mov [pd], eax


    ; Load PML4 into CR3
    mov eax, pml4
    mov cr3, eax


    ; ------------------------------------------------
    ; Enable PAE
    ; ------------------------------------------------

    mov eax, cr4
    or eax, 1 << 5
    mov cr4, eax


    ; ------------------------------------------------
    ; Enable Long Mode through EFER
    ; ------------------------------------------------

    mov ecx, 0xC0000080
    rdmsr

    or eax, 1 << 8
    wrmsr


    ; ------------------------------------------------
    ; Enable paging
    ; ------------------------------------------------

    mov eax, cr0
    or eax, 1 << 31
    mov cr0, eax


    ; ------------------------------------------------
    ; Load 64-bit GDT
    ; ------------------------------------------------

    lgdt [gdt64_pointer]


    ; ------------------------------------------------
    ; Far jump into 64-bit mode
    ; ------------------------------------------------

    jmp 0x08:long_mode_start


bits 64

long_mode_start:

    ; Load data segment
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov ss, ax

    ; Set 64-bit stack
    mov rsp, stack_top

    ; Call C++ kernel and constructors for driver objects
    call run_global_constructors
    call kernel_main


.hang:
    cli
    hlt
    jmp .hang


section .note.GNU-stack noalloc noexec nowrite progbits