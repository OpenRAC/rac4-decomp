#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_006A7378(void *, s32);
extern s32 gui_text_box_type_level;

// If the object supports `gui_text_box_type_level` (checked with the method at +0x14 of its +8 table), call func_006A7378 with the object and arg1 and return 1; otherwise return 0.
s32 gui_text_box_get_line_height_level(void *arg0, s32 arg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(object, gui_text_box_type_level) != 0) {
        func_006A7378(object, arg1);
        return 1;
    }
    return 0;
}
