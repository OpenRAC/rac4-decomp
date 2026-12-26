/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

s32 des_crypt_block();

s32 des_decrypt_method_crypt(void) {
    des_crypt_block();
    return 0;
}
