/* cflags: -ffast-math @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Ent {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C;
    u8 pad20[0x28];
    s32 x48;
} Ent;

typedef struct Hdr {
    u8 *x0[2];
    u8 pad8[0x1C - 0x8];
    u16 x1C;
    u8 pad1E[0x22 - 0x1E];
    s16 x22;
    u8 pad24[0x26 - 0x24];
    s16 x26;
    u8 pad28[0x2C - 0x28];
    s32 x2C;
    s32 x30;
    s32 x34;
    u8 pad38[0x378 - 0x38];
    s32 x378;
    s32 x37C;
} Hdr;

extern Hdr text_screen_state;
extern Ent text_screen_pages[];
extern void *D_001DFD74[];
s32 D_0021E458 = 0;
extern f32 view_black_fade;

extern void texture_uploads_frame_begin(s32);
extern void texture_add_upload_pal(void *, void *, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_column(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void screen_fill_color(s32, s32, s32, s32);
extern void dma_close_draw_section(void);

void text_screen_draw(void) {
    s32 i;
    s32 next;
    s32 j;
    s32 n;
    f32 f;
    f32 a;

    if (text_screen_state.x26 != 0) {
        texture_uploads_frame_begin(0);
        texture_add_upload_pal(text_screen_state.x0[(s16)(text_screen_state.x1C ^ 1)] + 0x10, D_001DFD74[0], 0x200, 0x1A0);
        text_screen_draw_title();
        switch (text_screen_pages[text_screen_state.x22].x18) {
        case 0:
            for (i = 0; i < text_screen_pages[text_screen_state.x22].x1C; i++) {
                n = (D_0021E458 * 5 + 2) / 6;
                if (text_screen_state.x2C < n) {
                    f = (f32)text_screen_state.x2C / (f32)n;
                } else if (text_screen_pages[text_screen_state.x22].x48 - n < text_screen_state.x2C) {
                    f = (f32)(text_screen_pages[text_screen_state.x22].x48 - text_screen_state.x2C) / (f32)n;
                } else {
                    f = 1.0f;
                }
                text_screen_draw_column(i, f);
            }
            break;
        case 1:
        case 2:
            for (j = 0; j < text_screen_pages[text_screen_state.x22].x1C; j = next) {
                next = j + 1;
                text_screen_draw_sliding_line(j, 1.0f - ((f32)text_screen_state.x2C - (f32)(text_screen_pages[text_screen_state.x22].x1C - next) * (f32)text_screen_state.x378) / (f32)text_screen_state.x37C);
            }
            break;
        }
        a = 0.0f;
        if (text_screen_state.x30 == 0) {
            a = 1.0f;
        } else if (text_screen_state.x34 % 3 == 2 && text_screen_state.x2C < (n = (D_0021E458 * 5 + 2) / 6)) {
            f32 num = text_screen_state.x2C - 1;
            f32 r = num / (f32)n;
            a = MAX(MIN(1.0f - r, 1.0f), 0.0f);
        } else if (text_screen_state.x34 % 3 == 0 && text_screen_state.x30 - (n = (D_0021E458 * 5 + 2) / 6) < text_screen_state.x2C) {
            f32 num = text_screen_state.x30 - text_screen_state.x2C - 1;
            f32 r = num / (f32)n;
            a = MAX(MIN(1.0f - r, 1.0f), 0.0f);
        }
        screen_fill_color(0, 0, 0, (s32)(a * 255.0f));
        dma_close_draw_section();
    } else {
        screen_fill_color(0, 0, 0, (s32)(view_black_fade * 128.0f));
    }
}
