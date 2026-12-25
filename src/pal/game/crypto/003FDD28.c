/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

s32 des_crypt_block();

s32 func_003FDD28__pal(void) {
    des_crypt_block();
    return 0;
}
