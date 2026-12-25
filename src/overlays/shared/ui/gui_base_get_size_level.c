#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* If the object supports `gui_element_type_level` (checked with the method at +0x14 of its +8 table), store the float at +0x1C into *width and the float at +0x20 into *height and return 1; otherwise return 0. */
extern s32 gui_element_type_level;
s32 gui_base_get_size_level(void *element, f32 *width, f32 *height) {
    u8 *bytes = element;
    u8 *vtable = *(u8 **)(bytes + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_element_type_level) != 0) {
        *width = *(f32 *)(bytes + 0x1C);
        *height = *(f32 *)(bytes + 0x20);
        return 1;
    }
    return 0;
}
