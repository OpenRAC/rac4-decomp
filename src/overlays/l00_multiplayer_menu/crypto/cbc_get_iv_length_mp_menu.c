/* cflags: -fno-schedule-insns */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/cbc_get_iv_length_mp_menu.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/levels.h"

/* Stores the word at +0xC of the object in `value_out` and returns 0, or 11 when that word is zero. */
s32 cbc_get_iv_length_mp_menu(void *object, s32 *value_out) {
    s32 value = *(s32 *)((u8 *)object + 12);
    *value_out = value;
    return value != 0 ? 0 : 11;
}
