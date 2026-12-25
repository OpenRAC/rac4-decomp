#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* C adapted from public RAC4 `gui_text_set_shadow_offset` at1e460f3a; layout offsets measured per destination. */

extern s32 gui_text_type;

/* If the element is a text element (type id `gui_text_type`), stores x and y as its shadow offset and
   returns 1; otherwise returns 0. */
s32 gui_text_set_shadow_offset(void *element, f32 x, f32 y) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_text_type) != 0) {
        *(f32 *)(object + 0x24) = x;
        *(f32 *)(object + 0x28) = y;
        return 1;
    }
    return 0;
}
