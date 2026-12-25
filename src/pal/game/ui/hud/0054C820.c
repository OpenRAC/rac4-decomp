#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 screen_info[];
extern u8 D_00171E75[];
extern void *D_003E5800[];
extern void font_draw_centered_scaled(s32 x, s32 y, s32 color, void *text, s32 length, f32 scale);

s32 D_00220FC4 = 128;
s32 D_00220FC8 = -1;
f32 D_00220FCC = 0.61f;

/* Pulse the alpha of the centered language-specific label. */
void func_0054C820(void)
{
    s32 x = screen_info[0] >> 1;
    u32 rgb = 0x66CCFF;
    s32 color = ((u32)D_00220FC4 << 24) | rgb;

    D_00220FC4 += D_00220FC8 * 2;
    if (D_00220FC4 < 32)
        D_00220FC8 = 1;
    else if (D_00220FC4 > 128)
        D_00220FC8 = -1;
    font_draw_centered_scaled(x, (s32)(D_00220FCC * screen_info[1]), color,
                  D_003E5800[D_00171E75[0]], -1, 1.2f);
}
