#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 screen_info[];
extern u8 language_setting[];
extern void *loading_label_strings[];
extern void font_draw_centered_scaled(s32 x, s32 y, s32 color, void *text, s32 length, f32 scale);

s32 loading_label_alpha = 128;
s32 loading_label_alpha_direction = -1;
f32 loading_label_height_fraction = 0.61f;

/* Pulse the alpha of the centered language-specific label. */
void loading_splash_mp_draw_label(void)
{
    s32 x = screen_info[0] >> 1;
    u32 rgb = 0x66CCFF;
    s32 color = ((u32)loading_label_alpha << 24) | rgb;

    loading_label_alpha += loading_label_alpha_direction * 2;
    if (loading_label_alpha < 32)
        loading_label_alpha_direction = 1;
    else if (loading_label_alpha > 128)
        loading_label_alpha_direction = -1;
    font_draw_centered_scaled(x, (s32)(loading_label_height_fraction * screen_info[1]), color,
                  loading_label_strings[language_setting[0]], -1, 1.2f);
}
