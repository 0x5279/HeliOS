//
// Created by megag on 12/18/26.
//

#pragma once

#ifndef HELIOS_KEYBOARD_HPP
#define HELIOS_KEYBOARD_HPP

#include <cstdint>

class keyboard {

    static constexpr char code_translator[] = {
        '\0', '\0', '1', '2', '3', '4', '5', '6', // 00–07
        '7', '8', '9', '0', '-', '=', '\b', '\t', // 08–0F
        'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',   // 10–17
        'o', 'p', '[', ']', '\n', '\0', 'a', 's', // 18–1F
        'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',    // 20–27
        '\'', '`', '\0', '\\', 'z', 'x', 'c', 'v', // 28–2F
        'b', 'n', 'm', ',', '.', '/', '\0', '*',   // 30–37
        '\0', ' '
    };

    static constexpr char capital_translator[] = {
        '\0', '\0', '!', '@', '#', '$', '%', '^', // 00–07
        '&', '*', '(', ')', '_', '+', '\b', '\t', // 08–0F
        'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I',   // 10–17
        'O', 'P', '{', '}', '\n', '\0', 'A', 'S', // 18–1F
        'D', 'F', 'G', 'H', 'J', 'K', 'L', ':',    // 20–27
        '\'', '"', '\0', '|', 'Z', 'X', 'C', 'V', // 28–2F
        'B', 'N', 'M', '<', '>', '?', '\0', '*',   // 30–37
        '\0', ' '
    };

    bool shift_pressed = false;
    bool caps_lock = false;
    uint8_t scancode_buffer[512] = {};
    uint16_t buffer_index = 0;

public:

    void push_scancode(uint8_t scancode);
    uint8_t pop_scancode();
    char pop_character();

    char translate_scancode(uint8_t scancode) const;

    [[nodiscard]] bool is_buffer_empty() const;

};

inline keyboard Keyboard;

#endif //HELIOS_KEYBOARD_HPP
