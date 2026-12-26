#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u64 dnas_random_state_view[];
#define D_003CA120 (D_003CA120_[0])

/* Sets the random generator's state to the low 32 bits of the argument. */
void dnas_random_seed(s64 seed) {
    dnas_random_state = (u64) (seed << 0x20) >> 0x20;
}
