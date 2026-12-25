#include "common.h"

extern s32 D_00223568;
extern u8 D_223558;
extern s32 func_L00_00670610(s16 a0);

/* Converts up to 16 ids with func_L00_00670610, stores the ones that are not 0xFF into D_223558
   and the requested count into D_00223568. */
void func_L05_00600EF0(s16 *ids, s32 count) {
    s32 total;
    s32 remaining;
    u8 code;
    s16 *id;
    u8 *dst;

    id = ids;
    dst = &D_223558;
    if (count > 0x10) count = 0x10;
    total = count;
    D_00223568 = total;
    if (total > 0) {
        remaining = total;
        do {
            code = func_L00_00670610(*id++);
            if (code != 0xFF) {
                *dst++ = code;
            }
            remaining--;
        } while (remaining != 0);
    }
}
