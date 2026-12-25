/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 dme_random_state[];
extern u32 dme_random_right;
extern u32 dme_random_left;
extern u32 dme_random_output;
extern void dme_twist_random_state(void);

/* Returns the next random word: draws from the generator state and mixes it into three saved
   values. */
u32 dme_random_word(void) {
    u32 drawn;
    u32 right;
    u32 left;

    if (++dme_random_state[625] >= 0x270) {
        dme_twist_random_state();
    }
    drawn = dme_random_output ^ dme_random_state[dme_random_state[625]];
    right = ((dme_random_right << 25) | (dme_random_right >> 7)) ^ drawn;
    left = ((drawn << 7) | (drawn >> 25)) ^ dme_random_left;
    dme_random_right = right;
    dme_random_left = left;
    dme_random_output = (right & drawn) | (left & ~drawn);
    return dme_random_output;
}
