#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* If the object supports `gui_text_box_type_level` (checked with the method at +0x14 of its +8 table), call func_006A7390 with the object and the two arguments and return 1; otherwise return 0. */
extern void func_006A7390(void *arg0, s32 arg1, s32 arg2);
extern s32 gui_text_box_type_level;
s32 gui_text_box_get_end_position_level(void *arg0, s32 arg1, s32 arg2) {
    u8 *object = arg0;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(arg0, gui_text_box_type_level) != 0) {
        func_006A7390(arg0, arg1, arg2);
        return 1;
    }
    return 0;
}
