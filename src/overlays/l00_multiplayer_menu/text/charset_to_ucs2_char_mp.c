#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

u8 charset_loaded = 0;
u8 charset_byte_swapped = 0;
u16 *charset_table = 0;

/* Maps a character code from 0x80 up through a half-word table, byte-swapping it when a flag is set. */
s16 charset_to_ucs2_char_mp(s32 code) {
    s32 v = code;
    u32 temp;
    u32 temp_a0;

    if (code >= 0x80) {
        if (charset_loaded != 0) {
            temp = charset_table[code - 0x21];
            temp_a0 = temp << 16;
            v = (s16)temp;
            if (charset_byte_swapped != 0) {
                v = ((v & 0xFF) << 8) | (temp_a0 >> 24);
            }
        }
    }
    return v;
}
