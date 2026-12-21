//
// Created by megag on 12/18/26.
//

#pragma once
#include <cstdint>

class vga {

    volatile uint16_t* buffer = reinterpret_cast<volatile uint16_t*>(0xb8000);
    uint8_t color = 0x0F;
    uint64_t cursor_offset = 0;

public:

    void set_cursor(uint64_t vga_offset);
    void set_color(uint8_t color);
    void clear();
    void scroll();

    void put_ch(char ch);
    void put_str(const char* str);
};

inline vga VGA;