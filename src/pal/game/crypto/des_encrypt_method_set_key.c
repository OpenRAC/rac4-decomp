/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

s32 des_set_key_schedule();

s32 des_encrypt_method_set_key(void) {
    des_set_key_schedule();
    return 0;
}
