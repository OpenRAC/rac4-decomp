#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void libc_sprintf(void *, void *, s32);
extern s32 gui_element_set_flags_level(s32, s32, s32);
extern s32 gui_element_set_text_level_pal(s32, u8 *);
extern s32 gui_element_set_color_level_pal(s32, u32);
extern s32 text_get(s32);
extern s32 ui_color_pulse_mp(s32, s32, s32, s32, s32, s32);
extern char mp_spinner_value_format[];

/* Applies the state color to the label and value elements and formats the value text, using a
   per-value format string when one is set for it. */
void mp_spinner_update(u8 *item) {
    s32 color;
    s32 type;
    s32 count;
    if (*(s32 *)(item + 4) == 0) return;
    if (*(u8 **)(item + 0x14) == 0 && *(u8 **)(item + 0x5C) == 0) return;
    if (*(s32 *)(item + 4) == 1) {
        if (*(u8 **)(item + 0x14) != 0) gui_element_set_flags_level((s32)*(u8 **)(item + 0x14), 1, 0);
        if (*(u8 **)(item + 0x5C) != 0) gui_element_set_flags_level((s32)*(u8 **)(item + 0x5C), 1, 0);
        return;
    }
    if (*(u8 **)(item + 0x14) != 0) gui_element_set_flags_level((s32)*(u8 **)(item + 0x14), 1, 1);
    if (*(u8 **)(item + 0x5C) != 0) gui_element_set_flags_level((s32)*(u8 **)(item + 0x5C), 1, 1);
    type = *(s32 *)(item + 4);
    if (type == 3) color = 0x80808080;
    else if (type == 4) color = 0x80D6CBBE;
    else if (type == 5) color = ui_color_pulse_mp(0x80D6CBBE, 0x66A6BEFA, 0x25, 1, 0, 1);
    else if (type == 6) color = 0x66A6BEFA;
    else color = 0x80D6CBBE;
    if (*(u8 **)(item + 0x14) != 0) {
        gui_element_set_color_level_pal((s32)*(u8 **)(item + 0x14), color);
        gui_element_set_text_level_pal((s32)*(u8 **)(item + 0x14), item + 0x18);
    }
    if (*(u8 **)(item + 0x5C) == 0) return;
    gui_element_set_color_level_pal((s32)*(u8 **)(item + 0x5C), color);
    count = *(s32 *)(item + 0x60);
    if (count == 0 && *(s32 *)(item + 0xA0) >= 0) libc_sprintf(item + 0x75, (void *)text_get(*(s32 *)(item + 0xA0)), *(s32 *)(item + 0x60));
    else if (count == 1 && *(s32 *)(item + 0xA4) >= 0) libc_sprintf(item + 0x75, (void *)text_get(*(s32 *)(item + 0xA4)), *(s32 *)(item + 0x60));
    else if (count >= 2 && *(s32 *)(item + 0xA8) >= 0) libc_sprintf(item + 0x75, (void *)text_get(*(s32 *)(item + 0xA8)), *(s32 *)(item + 0x60));
    else libc_sprintf(item + 0x75, mp_spinner_value_format, *(s32 *)(item + 0x60));
    gui_element_set_text_level_pal((s32)*(u8 **)(item + 0x5C), item + 0x75);
    count = *(s32 *)(item + 0x60);
    *(s32 *)(item + 0x64) = count;
}
