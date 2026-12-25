/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7648 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern s32 rsa_public_update(const char *);

/* Returns the length of the string s (wrapper for `rsa_public_update`). */
s32 func_L00_005441F0(const char *s) {
    return rsa_public_update(s);
}
