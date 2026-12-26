#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void des3_crypt_block();                                  /* extern */

/* Method that runs the triple DES block cipher on its arguments and returns 0. */
s32 des3_method_crypt_block_b(void) {
    des3_crypt_block();
    return 0;
}
