#include "common.h"
#include "names/levels.h"
typedef struct MpKeyboardText MpKeyboardText;
struct MpKeyboardText { char _p0[0x284]; u8 text[0xC8]; s32 length; };

/* Removes the last character of the edit text, including the lead byte of a two-byte character. */
void mp_keyboard_delete_char(MpKeyboardText *keyboard) {
    if (keyboard->length != 0) {
        u8 *text;
        text = keyboard->text;
        text[keyboard->length - 1] = 0;
        keyboard->length = keyboard->length - 1;
        if (text[keyboard->length - 1] & 0x80) {
            text[keyboard->length - 1] = 0;
            keyboard->length = keyboard->length - 1;
        }
    }
}
