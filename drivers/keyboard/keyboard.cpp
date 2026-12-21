//
// Created by megag on 12/18/26.
//

#include "keyboard.hpp"
#include "../../kernel/kernelutils.hpp"

bool keyboard::is_buffer_empty() const {
    return buffer_index == 0;
}

void keyboard::push_scancode(uint8_t scancode) {
    scancode_buffer[buffer_index] = scancode;
    buffer_index++;

    switch (scancode) {
        case 0x2A:
            shift_pressed = true;
            break;
        case 0xAA:
            shift_pressed = false;
            break;
        case 0x3A:
            caps_lock = !caps_lock;
            break;
        default:
            break;
    }
}

uint8_t keyboard::pop_scancode() {
    if (buffer_index == 0) return 0;

    return scancode_buffer[--buffer_index];
}

char keyboard::pop_character() {
    if (buffer_index == 0) return '\0';
    auto scancode =scancode_buffer[--buffer_index];
    if (scancode >= sizeof(code_translator)) return '\0';

    if (scancode & 0x80) return '\0';

    bool use_capital = caps_lock ^ shift_pressed;

    if (use_capital) return capital_translator[scancode];
    return code_translator[scancode];
}

char keyboard::translate_scancode(uint8_t scancode) const {
    if (scancode >= sizeof(code_translator)) return '\0';
    if (scancode & 0x80) return '\0';

    bool use_capital = caps_lock ^ shift_pressed;

    if (use_capital) return capital_translator[scancode];
    return code_translator[scancode];
}