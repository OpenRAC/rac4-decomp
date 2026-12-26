#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x720];
    char labels[7][0x20];
    char values[7][0x20];
    s32 line_count;
    char more_labels[6][0x20];
    char more_values[6][0x20];
    s32 more_line_count;
} LoadingLines;

extern LoadingLines loading_screen;
f32 loading_stat_label_x = 100.0f, loading_stat_value_right_x = 410.0f, loading_stat_first_line_y = 75.0f, loading_stat_line_spacing = 18.0f;
extern void font_draw_right_default_font(s32 x, s32 y, u64 a, void *b, s32 c);
extern void font_draw_scaled(u64 color, const char *first, s32 second, f32 x, f32 y, f32 depth);

/* Draws the loading screen's two lists of text lines, each with a left label and a right-aligned
   value; the second list follows below the first. */
void loading_screen_lines_draw(void)
{
    s32 i;
    s32 first_count;

    for (i = 0; i < loading_screen.line_count; i++) {
        font_draw_scaled((s32)0x80808080, loading_screen.labels[i], -1, loading_stat_label_x, loading_stat_first_line_y + (f32)i * loading_stat_line_spacing, 1.0f);
        font_draw_right_default_font((s32)loading_stat_value_right_x, (s32)(loading_stat_first_line_y + (f32)i * loading_stat_line_spacing), (s32)0x80808080, loading_screen.values[i], -1);
    }
    first_count = loading_screen.line_count;
    for (i = 0; i < loading_screen.more_line_count; i++) {
        f32 y = loading_stat_first_line_y + (f32)(i + first_count) * loading_stat_line_spacing;
        font_draw_scaled((s32)0x80808080, loading_screen.more_labels[i], -1, loading_stat_label_x, y, 1.0f);
        font_draw_right_default_font((s32)loading_stat_value_right_x, (s32)y, (s32)0x80808080, loading_screen.more_values[i], -1);
    }
}
