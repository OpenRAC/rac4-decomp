/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004CC0A8 (src/levels/39_multiplayer_menu/L39_004CBF70.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern void ssl3_free(void);

/* Passes the call on to one other function. The arguments stay in their registers. Levels share
   the code of this wrapper and call other functions with it. */
void func_L00_00508570(void) {
    ssl3_free();
}
