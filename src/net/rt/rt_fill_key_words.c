/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

s32 dme_random_word(void);
void rt_init_key_generator(void);

/* Fills the sixteen words at words with random values, seeding the generator first. */
void rt_fill_key_words(s32 *words) {
    u8 i;

    rt_init_key_generator();
    for (i = 0; i < 16; i++) {
        words[i] = dme_random_word();
    }
}
