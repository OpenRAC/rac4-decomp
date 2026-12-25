#include "common.h"

s32 func_004381D8(s32);                             /* extern */
s32 func_0045E850(s32);                             /* extern */
void func_004A0D78(s32, s32, void *);               /* extern */
extern s32 D_003D9170[];

/* Applies the given value with func_004381D8 and rebuilds the three menu entry labels. */
void func_004A3388(s32 value) {
    s32 *entries;
    s32 v0;

    func_004381D8(value & 0xFFFF);
    v0 = func_0045E850(0x150);
    entries = D_003D9170;
    entries[1] = v0;
    entries[4] = func_0045E850(0x151);
    entries[7] = func_0045E850(0x153);
    entries[10] = func_0045E850(0x154);
    entries[13] = func_0045E850(0x152);
    func_004A0D78(0, 5, entries);
}
