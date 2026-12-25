/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u64 dnas_random_state_mp;

/* Sets the state of the random generator to the seed. */
void dnas_random_seed_mp(u32 seed)
{
    dnas_random_state_mp = seed;
}
