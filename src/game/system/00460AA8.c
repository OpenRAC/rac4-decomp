#include "common.h"

void func_004604F0(s32);                               /* extern */
void func_004609E8(s32);                               /* extern */

/* Finishes and then resets `count` IOP module lists, last first. */
void func_00460AA8(s32 lists, s32 count) {
    s32 list;
    s32 i;

    i = count - 1;
    if (i >= 0) {
        list = (i * 0x2338) + lists;
        do {
            i -= 1;
            func_004609E8(list);
            func_004604F0(list);
            list -= 0x2338;
        } while (i >= 0);
    }
}
