#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Ent {
    s32 x0;
    u8 pad4[0xC];
    s32 x10;
    s32 x14;
    u8 pad18[0x8];
    s32 x20[11];
} Ent;

typedef struct Hdr {
    u8 pad0[0x22];
    s16 x22;
    u8 pad24[0x390 - 0x24];
    s32 x390;
} Hdr;

extern Hdr text_screen_state;
extern Ent text_screen_pages[];
extern f32 D_0023AAC0[];
extern s32 screen_info[];
s32 D_0021E3DC = 0;

extern s32 libc_strlen(char *);
extern void font_string_width_unscaled(char *, s32);
extern s32 text_screen_slide_ease(f32, f32, f32);
extern f32 func_L00_005AAA18(f32);
extern f32 func_L00_005AAA60(f32);
extern void text_window_init(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00455E78(void *, s32, s32, s32, s64, f32, f32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);

/* Draws one centered line of the text screen, or its dark bar when flags selects it. Mode 0
   holds it in the middle, mode 1 offsets it by t pixels, mode 2 slides it in and mode 3 slides
   it out at progress t; a global bit mirrors the slide direction. */
void func_L00_005AAA88(char *text, s32 mode, s32 color, s32 y, s32 draw_bar, s32 mirrored, s32 row, f32 t) {
    u8 window[0x20];
    s32 center_x;
    s32 mirror;
    f32 shown;
    f32 scale_x;
    f32 scale_y;

    mirror = mirrored & D_0021E3DC;
    center_x = 0;
    font_string_width_unscaled(text, libc_strlen(text));
    scale_x = 1.0f;
    shown = 0.0f;
    scale_y = scale_x;
    switch (mode) {
    case 1:
        center_x = (s32)t;
    case 0:
        shown = 1.0f;
        center_x += screen_info[0] / 2;
        break;
    case 2:
        if (mirror == 0) {
            center_x = text_screen_slide_ease(D_0023AAC0[0], (f32)(screen_info[0] / 2), t);
        } else {
            center_x = screen_info[0] - text_screen_slide_ease(D_0023AAC0[0], (f32)(screen_info[0] / 2), t);
        }
        shown = t;
        goto scale;
    case 3:
        if (mirror == 0) {
            center_x = screen_info[0] - text_screen_slide_ease(D_0023AAC0[0], (f32)(screen_info[0] / 2), 1.0f - t);
        } else {
            center_x = text_screen_slide_ease(D_0023AAC0[0], (f32)(screen_info[0] / 2), 1.0f - t);
        }
        shown = 1.0f - t;
    scale:
        scale_x = func_L00_005AAA18(shown);
        scale_y = func_L00_005AAA60(shown);
        break;
    }
    if (draw_bar == 0) {
        s32 e = text_screen_pages[text_screen_state.x22].x20[row];
        text_window_init(window, y, y + e, -screen_info[0], screen_info[0] * 2, center_x, y + e / 2, text_screen_state.x390, 3);
        func_00455E78(window, color, (s32)text, -1, 0x80000000LL, scale_y, scale_x);
    } else if (draw_bar == 1) {
        draw_screen_rect(y + 2, y + text_screen_pages[text_screen_state.x22].x20[row] - 2, -screen_info[0], screen_info[0] * 2,
                      (s32)(shown * 96.0f) << 24);
    }
}
