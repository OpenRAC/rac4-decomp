/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7648 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_004091D0(const char *);

/* Returns the length of the string s (wrapper for func_004091D0). */
s32 func_L00_005441F0(const char *s) {
    return func_004091D0(s);
}
