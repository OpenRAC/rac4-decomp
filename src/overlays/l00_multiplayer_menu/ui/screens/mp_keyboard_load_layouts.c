#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_keyboard_layouts[];

// Copy 0x35 rows of count halfwords from src into 10-byte rows at `mp_keyboard_layouts`.
void mp_keyboard_load_layouts(s32 src, s32 count) {
    s32 i = 0;
    do {
        if (count > 0) {
            s32 off = i * 10;
            u16 *d = (u16 *)(off + mp_keyboard_layouts);
            u16 *s = (u16 *)(off + src);
            s32 n = count;
            do {
                *d = *s;
                n--;
                s++;
                d++;
            } while (n != 0);
        }
        i++;
    } while (i < 0x35);
}
