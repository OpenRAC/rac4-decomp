#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern f32 (**class_vtable_get(s32, s32, s32))(u8 *);
/* Returns a moby's switch value: the class's own query when it has one, else 1 when flag 4 of
   byte +0xBE is set and 0 otherwise. */
f32 moby_get_switch_value(u8 *moby) {
    f32 (**table)(u8 *);
    f32 value;
    if (moby == 0) return 0.0f;
    table = class_vtable_get(*(s16 *)(moby + 0xBC), 0x14, 8);
    if (table != 0) return (*table)(moby);
    value = 0.0f;
    if (moby[0xBE] & 4) value = 1.0f;
    return value;
}
