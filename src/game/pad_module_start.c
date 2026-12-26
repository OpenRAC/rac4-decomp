#include "common.h"
#include "names/game.h"

void input_pads_init();                                  /* extern */

/* Calls `input_pads_init` and returns 1. */
s32 pad_module_start(void) {
    input_pads_init();
    return 1;
}
