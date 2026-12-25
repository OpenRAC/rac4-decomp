/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"



extern u64 dnas_random_state;

/* Sets the random generator's 64-bit state to the low 32 bits of the seed. */
void dnas_set_random_seed(s64 seed) {
    dnas_random_state = ((u64)seed << 0x20) >> 0x20;
}
