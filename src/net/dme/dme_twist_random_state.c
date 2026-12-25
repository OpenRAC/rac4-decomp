/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_random_state[];
extern void dme_seed_random();

/* Refreshes the 624-word generator with the Mersenne Twister recurrence, seeding it first if it
   never was. */
void dme_twist_random_state(void) {
    u32 *word = (u32 *)dme_random_state;
    u32 *far_word = word + 397;
    u32 *next_word = word + 2;
    u32 current;
    u32 next_value;
    s32 left;

    if (dme_random_state[625] >= 0x271) {
        dme_seed_random(0x3579ABCD);
    }
    dme_random_state[625] = 0;
    current = word[0];
    next_value = word[1];
    left = 0xE3;
    do {
        u32 t = *far_word++ ^ (((current & 0x80000000) | (next_value & 0x7FFFFFFF)) >> 1);
        left--;
        *word++ = (next_value & 1) ? (t ^ 0x9908B0DF) : t;
        current = next_value;
        next_value = *next_word++;
    } while (left != 0);
    far_word = (u32 *)dme_random_state;
    left = 0x18C;
    do {
        u32 t = *far_word++ ^ (((current & 0x80000000) | (next_value & 0x7FFFFFFF)) >> 1);
        left--;
        *word++ = (next_value & 1) ? (t ^ 0x9908B0DF) : t;
        current = next_value;
        next_value = *next_word++;
    } while (left != 0);
    next_value = dme_random_state[0];
    {
    u32 t = *far_word ^ (((current & 0x80000000) | (next_value & 0x7FFFFFFF)) >> 1);
    if (next_value & 1) {
        t ^= 0x9908B0DF;
    }
    *word = t;
    }
}
