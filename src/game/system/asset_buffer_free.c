#include "common.h"
#include "names/game.h"

// Clear the byte the argument points to.
void asset_buffer_free(s8 *arg0) {
    *arg0 = 0;
}
