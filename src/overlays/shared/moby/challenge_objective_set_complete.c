#include "common.h"
#include "names/levels.h"

/* Sets bit 4 of the moby byte at +0xBE. */
void challenge_objective_set_complete(u8 *moby) {
    moby[0xBE] |= 4;
}
