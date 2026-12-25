/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

s32 des_set_key_decrypt();

s32 func_003FDCA0__pal(void) {
    des_set_key_decrypt();
    return 0;
}
