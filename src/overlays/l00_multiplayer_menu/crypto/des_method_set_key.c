#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void des_set_key_schedule();                                  /* extern */

/* Method that builds a DES key schedule from its arguments and returns 0. */
s32 des_method_set_key(void) {
    des_set_key_schedule();
    return 0;
}
