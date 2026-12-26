/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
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
    void *data;
    u32 size;
} Key;

extern u32 rc6_initial_schedule[];

extern void mem_set_checked(void *, s32, s32);
extern void mem_copy_checked(void *, const void *, s32);

/* Turn a word left by 3 bits. */
#define ROTL3(x) (((x) << 3) | ((x) >> 29))
/* Turn a word left by n bits; bits is the size of a word. */
#define ROTL(x, n) (((x) >> (bits - (n))) | ((x) << (n)))

/* Mixes word j of the key into word i of the schedule. */
#define MIX(i, j) \
    schedule[i] += a + b; \
    a = schedule[i] = ROTL3(schedule[i]); \
    n = a + b; \
    words[j] += n; \
    b = words[j] = ROTL(words[j], n);

/* Makes the RC6 key schedule of the context from a key of 128 bits: three passes over the 44 words. The copy of the key and the two running words are cleared at the end. */
s32 rc6_set_key_128(Context *ctx, const Key *key, s32 rounds) {
    u32 words[4];
    u32 *schedule;
    const void *data = key->data;
    u32 bits = 32;
    u32 a, b, n;
    s32 i;

    ctx->rounds = rounds;
    schedule = ctx->key;
    mem_copy_checked(words, data, sizeof(words));
    mem_copy_checked(schedule, rc6_initial_schedule, (rounds * 2 + 4) * 4);
    a = b = 0;
    for (i = 0; i < 3; i++) {
        MIX(0, 0)
        MIX(1, 1)
        MIX(2, 2)
        MIX(3, 3)
        MIX(4, 0)
        MIX(5, 1)
        MIX(6, 2)
        MIX(7, 3)
        MIX(8, 0)
        MIX(9, 1)
        MIX(10, 2)
        MIX(11, 3)
        MIX(12, 0)
        MIX(13, 1)
        MIX(14, 2)
        MIX(15, 3)
        MIX(16, 0)
        MIX(17, 1)
        MIX(18, 2)
        MIX(19, 3)
        MIX(20, 0)
        MIX(21, 1)
        MIX(22, 2)
        MIX(23, 3)
        MIX(24, 0)
        MIX(25, 1)
        MIX(26, 2)
        MIX(27, 3)
        MIX(28, 0)
        MIX(29, 1)
        MIX(30, 2)
        MIX(31, 3)
        MIX(32, 0)
        MIX(33, 1)
        MIX(34, 2)
        MIX(35, 3)
        MIX(36, 0)
        MIX(37, 1)
        MIX(38, 2)
        MIX(39, 3)
        MIX(40, 0)
        MIX(41, 1)
        MIX(42, 2)
        MIX(43, 3)
    }
    mem_set_checked(words, 0, sizeof(words));
    a = b = 0;
    return 0;
}
