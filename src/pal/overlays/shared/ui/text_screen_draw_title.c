#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 start;
    u8 pad8[8];
    s32 x10;
    s32 left;
    u8 pad18[8];
    s32 widths[11];
} TextScreenLine;

typedef struct {
    u8 pad0[0x22];
    s16 current;
    u8 pad24[0x390 - 0x24];
    s32 font;
} Header;

extern Header text_screen_state;
extern TextScreenLine text_screen_pages[];
extern s32 screen_info[];
s32 text_screen_text_color = 0;

extern s32 text_screen_find_string(s32);
extern void text_window_init_pal(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 timed_entry_has_room(s32, s32 *, s32 *);
extern s32 text_screen_find_string_ntsc(s32);
extern void gs_add_register_write_ntsc(s32, u64, s32);
extern s32 array_sum_s32(s32 *, s32);
extern void draw_screen_rect_pal(s32, s32, s32, s32, u64);
extern void text_window_init(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font_draw_wrapped_text(void *, s32, s32, s32, s64, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);

/* Draw a column background, shadow and centered text with an opacity ramp. */
void text_screen_draw_column(s32 column, f32 opacity)
{
    s32 index;
    s32 offset;
    u8 buf[0x20];
    s32 text;
    s32 left;
    s32 inset;
    s32 width;
    s32 prefix;
    s32 height;

    if (!timed_entry_has_room(column, &index, &offset)) {
        return;
    }
    text = text_screen_find_string_ntsc(text_screen_pages[index].start + offset);
    if (!text) {
        return;
    }
    gs_add_register_write_ntsc(0x47, 0x33001, 0);
    prefix = array_sum_s32(text_screen_pages[text_screen_state.current].widths, column);
    left = text_screen_pages[text_screen_state.current].left + prefix;
    draw_screen_rect_pal(left + 2, left + text_screen_pages[text_screen_state.current].widths[column] - 2, 0, screen_info[0], (s32)(opacity * 96.0f) << 24);
    height = screen_info[0] + 2;
    inset = (s32)(screen_info[0] * 0.03f);
    width = text_screen_pages[text_screen_state.current].widths[column];
    text_window_init(buf, left, left + width, inset + 2, height - inset, screen_info[0] / 2 + 2, left + width / 2 + 1, text_screen_state.font, 3);
    font_draw_wrapped_text(buf, color_mix_pal(0, -0x80000000, opacity), text, -1, 0x80000000LL, 1.0f, 1.0f);
    text_window_init(buf, left, left + text_screen_pages[text_screen_state.current].widths[column], inset, screen_info[0] - inset, screen_info[0] / 2, left + text_screen_pages[text_screen_state.current].widths[column] / 2, text_screen_state.font, 3);
    font_draw_wrapped_text(buf, color_mix_pal(text_screen_text_color & 0xFFFFFF, text_screen_text_color, opacity), text, -1, 0x80000000LL, 1.0f, 1.0f);
}

/* Draws the current page's title string over a soft dark gradient made of 20 stacked rectangles.
   Draws nothing when the string is missing. */
void text_screen_draw_title(void)
{
    u8 buf[0x20];
    s32 r;
    s32 top;
    s32 h;
    s32 i;

    r = text_screen_find_string(text_screen_pages[text_screen_state.current].f0);
    if (r == 0) {
        return;
    }
    text_window_init_pal(buf, 0, text_screen_pages[text_screen_state.current].left, 0, screen_info[0], screen_info[0] / 2,
                  text_screen_pages[text_screen_state.current].x10, 0x12, 1);
    font_draw_wrapped_text(buf, text_screen_text_color, r, -1, 0x80000000LL, 1.0f, 1.0f);
    top = text_screen_pages[text_screen_state.current].left - 2;
    h = text_screen_pages[text_screen_state.current].left - 4;
    for (i = 0; i < 20; i++) {
        draw_screen_rect_pal(top - h, top, -screen_info[0], screen_info[0] * 2, 0x0F000000);
        h = h * 0x12 / 0x14;
    }
    text_window_init_pal(buf, 0, text_screen_pages[text_screen_state.current].left, 0, screen_info[0], screen_info[0] / 2,
                  text_screen_pages[text_screen_state.current].x10, 0x12, 1);
    font_draw_wrapped_text(buf, text_screen_text_color, r, -1, 0x80000000LL, 1.0f, 1.0f);
}
