#include "common.h"
#include "names/game.h"

void des3_crypt_block();                                  /* extern */

/* Method that runs the triple DES block cipher on its arguments and returns 0. */
s32 func_L00_005315A0(void) {
    des3_crypt_block();
    return 0;
}
