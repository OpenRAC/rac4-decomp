/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/crypto_obj_validate.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char crypto_obj_type_tag[];

/* Checks that a crypto object's self pointer (+0x2C) and type tag (+0x28) are right; null
   passes. Returns 0 when valid, else 0x212. */
s32 crypto_obj_validate(s32 object)
{
    s32 result = 0;

    if (object != 0) {
        if (*(s32 *)((s8 *)object + 0x2C) == object && *(s32 *)((s8 *)object + 0x28) == (s32)crypto_obj_type_tag) {
            object = 0;
        } else {
            object = 0x212;
        }
        result = object;
    }
    return result;
}
