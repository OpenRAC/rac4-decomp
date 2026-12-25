#include "common.h"

void func_004604F0(s32);                               /* extern */

/* Resets `count` consecutive IOP module lists. */
void func_00460558(s32 lists, s32 count) {
    s32 remaining;
    s32 list;

    if (count > 0) {
        list = lists;
        remaining = count;
        do {
            remaining -= 1;
            func_004604F0(list);
            list += 0x2338;
        } while (remaining != 0);
    }
}
