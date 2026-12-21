//
// Created by megag on 12/18/26.
//

#include "vga.hpp"
#include "../../kernel/kernelutils.hpp"

void vga::set_cursor(uint64_t vga_offset) {
    outb(0x3D4, 0x0F);
    outb(0x3D5, vga_offset & 0xFF);

    outb(0x3D4, 0x0E);
    outb(0x3D5, (vga_offset >> 8) & 0xFF);

    cursor_offset = vga_offset;
}

void vga::set_color(uint8_t vga_color) {
    this->color = vga_color;
}

void vga::clear() {
    for (int i = 0; i < 80 * 25; i++) {
        buffer[i] = ' ' | (color << 8);
    }
}

void vga::scroll() {
    for (int i = 0; i < 80 * 24; i++) {
        buffer[i] = buffer[i + 80];
    }

    cursor_offset -= 80;
}

void vga::put_ch(char c) {
    switch (c) {
        case '\n':
            cursor_offset += 80 - (cursor_offset % 80);
            if (cursor_offset >= 2000) scroll();
            break;
        case '\r':
            cursor_offset -= cursor_offset % 80;
            break;
        case '\t':
            for (int i = 0; i < 4; i++) {
                buffer[cursor_offset++] = ' ' | (color << 8);
                if (cursor_offset >= 2000) scroll();
            }
            break;
        case '\b':
            if (cursor_offset > 0) {
                buffer[--cursor_offset] = ' ' | (color << 8);
            }
            break;
        default:
            buffer[cursor_offset++] = c | (color << 8);
            if (cursor_offset >= 2000) scroll();
            break;
    }
    set_cursor(cursor_offset);
}

void vga::put_str(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        put_ch(str[i]);
    }
}