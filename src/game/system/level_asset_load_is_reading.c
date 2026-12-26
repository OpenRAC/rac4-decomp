#include "common.h"
#include "names/game.h"

extern u8 D_001711BA[];

// Return the byte at D_001711BA.
u8 level_asset_load_is_reading(void) {
    return D_001711BA[0];
}
