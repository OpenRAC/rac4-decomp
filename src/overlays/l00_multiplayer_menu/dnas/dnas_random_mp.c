/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern u64 dnas_random_state_mp;
/* Advances the 64-bit linear congruential generator and returns a 31-bit value from its upper
   half. */
s32 dnas_random_mp(void) {
    dnas_random_state_mp = dnas_random_state_mp * 0x5851F42D4C957F2DULL + 1;
    return (dnas_random_state_mp >> 32) & 0x7FFFFFFF;
}
