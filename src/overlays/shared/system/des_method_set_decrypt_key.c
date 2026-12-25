#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void des_set_key_decrypt();                                  /* extern */

/* Calls the DES decryption key setup `des_set_key_decrypt` with the arguments passed through and returns
   0. */
s32 des_method_set_decrypt_key(void) {
    des_set_key_decrypt();
    return 0;
}
