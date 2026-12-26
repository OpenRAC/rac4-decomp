#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* C adapted from public RAC4 (OpenRAC/rac4-decomp); same code as src/game/ui/gui/gui_base_set_position.c and other sources on main. */

extern s32 gui_text_box_type_level;

/* If the object is of the type identified by `gui_text_box_type_level`, stores the two floats at +0x14 and
   +0x18 and returns 1; otherwise returns 0. */
s32 gui_text_box_set_position_level(void *arg0, f32 fparg0, f32 fparg1) {
    u8 *object = arg0;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(arg0, gui_text_box_type_level) != 0) {
        *(f32 *)(object + 0x14) = fparg0;
        *(f32 *)(object + 0x18) = fparg1;
        return 1;
    }
    return 0;
}
