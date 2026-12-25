#include "common.h"
#include "names/game.h"

/* Decodes one character at an offset in a string into code and returns 1 when it took two bytes
   (lead byte with the top bit set), else 0. */
s32 font_decode_char(u8 *text, s32 offset, s32 *code) {
    u8 byte1 = text[offset];
    s32 extra_bytes = 0;
    *code = byte1;

    if (byte1 & 0x80) {
        u8 byte2 = text[offset + 1];
        *code = ((byte1 & 0x7F) << 8) | byte2;
        *code += 0x7F;
        extra_bytes = 1;
    }

    return extra_bytes;
}
