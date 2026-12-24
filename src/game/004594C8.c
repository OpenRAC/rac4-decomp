#include "common.h"

typedef struct {
    s32 width;
    s32 height;
    s32 x;
    s32 y;
} View;

typedef struct {
    u8 pad0[0x150];
    s16 x;
    s16 y;
} Screen;

extern u32 *D_00221E20;
extern View D_001D3F40;
extern Screen D_00206A40;
extern u32 D_0020C3F0[];
extern u32 D_0020C428[];
extern u32 D_0020C540[];

/* Covers the screen with the current copy buffer in 32 pixel wide strips; when the view fills the
   whole screen, only chains in the prebuilt packet instead. */
void func_004594C8(s32 flag) {
    u64 *q;
    s32 top;
    s32 bottom;
    s32 strips;
    s32 i;
    s32 x;
    s32 y;
    s32 half;
    s32 n;

    if (D_00221E20 == 0) {
        return;
    }
    if (D_001D3F40.width == D_00206A40.x && D_001D3F40.height == D_00206A40.y) {
        D_00221E20[0] = 0x30000015;
        D_00221E20[1] = flag ? (u32)D_0020C540 : (u32)D_0020C3F0;
        D_00221E20[2] = 0;
        D_00221E20[3] = 0x50000015;
        D_00221E20 += 4;
    } else {
        q = (u64 *)D_00221E20 + 2;
        *q++ = 0x1083400000000002ULL;
        *q++ = 0xE;
        *q++ = 0x30000;
        *q++ = 0x47;
        *q++ = flag == 0 ? D_0020C428[0] : 0;
        *q++ = 1;
        strips = D_001D3F40.width >> 5;
        *q++ = (u64)(strips | 0x8000) | 0x2400000000000000ULL;
        *q++ = 0x44;
        half = 0x8000;
        x = (D_001D3F40.x << 4) + half - D_00206A40.x * 8 - D_001D3F40.width * 8;
        y = (D_001D3F40.y << 4) + half - D_00206A40.y * 8;
        top = y - D_001D3F40.height * 8;
        bottom = y + D_001D3F40.height * 8;
        for (i = 0; i < strips; i++) {
            *q++ = (x + i * 0x200) | ((u64)top << 16);
            *q++ = (x + (i + 1) * 0x200) | ((u64)bottom << 16);
        }
        n = (((s32)q - (s32)D_00221E20) >> 4) - 1;
        D_00221E20[0] = n | 0x10000000;
        D_00221E20[2] = 0;
        D_00221E20[3] = n | 0x50000000;
        D_00221E20 = (u32 *)q;
    }
}
