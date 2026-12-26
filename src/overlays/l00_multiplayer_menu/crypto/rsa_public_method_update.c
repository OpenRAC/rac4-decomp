/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7648 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 rsa_public_update(const char *);

/* Passes its argument on to rsa_public_update and returns the result. */
s32 rsa_public_method_update(const char *s) {
    return rsa_public_update(s);
}
