#include "common.h"
#include "names/game.h"

void input_pads_init();                                  /* extern */

/* Calls `input_pads_init` and returns 1. */
s32 func_00460138(void) {
    input_pads_init();
    return 1;
}
