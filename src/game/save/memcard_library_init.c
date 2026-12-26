#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 mc_init();

/* Calls mc_init, which sets up the memory card library. */
void memcard_library_init(void) {
    mc_init();
}
