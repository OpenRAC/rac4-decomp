#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 gui_element_set_flags_level(s32, s32, s32);
extern u32 ui_color_pulse_mp(u32, u32, s32, s32, s32, s32);
extern s32 gui_element_set_text_level_pal(s32, u8 *);
extern s32 gui_element_set_color_level_pal(s32, u32);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);
extern s32 gui_element_set_size_level(s32, f32, f32);
extern u32 mp_slider_selected_bar_color;

/* Colors the label by state, clamps the value and resizes the bar to the value's fraction of the
   range, keeping its left edge. */
void mp_slider_update(u8 *slider) {
    u32 col;
    s32 mode;
    s32 v;
    s32 lo;
    s32 hi;
    f32 t;
    f32 w;
    f32 len;

    if (*(s32 *)(slider + 4) == 0) {
        return;
    }
    if (*(s32 *)(slider + 0x5C) == 0) {
        return;
    }
    col = 0x80D6CBBE;
    if (*(s32 *)(slider + 0x14) != 0) {
        gui_element_set_flags_level(*(s32 *)(slider + 0x14), 1, *(s32 *)(slider + 4) != 1);
        mode = *(s32 *)(slider + 4);
        if (mode == 3) {
            col = 0x80808080;
        } else if (mode == 5) {
            col = ui_color_pulse_mp(0x80D6CBBE, 0x66A6BEFA, 0x25, 1, 0, 1);
        } else if (mode == 6) {
            col = 0x66A6BEFA;
        }
        gui_element_set_text_level_pal(*(s32 *)(slider + 0x14), slider + 0x18);
        gui_element_set_color_level_pal(*(s32 *)(slider + 0x14), col);
        gui_element_set_flags_level(*(s32 *)(slider + 0x14), 1, 1);
    }
    v = *(s32 *)(slider + 0x70);
    if (*(s32 *)(slider + 0x78) < v) {
        v = *(s32 *)(slider + 0x78);
    }
    if (v < *(s32 *)(slider + 0x74)) {
        v = *(s32 *)(slider + 0x74);
    }
    *(s32 *)(slider + 0x70) = v;
    gui_element_set_flags_level(*(s32 *)(slider + 0x5C), 1, *(s32 *)(slider + 4) != 1);
    if (*(s32 *)(slider + 4) == 1) {
        return;
    }
    hi = *(s32 *)(slider + 0x78);
    lo = *(s32 *)(slider + 0x74);
    t = 1.0f;
    if (lo < hi) {
        t = (f32)(*(s32 *)(slider + 0x70) - lo) / (f32)(hi - lo);
    }
    w = *(f32 *)(slider + 0x68);
    len = w * t;
    gui_element_set_position_mp_menu(*(s32 *)(slider + 0x5C), *(f32 *)(slider + 0x60) - w * (1.0f - t) * 0.5f, *(f32 *)(slider + 0x64));
    gui_element_set_size_level(*(s32 *)(slider + 0x5C), len, *(f32 *)(slider + 0x6C));
    if (col == 0x80D6CBBE) {
        gui_element_set_color_level_pal(*(s32 *)(slider + 0x5C), mp_slider_selected_bar_color);
    } else {
        gui_element_set_color_level_pal(*(s32 *)(slider + 0x5C), col);
    }
}
