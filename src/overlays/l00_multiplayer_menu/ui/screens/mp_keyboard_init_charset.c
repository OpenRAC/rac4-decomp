#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_keyboard_read_code(s32);

s32 menu_charset_glyph_count = 0;
u8 menu_charset_loaded = 0;
u8 menu_charset_byte_swapped = 0;
u16 *menu_charset_table = 0;
s32 D_002211B0 = 0;
s32 D_002211B4 = 0;
s32 menu_charset_plain_count = 0;

/* Find the column of a character code in the current text, or 0x20. */
s32 menu_charset_find_glyph(s16 ch) {
    s32 found;
    s32 i;
    s32 n;
    s32 pos;
    s32 k;
    s32 c;
    s32 none = -1;
    if (menu_charset_loaded == 0) {
        return ch & 0xFF;
    }
    found = none;
    n = menu_charset_plain_count;
    if (menu_charset_glyph_count < n) n = menu_charset_glyph_count;
    pos = D_002211B0;
    for (i = 0; found < 0 && i < n; i++) {
        if (i == ch - 0x20) found = ch;
    }
    k = n;
    if (found < 0 && k < menu_charset_glyph_count) {
        do {
            c = mp_keyboard_read_code(k);
            if (c >= 0x80) {
                switch (pos & 0xFF) {
                case 0:
                case 0x25:
                case 0x5C:
                    pos++;
                }
                if (c == ch) found = pos + D_002211B4;
                pos++;
            }
            k++;
        } while (found < 0 && k < menu_charset_glyph_count);
    }
    return found > none ? found : 0x20;
}

extern u8 charset_data[];
extern s32 func_L00_005BD910(void);

/* Sets up the menu text table using this renderer's own marker and count state. */
void mp_keyboard_init_charset(void) {
    if (charset_data[0] == 0xFF) {
        charset_data[1] = 0xFE;
        menu_charset_loaded = 1;
        menu_charset_byte_swapped = 0;
    } else if (charset_data[1] == 0xFF) {
        charset_data[0] = 0xFE;
        menu_charset_loaded = 1;
        menu_charset_byte_swapped = 1;
    }
    menu_charset_table = (u16 *)&charset_data[2];
    menu_charset_glyph_count = func_L00_005BD910();
}
