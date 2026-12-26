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

/* Moves the words of the key on by 4 places, to where the next pass starts. */
#define TURN_WORDS() \
    t = words[0]; \
    words[0] = words[4]; \
    words[4] = t; \
    t = words[1]; \
    words[1] = words[5]; \
    words[5] = t; \
    t = words[2]; \
    words[2] = words[6]; \
    words[6] = t; \
    t = words[3]; \
    words[3] = words[7]; \
    words[7] = t;

/* Makes the RC6 key schedule of the context from a key of 256 bits: three passes over the 44 words. The copy of the key and the two running words are cleared at the end. */
s32 rc6_set_key_256(Context *context, const Key *key, s32 rounds) {
    u32 words[8];
    u32 *schedule;
    const void *data = key->data;
    u32 bits = 32;
    u32 a, b, n, t;
    s32 i;

    context->rounds = rounds;
    schedule = context->key;
    mem_copy_checked(words, data, sizeof(words));
    mem_copy_checked(schedule, rc6_initial_schedule, (rounds * 2 + 4) * 4);
    a = b = 0;
    for (i = 0; i < 3; i++) {
        MIX(0, 0)
        MIX(1, 1)
        MIX(2, 2)
        MIX(3, 3)
        MIX(4, 4)
        MIX(5, 5)
        MIX(6, 6)
        MIX(7, 7)
        MIX(8, 0)
        MIX(9, 1)
        MIX(10, 2)
        MIX(11, 3)
        MIX(12, 4)
        MIX(13, 5)
        MIX(14, 6)
        MIX(15, 7)
        MIX(16, 0)
        MIX(17, 1)
        MIX(18, 2)
        MIX(19, 3)
        MIX(20, 4)
        MIX(21, 5)
        MIX(22, 6)
        MIX(23, 7)
        MIX(24, 0)
        MIX(25, 1)
        MIX(26, 2)
        MIX(27, 3)
        MIX(28, 4)
        MIX(29, 5)
        MIX(30, 6)
        MIX(31, 7)
        MIX(32, 0)
        MIX(33, 1)
        MIX(34, 2)
        MIX(35, 3)
        MIX(36, 4)
        MIX(37, 5)
        MIX(38, 6)
        MIX(39, 7)
        MIX(40, 0)
        MIX(41, 1)
        MIX(42, 2)
        MIX(43, 3)
        TURN_WORDS()
    }
    mem_set_checked(words, 0, sizeof(words));
    a = b = 0;
    return 0;
}
