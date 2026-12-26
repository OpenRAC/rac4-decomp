#include "common.h"
#include "names/pal/game.h"

extern void input_pads_init(void);

// Runs `input_pads_init` and returns 1.
s32 func_L00_005CD6E8(void) {
    input_pads_init();
    return 1;
}
