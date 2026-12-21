cmake_minimum_required(VERSION 3.20)

project(HeliOS LANGUAGES C CXX ASM_NASM)

enable_language(ASM_NASM)

set(CMAKE_CXX_STANDARD 20)

add_executable(kernel.elf
        boot/boot.asm
        kernel/kernel.cpp
        arch/x86_64/gdt.cpp
        arch/x86_64/idt.cpp
        arch/x86_64/idt.hpp
        arch/x86_64/exceptions.asm
        arch/x86_64/interrupts.asm
        drivers/vga/vga.cpp
        drivers/vga/vga.hpp
        kernel/kernelinfo.h
        drivers/keyboard/keyboard.cpp
        drivers/keyboard/keyboard.hpp
)

target_include_directories(kernel.elf PRIVATE include)

target_compile_options(kernel.elf PRIVATE
        $<$<COMPILE_LANGUAGE:CXX>:
        -ffreestanding
        -fno-exceptions
        -fno-rtti
        -fno-pie
        -mno-red-zone
        >
        $<$<COMPILE_LANGUAGE:ASM_NASM>:
        -f
        elf64
        >
)

add_custom_target(iso ALL
        COMMAND ${CMAKE_COMMAND} -E make_directory
        ${CMAKE_BINARY_DIR}/iso/boot/grub

        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:kernel.elf>
        ${CMAKE_BINARY_DIR}/iso/boot/kernel.elf

        COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/grub.cfg
        ${CMAKE_BINARY_DIR}/iso/boot/grub/grub.cfg

        COMMAND grub-mkrescue
        -o ${CMAKE_BINARY_DIR}/HeliOS.iso
        ${CMAKE_BINARY_DIR}/iso

        DEPENDS kernel.elf
)

target_link_options(kernel.elf PRIVATE
        -nostdlib
        -no-pie
        -T ${CMAKE_SOURCE_DIR}/linker.ld
)