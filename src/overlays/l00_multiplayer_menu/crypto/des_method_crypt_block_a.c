#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void des_crypt_block();                                  /* extern */

/* Method that runs the single DES block cipher on its arguments and returns 0. */
s32 des_method_crypt_block_a(void) {
    des_crypt_block();
    return 0;
}
