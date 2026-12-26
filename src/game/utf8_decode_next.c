#include "common.h"
#include "names/game.h"

/* Decodes the UTF-8 sequence at *pos and moves *pos past it. Gives '?' for a stray continuation or an invalid lead byte. */
s32 utf8_decode_next(u8 *text, s32 *pos) {
    s32 length;
    s16 bits;
    u32 lead;
    s32 result = 0;

    length = 0;
    lead = text[*pos];
    if (lead & 0x80) {
        bits = lead;
        do {
            length++;
        } while ((bits << length) & 0x80);
    }
    switch (length) {
    case 0:
        result = text[*pos] & 0x7F;
        *pos += 1;
        break;
    case 2:
        result = ((text[*pos] & 0x1F) << 6) | (text[*pos + 1] & 0x3F);
        *pos += 2;
        break;
    case 3:
        result = ((text[*pos] & 0x0F) << 12) | ((text[*pos + 1] & 0x3F) << 6) | (text[*pos + 2] & 0x3F);
        *pos += 3;
        break;
    case 4:
        result = (((text[*pos] & 0x0F) << 18) | ((text[*pos + 1] & 0x3F) << 12) | ((text[*pos + 2] & 0x3F) << 6) |
                  (text[*pos + 3] & 0x3F)) & 0x1FFFFF;
        *pos += 4;
        break;
    case 5:
        result = (((text[*pos] & 0x0F) << 24) | ((text[*pos + 1] & 0x3F) << 18) | ((text[*pos + 2] & 0x3F) << 12) |
                  ((text[*pos + 3] & 0x3F) << 6) | (text[*pos + 4] & 0x3F)) & 0x3FFFFFF;
        *pos += 5;
        break;
    case 6:
        result = ((text[*pos] << 30) | ((text[*pos + 1] & 0x3F) << 24) | ((text[*pos + 2] & 0x3F) << 18) |
                  ((text[*pos + 3] & 0x3F) << 12) | ((text[*pos + 4] & 0x3F) << 6) | (text[*pos + 5] & 0x3F)) & 0x7FFFFFFF;
        *pos += 6;
        break;
    case 1:
    case 7:
        result = '?';
        *pos += 1;
        break;
    }
    return (s16)result;
}
