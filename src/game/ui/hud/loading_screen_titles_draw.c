#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_001723B8[];
extern char loading_subtitle_text[], loading_title_text[];
f32 loading_title_x = 65.0f, loading_title_y = 35.0f, loading_subtitle_x = 56.0f, loading_subtitle_y = 51.0f;
u64 loading_title_color = 0xFFFFFFFFFF696969ULL;
extern void font_draw_scaled(f32, f32, u64, const void *, f32, s32);
/* Draws the loading screen's title strings; the second is skipped when D_001723B8 is set. */
void loading_screen_titles_draw(void)
{
    if (!D_001723B8[0])
        font_draw_scaled(loading_subtitle_x, loading_subtitle_y, loading_title_color, loading_subtitle_text, 1.0f, -1);
    font_draw_scaled(loading_title_x, loading_title_y, loading_title_color, loading_title_text, 1.0f, -1);
}
