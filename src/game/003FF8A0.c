/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7050 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern u8 D_003CCEC8[];

/* Stores the address of the table D_003CCEC8 in *arg0 and returns 1.
 * Parameter arg0 receives the table. */
s32 func_003FF8A0(void **out) {
    *out = D_003CCEC8;
    return 1;
}
