#include "common.h"
#include "names/game.h"

extern u8 D_0021DAF1;

/* Returns the byte at D_0021DAF1. */
u8 vendor_unlock_progress_get(void) {
    return D_0021DAF1;
}
