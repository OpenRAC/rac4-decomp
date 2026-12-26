/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/pal/levels.h"

s32 cbc_get_iv_length_mp_menu(void *object, s32 *output) {
    s32 value = *(s32 *)((u8 *)object + 12);
    *output = value;
    return value != 0 ? 0 : 11;
}
