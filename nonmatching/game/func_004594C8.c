/* Not matching yet: SIZE ours 516 / disc 532. Display-list construction and cursor updates differ in scheduling and size.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_004594C8 nonmatching/game/func_004594C8.c --diff
 */
#include "common.h"

extern u32 *D_00221E20;
extern const u8 D_00206A40[];
extern s32 D_001D3F40[];
extern u32 D_0020C428;
extern u8 D_0020C540[], D_0020C3F0[];

/* Emit the fixed display list at native dimensions or build a strip list. */
void func_004594C8(s32 alternate)
{
    u32 *start = D_00221E20;
    const s16 *display = (const s16 *)(D_00206A40 + 0x150);
    s32 width, height, x, y, i, count, size;
    u64 *out;

    if (!start) {
        return;
    }
    if (D_001D3F40[0] == display[0] && D_001D3F40[1] == display[1]) {
        start[0] = 0x30000015;
        D_00221E20[1] = (u32)(alternate ? D_0020C540 : D_0020C3F0);
        D_00221E20[2] = 0;
        D_00221E20[3] = 0x50000015;
        D_00221E20 += 4;
        return;
    }
    out = (u64 *)(start + 4);
    *out++ = ((u64)0x841A << 45) | 2;
    *out++ = 14;
    *out++ = 0x30000;
    *out++ = 0x47;
    *out++ = alternate ? 0 : D_0020C428;
    *out++ = 1;
    count = D_001D3F40[0] >> 5;
    *out++ = ((u64)0x9000 << 46) | (count | 0x8000);
    *out++ = 0x44;
    width = D_001D3F40[0] * 8;
    height = D_001D3F40[1] * 8;
    x = D_001D3F40[2] * 16 + 0x8000 - display[0] * 8 - width;
    y = D_001D3F40[3] * 16 + 0x8000 - display[1] * 8;
    for (i = 0; i < count; ++i) {
        *out++ = ((u64)(y - height) << 16) | x;
        x += 512;
        *out++ = ((u64)(y + height) << 16) | x;
    }
    size = ((u8 *)out - (u8 *)D_00221E20) / 16 - 1;
    D_00221E20[0] = size | 0x10000000;
    D_00221E20[2] = 0;
    D_00221E20[3] = size | 0x50000000;
    D_00221E20 = (u32 *)out;
}
