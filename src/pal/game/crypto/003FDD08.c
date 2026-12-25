/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

s32 des_set_key_schedule();

s32 func_003FDD08__pal(void) {
    des_set_key_schedule();
    return 0;
}
