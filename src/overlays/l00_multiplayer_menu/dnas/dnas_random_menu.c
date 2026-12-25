/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern u64 dnas_random_state;
/* Advances the 64-bit linear congruential generator and returns a nonnegative 31-bit value. */
s32 dnas_random_menu(void) {
    dnas_random_state = dnas_random_state * 0x5851F42D4C957F2DULL + 1;
    return (dnas_random_state >> 32) & 0x7FFFFFFF;
}
