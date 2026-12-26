#include "common.h"
#include "names/pal/levels.h"

extern s32 gui_element_set_flags_level(s32, s32, s32);
extern u32 ui_color_pulse_mp(u32, u32, s32, s32, s32, s32);
extern s32 gui_element_set_text_level_pal(s32, u8 *);
extern s32 gui_element_set_color_level_pal(s32, u32);
extern void func_L00_006A1F88(s32, s32);

// Updates a menu item made of two parts, +0x14 (placed at +0x18) and +0x5C (placed at +0x60):
// mode 1 hides both; otherwise both are shown with the mode's colour (3 grey, 4 and others the
// colour at +0x130, 5 blended with `ui_color_pulse_mp`, 6 0x66A6BEFA), and the second part gets
// func_L00_006A1F88 with the byte at +0x134 when +0x128 is set.
void mp_text_row_update(u8 *row) {
    u32 col;
    s32 mode;

    if (*(s32 *)(row + 4) == 0) {
        return;
    }
    if (*(s32 *)(row + 0x14) == 0 && *(s32 *)(row + 0x5C) == 0) {
        return;
    }
    gui_element_set_flags_level(*(s32 *)(row + 0x14), 1, 0);
    if (*(s32 *)(row + 4) == 1) {
        gui_element_set_flags_level(*(s32 *)(row + 0x5C), 1, 0);
        return;
    }
    gui_element_set_flags_level(*(s32 *)(row + 0x5C), 1, 1);
    mode = *(s32 *)(row + 4);
    if (mode == 3) {
        col = 0x80808080;
    } else if (mode == 4) {
        col = *(u32 *)(row + 0x130);
    } else if (mode == 5) {
        col = ui_color_pulse_mp(0x80D6CBBE, 0x66A6BEFA, 0x25, 1, 0, 1);
    } else if (mode == 6) {
        col = 0x66A6BEFA;
    } else {
        col = *(u32 *)(row + 0x130);
    }
    if (*(s32 *)(row + 0x14) != 0 && row[0x18] != 0) {
        gui_element_set_text_level_pal(*(s32 *)(row + 0x14), row + 0x18);
        gui_element_set_color_level_pal(*(s32 *)(row + 0x14), col);
        gui_element_set_flags_level(*(s32 *)(row + 0x14), 1, 1);
    }
    if (*(s32 *)(row + 0x5C) != 0) {
        if (*(s32 *)(row + 0x128) != 0) {
            if (row[0x134] != 0) {
                func_L00_006A1F88(*(s32 *)(row + 0x5C), 1);
            } else {
                func_L00_006A1F88(*(s32 *)(row + 0x5C), 0);
            }
        }
        gui_element_set_text_level_pal(*(s32 *)(row + 0x5C), row + 0x60);
        gui_element_set_color_level_pal(*(s32 *)(row + 0x5C), col);
    }
}
