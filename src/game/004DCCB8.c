#include "common.h"
/* Packet indexing follows rac3-decomp func_003D13E8, src/boot_elf/text/3D13E8.c at d1b82739587f. */

extern void func_004E7990(s32 reg, u64 value, s32 retained_mode);
extern s32 D_001D3F40[];
extern s16 D_00206A40[];
extern u8 *D_00221E20;

void func_004DCCB8(void) {
    s32 n;
    s32 w;
    s32 x;
    s32 k;
    s32 i;
    s32 top;
    s32 bottom;
    s32 screenX;
    s32 screenY;
    s32 halfWidth;
    s32 halfHeight;
    u64 *q;
    u8 *p;

    n = D_001D3F40[0] >> 5;
    func_004E7990(0x42, 0x64, 0);
    w = n + 5;
    *(s32 *)(D_00221E20 + 0x0) = w | 0x10000000;
    *(s32 *)(D_00221E20 + 0x4) = 0;
    *(s32 *)(D_00221E20 + 0x8) = 0;
    *(s32 *)(D_00221E20 + 0xC) = w | 0x50000000;
    p = D_00221E20;
    q = (u64 *)(p + 0x10);
    D_00221E20 = (u8 *)q;
    ((u64 *)p)[2] = 0x1000000000000001ULL;
    q[1] = 0xE;
    q[2] = 0x35001;
    q[3] = 0x47;
    q[4] = 0x2400000000008001ULL;
    q[5] = 0x10;
    q[6] = 0x146;
    q[7] = 0x80808080;
    q[8] = (u64)(n | 0x8000) | 0x2400000000000000ULL;
    q[9] = 0x44;
    screenX = (0x8000 - (D_00206A40[0xA8] << 3)) + (D_001D3F40[2] << 4);
    screenY = (0x8000 - (D_00206A40[0xA9] << 3)) + (D_001D3F40[3] << 4);
    halfWidth = D_001D3F40[0] << 3;
    halfHeight = D_001D3F40[1] << 3;
    x = screenX - halfWidth;
    top = screenY - halfHeight;
    bottom = screenY + halfHeight;
    i = 0;
    if (i < n) {
        k = 10;
        do {
            q[k++] = (x + i * 0x200) | ((u64)(s64)top << 16);
            q[k++] = (x + i * 0x200 + 0x200) | ((u64)(s64)bottom << 16);
            i++;
        } while (i < n);
    }
    D_00221E20 += n * 16 + 0x50;
}
