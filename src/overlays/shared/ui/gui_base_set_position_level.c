#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* C adapted from public RAC4 (OpenRAC/rac4-decomp); same code as src/game/ui/gui/gui_base_set_position.c and other sources on main. */

extern s32 gui_element_type_level;

/* If the element is a plain element (type id `gui_element_type_level`), stores x and y as its position and
   returns 1; otherwise returns 0. */
s32 gui_base_set_position_level(void *element, f32 x, f32 y) {
    u8 *bytes = element;
    u8 *vtable = *(u8 **)(bytes + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_element_type_level) != 0) {
        *(f32 *)(bytes + 0x14) = x;
        *(f32 *)(bytes + 0x18) = y;
        return 1;
    }
    return 0;
}
