#include "common.h"
#include "names/game.h"

void des_crypt_block();                                  /* extern */

/* Method that runs the single DES block cipher on its arguments and returns 0. */
s32 func_L00_00531508(void) {
    des_crypt_block();
    return 0;
}
