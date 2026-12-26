#include "common.h"
#include "names/game.h"

void des_crypt_block();                                  /* extern */

/* Calls the DES block routine `des_crypt_block` with the arguments passed through and returns 0. */
s32 func_L00_005314A0(void) {
    des_crypt_block();
    return 0;
}
