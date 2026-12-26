#include "common.h"
#include "names/game.h"

void des_set_key_decrypt();                                  /* extern */

/* Calls the DES decryption key setup `des_set_key_decrypt` with the arguments passed through and returns
   0. */
s32 func_L00_00531480(void) {
    des_set_key_decrypt();
    return 0;
}
