/* SIZE ours 652 / disc 668.
 * The full-screen packet branch and strip loop still differ in cursor loads, register allocation and coordinate scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00449BF8 nonmatching/game/func_00449BF8.c --diff
 */
#include "common.h"

typedef struct {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;

extern Display D_00206A40;
extern s32 D_001D3F40[];
extern s32 D_001DFCF8[];
extern u8 D_00171200[];
extern u32 *D_00221E20;
extern s32 D_00221270;
extern void func_0044DE80(s32, s32, u64, s32);

void func_00449BF8(s32 r, s32 g, s32 b, s32 a)
{
    u64 depth = (s64)(0x31000000 | (D_001DFCF8[0] >> 13));

    func_0044DE80((s32)&D_00221270, 0x4E, depth | (1UL << 32), 0);
    func_0044DE80((s32)&D_00221270, 1, (s64)r | ((u64)(s64)g << 8) | ((u64)(s64)b << 16) | ((u64)(s64)a << 24), 0);
    if (D_001D3F40[0] == D_00206A40.width &&
        D_001D3F40[1] == D_00206A40.height) {
        D_00221E20[0] = 0x30000014;
        D_00221E20[1] = (u32)D_00171200;
        D_00221E20[2] = 0;
        D_00221E20[3] = 0x50000014;
        D_00221E20 += 4;
    } else {
        u64 *packet = (u64 *)D_00221E20;
        u64 *vertex = packet + 8;
        s32 strips = D_001D3F40[0] >> 5;
        s32 x;
        s32 y;
        s32 halfHeight;
        s32 i;
        s32 length;

        packet[2] = 0x10A3400000000001UL;
        packet[3] = 0xE;
        packet[4] = 0x30000;
        packet[5] = 0x47;
        packet[6] = (s64)(strips | 0x8000) | 0x2400000000000000UL;
        packet[7] = 0x55;
        x = D_001D3F40[2] * 16 + 0x8000 - D_00206A40.width * 8 -
            D_001D3F40[0] * 8;
        y = D_001D3F40[3] * 16 + 0x8000 - D_00206A40.height * 8;
        halfHeight = D_001D3F40[1] * 8;
        for (i = 0; i < strips; i++, x += 0x200) {
            *vertex++ = (s64)x | ((u64)(s64)(y - halfHeight) << 16);
            *vertex++ = (s64)(x + 0x200) | ((u64)(s64)(y + halfHeight) << 16);
        }
        length = ((s32)((u8 *)vertex - (u8 *)D_00221E20) >> 4) - 1;
        D_00221E20[0] = length | 0x10000000;
        D_00221E20[2] = 0;
        D_00221E20[3] = length | 0x50000000;
        D_00221E20 = (u32 *)vertex;
    }
    func_0044DE80((s32)&D_00221270, 0x4E,
                  (s64)(0x31000000 | (D_001DFCF8[0] >> 13)), 0);
}
