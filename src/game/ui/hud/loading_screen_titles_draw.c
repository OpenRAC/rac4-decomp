#include "common.h"
#include "names/game.h"

extern s32 D_001723B8[];
extern char D_003559E0[], D_003559C0[];
f32 D_00221030 = 65.0f, D_00221034 = 35.0f, D_00221038 = 56.0f, D_0022103C = 51.0f;
u64 D_00221040 = 0xFFFFFFFFFF696969ULL;
extern void font_draw_scaled(f32, f32, u64, const void *, f32, s32);
/* Draws the loading screen's title strings; the second is skipped when D_001723B8 is set. */
void loading_screen_titles_draw(void)
{
    if (!D_001723B8[0])
        font_draw_scaled(D_00221038, D_0022103C, D_00221040, D_003559E0, 1.0f, -1);
    font_draw_scaled(D_00221030, D_00221034, D_00221040, D_003559C0, 1.0f, -1);
}
