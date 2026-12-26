#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_text_box_type;
extern void gui_element_set_alignment(void *arg0, s32 arg1, s32 arg2);

/* If the object supports `gui_text_box_type`, call `gui_element_set_alignment` on it with arg1 and arg2 and return 1; otherwise return 0. */
s32 gui_text_box_set_alignment(void *handle, s32 arg1, s32 arg2) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_text_box_type) != 0) {
        gui_element_set_alignment(handle, arg1, arg2);
        return 1;
    }
    return 0;
}
