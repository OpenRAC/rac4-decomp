/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 rounds;
    void *encrypt;
    void *decrypt;
    u32 key[44];
} Context;

/* A key: the address of its bytes, and how many there are. */
typedef struct {
    u32 data;
    u32 size;
} Key;

extern u8 rc6_next_schedule_index[];
extern u8 rc6_next_key_index[];
extern u32 rc6_initial_schedule[];

extern void mem_set_checked(void *, s32, s32);
extern void mem_copy_checked(void *, const void *, s32);

/* Turn a word left by 3 bits. */
#define ROTL3(x) (((x) << 3) | ((x) >> 29))
/* Turn a word left by n bits; bits is the size of a word. */
#define ROTL(x, n) (((x) >> (bits - (n))) | ((x) << (n)))

/* The sum of the two running words. */
static __inline__ u32 add(u32 a, u32 b) {
    return a + b;
}

/* Mixes one word of the key into the schedule; the two tables give the next places in both. */
#define MIX(K, W) \
    a = K[i] = ROTL3(K[i] + (a + b)); \
    b = add(a, b); \
    i = D_003CF5D8[i]; \
    b = W[j] = ROTL(W[j] + b, b); \
    j = next[j];

/* Makes the RC6 key schedule of the context from a key of 1 to 255 bytes. */
s32 rc6_set_key(Context *ctx, const Key *key, s32 rounds) {
    u32 words[64];
    u8 next[256];
    u32 size = key->size;
    u32 bits = 32;
    u32 count;
    s32 left;
    u32 data;
    u32 *schedule;
    u32 a, b, i, j;

    if (size - 1 >= 0xFF) {
        return 12;
    }
    count = (size + 3) >> 2;
    data = key->data;
    ctx->rounds = rounds;
    *(u32 *)(count * 4 + (u32)words - 4) = 0;
    schedule = ctx->key;
    mem_copy_checked(words, (const void *)data, size);
    mem_copy_checked(next, rc6_next_key_index, count);
    *(u8 *)(count + (u32)next - 1) = 0;
    mem_copy_checked(schedule, rc6_initial_schedule, (rounds * 2 + 4) * 4);
    left = rounds * 2 + 4;
    if (left < count) {
        left = count;
    }
    a = b = i = j = 0;
    for (; left > 0; left--) {
        MIX(schedule, words)
        MIX(schedule, words)
        MIX(schedule, words)
    }
    mem_set_checked(words, 0, sizeof(words));
    return 0;
}
