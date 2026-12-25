#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct Ent {
    s32 x0;
    u8 pad4[0xC];
    s32 x10;
    s32 x14;
    u8 pad18[0x34];
} Ent;

typedef struct Hdr {
    u8 pad0[0x22];
    s16 x22;
} Hdr;

extern Hdr text_screen_state;
extern Ent text_screen_pages[];
extern s32 screen_info[];
s32 D_0021E3D0 = 0;

extern s32 func_L00_005AB248(s32);
extern void text_window_init(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00455E78(void *, s32, s32, s32, s64, f32, f32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);

/* Draws the current page's title string over a soft dark gradient made of 20 stacked rectangles.
   Draws nothing when the string is missing. */
void func_L00_005AB068(void) {
    u8 window[0x20];
    s32 title;
    s32 top;
    s32 h;
    s32 i;

    title = func_L00_005AB248(text_screen_pages[text_screen_state.x22].x0);
    if (title == 0) {
        return;
    }
    text_window_init(window, 0, text_screen_pages[text_screen_state.x22].x14, 0, screen_info[0], screen_info[0] / 2,
                  text_screen_pages[text_screen_state.x22].x10, 0x12, 1);
    func_00455E78(window, D_0021E3D0, title, -1, 0x80000000LL, 1.0f, 1.0f);
    top = text_screen_pages[text_screen_state.x22].x14 - 2;
    h = text_screen_pages[text_screen_state.x22].x14 - 4;
    for (i = 0; i < 20; i++) {
        draw_screen_rect(top - h, top, -screen_info[0], screen_info[0] * 2, 0x0F000000);
        h = h * 0x12 / 0x14;
    }
    text_window_init(window, 0, text_screen_pages[text_screen_state.x22].x14, 0, screen_info[0], screen_info[0] / 2,
                  text_screen_pages[text_screen_state.x22].x10, 0x12, 1);
    func_00455E78(window, D_0021E3D0, title, -1, 0x80000000LL, 1.0f, 1.0f);
}
