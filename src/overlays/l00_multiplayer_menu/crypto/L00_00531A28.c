/* cflags: -fno-schedule-insns */
#include "common.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/crypto/ecb_get_iv_length.c (85133d8c). */
s32 func_L00_00531A28(void *object, s32 *output) {
    s32 value = *(s32 *)((u8 *)object + 4);
    *output = value;
    return value != 0 ? 0 : 11;
}
