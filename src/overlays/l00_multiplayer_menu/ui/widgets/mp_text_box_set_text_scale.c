#include "common.h"
#include "names/levels.h"
typedef struct {
    u8 pad[0x68];
    s32 count;
    s32 items[1];
} MpTextBox;
extern s32 gui_element_set_text_scale_level(s32, f32);
extern void mp_text_box_wrap_lines(MpTextBox *);
/* Passes a float to every line element and rewraps the text if any accepted it; returns whether
   any did. */
s32 mp_text_box_set_text_scale(MpTextBox *box, f32 value) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < box->count; i++) {
        result |= gui_element_set_text_scale_level(box->items[i], value) != 0;
    }
    if (result == 1) {
        mp_text_box_wrap_lines(box);
    }
    return result;
}
