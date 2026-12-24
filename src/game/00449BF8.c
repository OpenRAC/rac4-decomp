#include "common.h"

extern void func_0044DE80(void *, s32, u64, s32);
extern s32 D_00221270;
extern u64 D_00171200[];
extern s32 D_001D3F40[];
extern s32 D_001DFCF0[];
extern s16 D_00206A40[];
extern s32 D_00221E20;

/* Pixel to drawing coordinate, 1/16 pixel with the origin at 0x8000. */
static inline s32 to_gs(s32 v)
{
    return (v << 4) + 0x8000;
}

/* Fill the drawing window with one colour: a ready-made packet for the full screen, else strips 32 pixels wide. */
void func_00449BF8(s32 red, s32 green, s32 blue, s32 alpha)
{
    func_0044DE80(&D_00221270, 0x4E, (0x31000000 | (D_001DFCF0[2] >> 13)) | 0x100000000ULL, 0);
    func_0044DE80(&D_00221270, 1, (u64)red | ((u64)green << 8) | ((u64)blue << 16) | ((u64)alpha << 24), 0);
    if (D_001D3F40[0] == D_00206A40[0xA8] && D_001D3F40[1] == D_00206A40[0xA9]) {
        *(s32 *)D_00221E20 = 0x30000014;
        *(s32 *)(D_00221E20 + 4) = (s32)D_00171200;
        *(s32 *)(D_00221E20 + 8) = 0;
        *(s32 *)(D_00221E20 + 0xC) = 0x50000014;
        D_00221E20 += 0x10;
    } else {
        u64 *q = (u64 *)D_00221E20;
        u64 *out;
        s32 strips, x, y, top, bottom, i, words;

        q[2] = 0x10A3400000000001ULL;
        q[3] = 0xE;
        q[4] = 0x30000;
        q[5] = 0x47;
        strips = D_001D3F40[0] >> 5;
        q[6] = (u64)(strips | 0x8000) | 0x2400000000000000ULL;
        q[7] = 0x55;
        x = to_gs(D_001D3F40[2]) - (D_00206A40[0xA8] << 3) - (D_001D3F40[0] << 3);
        y = to_gs(D_001D3F40[3]) - (D_00206A40[0xA9] << 3);
        top = y - (D_001D3F40[1] << 3);
        bottom = y + (D_001D3F40[1] << 3);
        out = q + 8;
        i = 0;
        if (i < strips) {
            do {
                *out++ = (x + i * 0x200) | ((u64)top << 16);
                *out++ = (x + i * 0x200 + 0x200) | ((u64)bottom << 16);
                i++;
            } while (i < strips);
        }
        words = (((s32)out - D_00221E20) >> 4) - 1;
        *(s32 *)D_00221E20 = words | 0x10000000;
        *(s32 *)(D_00221E20 + 8) = 0;
        *(s32 *)(D_00221E20 + 0xC) = words | 0x50000000;
        D_00221E20 = (s32)out;
    }
    func_0044DE80(&D_00221270, 0x4E, 0x31000000 | (D_001DFCF0[2] >> 13), 0);
}
