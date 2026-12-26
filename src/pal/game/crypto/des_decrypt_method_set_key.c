/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

s32 des_set_key_decrypt();

s32 des_decrypt_method_set_key(void) {
    des_set_key_decrypt();
    return 0;
}
