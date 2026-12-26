#include "common.h"
#include "names/game.h"

/* Sets the loader to state 8, which its update turns back to idle once the disc is free. */
s32 image_loader_cancel(s32 *state) {
    *state = 8;
    return 1;
}
