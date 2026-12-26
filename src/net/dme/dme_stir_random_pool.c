/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void dme_collect_entropy(u32 *);
extern void dme_seed_random_words(u32 *, u32);

/* Stirs the address of the caller's block and the four hardware counters into the pool of random bytes. */
void dme_stir_random_pool(u32 seed) {
    u32 pool[64];

    dme_collect_entropy(pool);
    pool[13] = seed;
    seed = *(volatile u32 *)0x10000000;
    pool[14] = seed;
    seed = *(volatile u32 *)0x10000800;
    pool[15] = seed;
    seed = *(volatile u32 *)0x10001000;
    pool[16] = seed;
    seed = *(volatile u32 *)0x10001800;
    pool[17] = seed;
    dme_seed_random_words(pool, 0x40);
}
