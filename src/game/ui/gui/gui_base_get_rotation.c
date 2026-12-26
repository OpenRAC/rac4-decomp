#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_element_type;

/* If the object supports `gui_element_type` (checked with the method at +0x14 of its +8 table), store the float at +0x10 into arg1 and return 1; otherwise return 0. */
s32 gui_base_get_rotation(void *arg0, f32 *arg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(arg0, gui_element_type) != 0) {
        *arg1 = *(f32 *)(object + 0x10);
        return 1;
    }
    return 0;
}
