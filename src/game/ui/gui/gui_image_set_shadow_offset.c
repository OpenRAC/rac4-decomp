#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_image_type;

// If the object supports `gui_image_type` (checked with the method at +0x14 of its +8
// table), store the two floats at +0x24 and +0x28 and return 1; otherwise
// return 0.
s32 gui_image_set_shadow_offset(void *arg0, f32 fparg0, f32 fparg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32, f32, f32) = *(s32 (**)(void *, s32, f32, f32))(table + 0x14);
    if (method(arg0, gui_image_type, fparg0, fparg1) != 0) {
        *(f32 *)(object + 0x24) = fparg0;
        *(f32 *)(object + 0x28) = fparg1;
        return 1;
    }
    return 0;
}
