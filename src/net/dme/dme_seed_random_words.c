/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 dme_random_state[];

/* Fills the random state from up to 623 seed words, mixing each with a rotate and multiply. */
void dme_seed_random_words(s32 *seeds, u32 count) {
    u32 *word;
    s32 *seed;
    u32 remaining;
    u32 mix;
    s32 left;

    remaining = (count >= 0x270U) ? 0x26FU : count;
    seed = seeds;
    word = dme_random_state;
    mix = -1;
    word[625] = 0x26F;
    word[0] = mix;
    word += 1;
    left = 0x270;
    do {
        if (remaining != 0) {
            mix ^= *seed;
            seed += 1;
            remaining -= 1;
        }
        mix = (mix >> 0x1B) | (mix << 5);
        left -= 1;
        mix *= 0x10DCD;
        *word = mix;
        word += 1;
    } while (left != 0);
}
