#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_group_type;
extern void func_0050CE58(void *, f32, f32, f32, f32);

/* If the element is a group, sets the sub-rectangle (fractions of its own rectangle) that it
   lays its children out in and returns 1; otherwise returns 0. */
s32 gui_group_set_content_rect(void *element, f32 left, f32 right, f32 top, f32 bottom) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_group_type) != 0) {
        func_0050CE58(element, left, right, top, bottom);
        return 1;
    }
    return 0;
}
