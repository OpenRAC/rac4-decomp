/* Not matching yet: SIZE ours 492 / disc 468. Strip-loop scheduling and register allocation differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_004586F8 nonmatching/game/func_004586F8.c --diff
 */
#include "common.h"

extern u64 D_0020C1A0[];
extern const u8 *D_0021DA7C;
extern s32 D_0021DE6C;
extern u8 D_00171DEB;

/* Build the display packet header and its sixteen strip entries. */
void func_004586F8(s32 useArgument, s32 fullHeight)
{
    u64 *out = D_0020C1A0;
    const s16 *display;
    s32 half, i;
    u64 top, bottom;
    s32 wide;

    *out++ = ((u64)0xC22D << 46) | 1;
    *out++ = 0xEEE;
    *out++ = 0x30000;
    *out++ = 0x47;
    *out++ = ((u64)0x8000 << 17) | 0x261;
    *out++ = 0x14;
    display = (const s16 *)(D_0021DA7C + 0x150);
    *out++ = ((u64)display[3] << 5) | ((u64)(((u16)display[0] >> 6) & 63) << 14) |
             ((u64)display[2] << 20) | ((u64)0xEA80 << 20);
    *out++ = 6;
    *out++ = ((u64)0x8800 << 47) | 0x8010;
    *out++ = 0x5353;
    if (!useArgument) {
        fullHeight = D_00171DEB != 0;
    }
    half = display[5];
    if (!fullHeight) {
        half = half * 115 / 160;
    }
    wide = D_0021DE6C;
    display = (const s16 *)(D_0021DA7C + 0x150);
    top = (u64)(0x7FF8 - half * 8) << 16;
    bottom = (u64)(0x7FF8 + half * 8) << 16;
    for (i = 0; i < 16;) {
        if (wide) {
            *out++ = i * display[0];
            *out++ = top | (i * 640 + 0x6BF8);
            ++i;
            *out++ = (i * display[0]) | 0x1A000000;
            *out++ = bottom | (i * 640 + 0x6BF8);
        } else {
            *out++ = i * display[0];
            *out++ = top | (i * 512 + 0x6FF8);
            ++i;
            *out++ = (i * display[0]) | 0x1A000000;
            *out++ = bottom | (i * 512 + 0x6FF8);
        }
    }
}
