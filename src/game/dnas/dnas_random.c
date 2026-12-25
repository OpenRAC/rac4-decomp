/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u64 dnas_random_state;
/* Advances the 64-bit linear congruential generator and returns bits 32 to 62 of the new state. */
s32 dnas_random(void) {
    dnas_random_state = dnas_random_state * 0x5851F42D4C957F2DULL + 1;
    return (dnas_random_state >> 32) & 0x7FFFFFFF;
}
