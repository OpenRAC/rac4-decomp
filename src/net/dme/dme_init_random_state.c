/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 mt[625]; s32 mti; } MersenneState;
extern MersenneState dme_random_state;
/* Seeds the 624-word random state from one value by repeated multiplication by 69069; the seed
   is made odd. */
void dme_init_random_state(u32 seed) {
    s32 i;
    u32 *word = dme_random_state.mt;
    seed |= 1;
    dme_random_state.mti = 0x26F;
    *word++ = seed;
    for (i = 0x26F; i != 0; i--) {
        seed *= 69069;
        *word++ = seed;
    }
}
