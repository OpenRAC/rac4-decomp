#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 screen_info[];
extern u8 D_00171DF5[];
extern void *D_003E57C0[];
extern void font_draw_centered_scaled(s32 x, s32 y, s32 color, void *text, s32 length, f32 scale);

s32 D_00220F24 = 128;
s32 D_00220F28 = -1;
f32 D_00220F2C = 0.61f;

/* Pulse the alpha of the centered language-specific label. */
void func_0054B2B8(void)
{
    s32 x = screen_info[0] >> 1;
    u32 rgb = 0x66CCFF;
    s32 color = ((u32)D_00220F24 << 24) | rgb;

    D_00220F24 += D_00220F28 * 2;
    if (D_00220F24 < 32)
        D_00220F28 = 1;
    else if (D_00220F24 > 128)
        D_00220F28 = -1;
    font_draw_centered_scaled(x, (s32)(D_00220F2C * screen_info[1]), color,
                  D_003E57C0[D_00171DF5[0]], -1, 1.2f);
}
