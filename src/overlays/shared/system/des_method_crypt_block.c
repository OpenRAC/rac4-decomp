#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void des_crypt_block();                                  /* extern */

/* Calls the DES block routine `des_crypt_block` with the arguments passed through and returns 0. */
s32 des_method_crypt_block(void) {
    des_crypt_block();
    return 0;
}
