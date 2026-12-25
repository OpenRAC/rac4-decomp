#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_21DDB4;
extern s32 D_21E4F8;
extern u8 D_231480[];

/* Appends a 0x40-byte record to the list at D_231480 (up to 14) unless the game state is 2. The
   record holds a kind, a color with its alpha capped by D_21E4F8, an optional point and several
   numbers; mode of -1 selects mode 2 with an angle of pi/2. */
void func_L01_00539B70(s32 kind, s32 arg1, u32 color, u128 *point, s32 arg4, s32 mode, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4, f32 fparg5, f32 fparg6) {
    u8 *base;
    u8 *cp;
    s32 max_alpha;
    s32 count;
    u8 *record;

    if (D_21DDB4 != 2) {
        base = D_231480;
        count = *(s32 *)(base + 0x380);
        if (count < 14) {
            max_alpha = D_21E4F8;
            record = base + (count << 6);
            *(s32 *)(record + 0x20) = arg1;
            *(f32 *)(record + 0x10) = fparg0;
            *(s32 *)(record + 0x18) = arg4;
            *(f32 *)(record + 0x1C) = fparg1;
            *(f32 *)(record + 0x38) = fparg5;
            *(f32 *)(record + 0x3C) = fparg6;
            *(u8 *)(record + 0x25) = kind;
            *(u32 *)(record + 0x14) = color;
            if (max_alpha < (s32)(color >> 24)) {
                *(u32 *)(record + 0x14) = (color & 0xFFFFFF) | (max_alpha << 24);
            }
            *(f32 *)(record + 0x30) = fparg3;
            *(f32 *)(record + 0x34) = fparg4;
            if (point != NULL) {
                *(u128 *)record = *point;
                *(u8 *)(record + 0x24) = 1;
            } else {
                *(u8 *)(record + 0x24) = 0;
            }
            if (mode == -1) {
                *(s32 *)(record + 0x2C) = 2;
                *(f32 *)(record + 0x28) = 1.5707964f;
                *(s16 *)(record + 0x26) = 0;
            } else {
                *(s16 *)(record + 0x26) = 4;
                *(f32 *)(record + 0x28) = fparg2;
                *(s32 *)(record + 0x2C) = mode;
            }
            cp = D_231480;
            *(s32 *)(cp + 0x380) = *(s32 *)(cp + 0x380) + 1;
        }
    }
}
