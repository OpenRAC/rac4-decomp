#include "common.h"
#include "names/game.h"

void des_set_key_schedule();                                  /* extern */

/* Method that builds a DES key schedule from its arguments and returns 0. */
s32 func_L00_005314E8(void) {
    des_set_key_schedule();
    return 0;
}
