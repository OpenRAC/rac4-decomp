#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 start;
    u8 pad8[8];
    s32 x10;
    s32 left;
    u8 pad18[8];
    s32 widths[11];
} Entry;

typedef struct {
    u8 pad0[0x22];
    s16 current;
    u8 pad24[0x390 - 0x24];
    s32 font;
} Header;

extern Header text_screen_state;
extern Entry text_screen_pages[];
extern s32 screen_info[];
s32 D_0021E3D0 = 0;

extern s32 func_004469E8(s32, s32 *, s32 *);
extern s32 func_L00_005AB248(s32);
extern void func_004E7990(s32, u64, s32);
extern s32 array_sum_s32(s32 *, s32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);
extern void text_window_init(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00455E78(void *, s32, s32, s32, s64, f32, f32);
extern s32 color_mix(s32, s32, f32);

/* Draw a column background, shadow and centered text with an opacity ramp. */
void func_L00_005AADD0(s32 column, f32 opacity)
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

    if (!func_004469E8(column, &index, &offset)) {
        return;
    }
    text = func_L00_005AB248(text_screen_pages[index].start + offset);
    if (!text) {
        return;
    }
    func_004E7990(0x47, 0x33001, 0);
    prefix = array_sum_s32(text_screen_pages[text_screen_state.current].widths, column);
    left = text_screen_pages[text_screen_state.current].left + prefix;
    draw_screen_rect(left + 2, left + text_screen_pages[text_screen_state.current].widths[column] - 2, 0, screen_info[0], (s32)(opacity * 96.0f) << 24);
    height = screen_info[0] + 2;
    inset = (s32)(screen_info[0] * 0.03f);
    width = text_screen_pages[text_screen_state.current].widths[column];
    text_window_init(buf, left, left + width, inset + 2, height - inset, screen_info[0] / 2 + 2, left + width / 2 + 1, text_screen_state.font, 3);
    func_00455E78(buf, color_mix(0, -0x80000000, opacity), text, -1, 0x80000000LL, 1.0f, 1.0f);
    text_window_init(buf, left, left + text_screen_pages[text_screen_state.current].widths[column], inset, screen_info[0] - inset, screen_info[0] / 2, left + text_screen_pages[text_screen_state.current].widths[column] / 2, text_screen_state.font, 3);
    func_00455E78(buf, color_mix(D_0021E3D0 & 0xFFFFFF, D_0021E3D0, opacity), text, -1, 0x80000000LL, 1.0f, 1.0f);
}

