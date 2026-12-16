/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/L00_00533318.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern char D_004A2FA8[];

s32 func_L00_00532E18(s32 arg0)
{
    s32 result = 0;

    if (arg0 != 0) {
        if (*(s32 *)((s8 *)arg0 + 0x2C) == arg0 && *(s32 *)((s8 *)arg0 + 0x28) == (s32)D_004A2FA8) {
            arg0 = 0;
        } else {
            arg0 = 0x212;
        }
        result = arg0;
    }
    return result;
}
