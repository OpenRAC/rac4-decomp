#include "common.h"
#include "names/game.h"

s32 func_00437CD8(s32);                             /* extern */
s32 text_get(s32);                             /* extern */
void func_004A0040(s32, s32, void *);               /* extern */
extern s32 D_003D9110[];

/* Applies the given value with func_00437CD8 and rebuilds the three menu entry labels. */
void func_004A2698(s32 value) {
    s32 *entries;
    s32 v0;

    func_00437CD8(value & 0xFFFF);
    v0 = text_get(0x150);
    entries = D_003D9110;
    entries[1] = v0;
    entries[4] = text_get(0x151);
    entries[7] = text_get(0x152);
    func_004A0040(0, 3, entries);
}
