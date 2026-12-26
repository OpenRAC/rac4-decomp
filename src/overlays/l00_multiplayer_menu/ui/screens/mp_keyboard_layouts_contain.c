#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s16 mp_keyboard_layouts[];
/* Return 1 when an entry of the 5-column table equals the value. */
u8 mp_keyboard_layouts_contain(s32 arg0) {
    s32 found = 1;
    s32 i = 0;
    s32 j = 0;
    s16 *p;
    do {
        if (found) {
            p = mp_keyboard_layouts + i;
            do {
                j++;
                if (arg0 == *p) found = 0;
                p += 5;
            } while (found && j < 0x35);
        }
        i++;
        if (!found) break;
        j = 0;
    } while (i < 5);
    return found ^ 1;
}
