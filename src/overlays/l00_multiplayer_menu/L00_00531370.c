/* cflags: -fno-schedule-insns */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/L00_00531870.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

s32 func_L00_00531370(void *object, s32 *output) {
    s32 value = *(s32 *)((u8 *)object + 12);
    *output = value;
    return value != 0 ? 0 : 11;
}
