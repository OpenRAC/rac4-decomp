#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct TextScreenTitlePage {
    s32 title_string_id;
    u8 pad4[0xC];
    s32 title_y;
    s32 title_bottom;
    u8 pad18[0x34];
} TextScreenTitlePage;

typedef struct TextScreenTitleState {
    u8 pad0[0x22];
    s16 page;
} TextScreenTitleState;

extern TextScreenTitleState text_screen_state;
extern TextScreenTitlePage text_screen_pages[];
extern s32 screen_info[];
s32 text_screen_text_color = 0;

extern s32 text_screen_find_string(s32);
extern void text_window_init(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font_draw_wrapped_text(void *, s32, s32, s32, s64, f32, f32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);

/* Draws the current page's title string over a soft dark gradient made of 20 stacked rectangles.
   Draws nothing when the string is missing. */
void text_screen_draw_title(void) {
    u8 window[0x20];
    s32 title;
    s32 top;
    s32 h;
    s32 i;

    title = text_screen_find_string(text_screen_pages[text_screen_state.page].title_string_id);
    if (title == 0) {
        return;
    }
    text_window_init(window, 0, text_screen_pages[text_screen_state.page].title_bottom, 0, screen_info[0], screen_info[0] / 2,
                  text_screen_pages[text_screen_state.page].title_y, 0x12, 1);
    font_draw_wrapped_text(window, text_screen_text_color, title, -1, 0x80000000LL, 1.0f, 1.0f);
    top = text_screen_pages[text_screen_state.page].title_bottom - 2;
    h = text_screen_pages[text_screen_state.page].title_bottom - 4;
    for (i = 0; i < 20; i++) {
        draw_screen_rect(top - h, top, -screen_info[0], screen_info[0] * 2, 0x0F000000);
        h = h * 0x12 / 0x14;
    }
    text_window_init(window, 0, text_screen_pages[text_screen_state.page].title_bottom, 0, screen_info[0], screen_info[0] / 2,
                  text_screen_pages[text_screen_state.page].title_y, 0x12, 1);
    font_draw_wrapped_text(window, text_screen_text_color, title, -1, 0x80000000LL, 1.0f, 1.0f);
}
