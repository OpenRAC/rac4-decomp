/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/pal/game.h"

s32 ecb_get_iv_length(void *object, s32 *output) {
    s32 value = *(s32 *)((u8 *)object + 4);
    *output = value;
    return value != 0 ? 0 : 11;
}
