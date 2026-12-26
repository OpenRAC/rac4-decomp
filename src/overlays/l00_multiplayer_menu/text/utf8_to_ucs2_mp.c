#include "common.h"
#include "names/levels.h"

extern s32 utf8_decode_char_mp(u8 *s, s32 *pos);
extern void utf8_to_ucs2_mp(u8 *, u8 *);

/* Converts a zero-terminated UTF-8 string to big-endian 16-bit characters, ending with two zero
   bytes. From rac3-decomp's func_L39_00595760. */
void utf8_to_ucs2_mp(u8 *input, u8 *output) {
    s32 pos = 0;
    s32 length = 0;
    s32 v;
    if (*input != 0) {
        do {
            v = utf8_decode_char_mp(input, &pos);
            output[length] = v >> 8;
            length++;
            output[length] = v;
            length++;
        } while (input[pos] != 0);
    }
    do {
        output[length++] = 0;
        output[length] = 0;
    } while (0);
}
