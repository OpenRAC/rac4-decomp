#include "common.h"
#include "names/game.h"

/* Zeroes three consecutive words at offsets 0, 4, 8 in the given pointer. */
void bigint_init(s32 *arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
}
