#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

s32 D_0021E9C4 = 0;
s32 D_0021E9D4 = 0;
s32 D_0021E9D8 = 0;
s32 D_0021E9E0 = 0;
s32 D_0021E9EC = 0;
extern u8 *D_0021EB00;
extern u8 *D_0021EB04;
extern u8 *D_0021EB08;
extern u8 *D_0021EB0C;
extern u8 *D_0021EB10;
extern u8 *moby_array;
extern u8 *D_0022256C;
extern u8 *D_00222570;
extern s32 D_0022257C;
extern s32 D_00222580;
extern u8 D_00240000[];

s32 align_up_end(s32, s32, s32);
s32 func_0046C7A8(s32, s32);

/* Reserves the four 0x100-byte pools after *pos, sets their start pointers, then aligns *pos twice. */
void func_L00_005D55C8(s32 *pos) {
    s32 n = D_0021E9D8 + D_0021E9C4;
    s32 m = D_0021E9E0 + D_0021E9D4;

    *pos += (n + m) << 8;
    D_0021EB00 = moby_array;
    D_0021EB04 = moby_array + (D_0021E9D8 << 8);
    D_0022256C = moby_array + (n << 8);
    D_0021EB08 = D_0021EB04;
    D_0021EB0C = D_0021EB04;
    D_0021EB10 = D_0021EB04 + (D_0021E9C4 << 8);
    D_0022256C[0x20] = 0xFF;
    D_00222570 = moby_array + ((n + m) << 8) - 0x100;
    D_0021E9EC = D_0021EB04 - D_0021EB00;
    *(s32 *)(D_00240000 + 0x90) = *pos;
    *pos = align_up_end(D_0021E9EC, 1, *pos);
    D_00222580 = m << 2;
    D_0022257C = *pos;
    *pos = (*pos + (m << 8) + 0x3F) & 0xFFFFFFC0;
    *pos = func_0046C7A8(m, *pos);
}
