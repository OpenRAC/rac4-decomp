/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

s32 des3_crypt_block();

s32 des3_encrypt_method_crypt(void) {
    des3_crypt_block();
    return 0;
}
