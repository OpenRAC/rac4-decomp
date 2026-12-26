#include "common.h"
#include "names/levels.h"

extern s32 D_00220474;

/* If the object supports D_00220474 (checked with the method at +0x14 of its +8 table), store the float at +0x10 into arg1 and return 1; otherwise return 0. */
s32 gui_image_get_rotation_level(void *arg0, f32 *arg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(arg0, D_00220474) != 0) {
        *arg1 = *(f32 *)(object + 0x10);
        return 1;
    }
    return 0;
}
