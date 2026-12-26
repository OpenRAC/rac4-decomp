/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 start;
    u8 pad8[0xC];
    s32 line_y;
    u8 pad18[8];
    s32 widths[11];
} TextScreenLine;

typedef struct {
    u8 pad0[0x22];
    s16 current;
    u8 pad24[0x384 - 0x24];
    f32 duration;
    s32 copies;
    f32 spacing;
} Header;

extern Header text_screen_state;
extern TextScreenLine text_screen_pages[];
s32 text_screen_text_color = 0x70FFFFFF;
f32 text_screen_line_grey_level = 255.0f;

extern s32 timed_entry_has_room(s32, s32 *, s32 *);
extern char *text_screen_find_string(s32);
extern s32 array_sum_s32(s32 *, s32);
extern void text_draw_sliding_line(char *, f32, s32, s32, s32, s32, s32, s32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static __inline__ s32 shade(s32 r, s32 g, s32 b) {
    return 0x80000000 | (b << 16) | (g << 8) | r;
}

/* Draws one line of the current page at a point in its life: it slides in with fading trail copies, stays with a dark
 * outline, then slides out the same way. */
void text_screen_draw_sliding_line(s32 line, f32 progress) {
    s32 index;
    s32 offset;
    char *text;
    s32 y;
    s32 i;
    f32 alpha;
    f32 trail;
    f32 fade;

    if (!timed_entry_has_room(line, &index, &offset)) {
        return;
    }
    text = text_screen_find_string(text_screen_pages[index].start + offset);
    if (text == 0) {
        return;
    }
    if (line == 0) {
        y = text_screen_pages[text_screen_state.current].line_y;
    } else {
        y = text_screen_pages[text_screen_state.current].line_y + array_sum_s32(text_screen_pages[text_screen_state.current].widths, line);
    }
    if (progress > 1.0f - text_screen_state.duration) {
        alpha = (progress - 1.0f + text_screen_state.duration) / text_screen_state.duration;
        alpha = MIN(alpha, 1.0f);
        alpha = MAX(alpha, 0.0f);
        text_draw_sliding_line(text, alpha, 3, text_screen_text_color, y, 1, line % 2, line);
        for (i = text_screen_state.copies; i >= 0; i--) {
            s32 grey;

            fade = (f32)(text_screen_state.copies - i) / (f32)text_screen_state.copies;
            trail = (progress - 1.0f + text_screen_state.duration) / text_screen_state.duration + (f32)i * text_screen_state.spacing;
            trail = MIN(trail, 1.0f);
            trail = MAX(trail, 0.0f);
            fade *= sqrt_asm(sqrt_asm(1.0f - progress));
            grey = (s32)(text_screen_line_grey_level * fade);
            text_draw_sliding_line(text, trail, 3, shade(grey, grey, grey), y, 0, line % 2, line);
        }
    } else if (progress < text_screen_state.duration) {
        alpha = progress / text_screen_state.duration;
        alpha = MIN(alpha, 1.0f);
        alpha = MAX(alpha, 0.0f);
        text_draw_sliding_line(text, alpha, 2, text_screen_text_color, y, 1, line % 2, line);
        for (i = text_screen_state.copies; i >= 0; i--) {
            s32 grey;

            fade = (f32)(text_screen_state.copies - i) / (f32)text_screen_state.copies;
            trail = progress / text_screen_state.duration - (f32)i * text_screen_state.spacing;
            trail = MIN(trail, 1.0f);
            trail = MAX(trail, 0.0f);
            fade *= sqrt_asm(sqrt_asm(progress));
            grey = (s32)(text_screen_line_grey_level * fade);
            text_draw_sliding_line(text, trail, 2, shade(grey, grey, grey), y, 0, line % 2, line);
        }
    } else {
        text_draw_sliding_line(text, 1.0f, 0, text_screen_text_color, y, 1, line % 2, line);
        text_draw_sliding_line(text, -2.2f, 1, 0x80000000, y - 2, 0, line % 2, line);
        text_draw_sliding_line(text, 0.0f, 1, 0x80000000, y - 2, 0, line % 2, line);
        text_draw_sliding_line(text, 2.2f, 1, 0x80000000, y - 2, 0, line % 2, line);
        text_draw_sliding_line(text, -2.2f, 1, 0x80000000, y + 2, 0, line % 2, line);
        text_draw_sliding_line(text, 0.0f, 1, 0x80000000, y + 2, 0, line % 2, line);
        text_draw_sliding_line(text, 2.2f, 1, 0x80000000, y + 2, 0, line % 2, line);
        text_draw_sliding_line(text, 1.0f, 0, text_screen_text_color, y, 0, line % 2, line);
    }
}
