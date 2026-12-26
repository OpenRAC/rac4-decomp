/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0[3];
    u32 key[44];
} Rc6Cipher;

/* Turns a word left by n bits. */
#define ROTL(x, n) (((u32)(x) >> (32 - (n))) | ((x) << (n)))
/* x * (2x + 1), the mixing function of the cipher. */
#define MIX(x) ((x) * (2 * (x) + 1))

/* One round of the encryption, which ends with the key words n and n + 1. A do block, so that the rounds stay apart. */
#define ROUND(a, b, c, d, n) do { \
    t = MIX(b); \
    u = MIX(d); \
    t = ROTL(t, 5); \
    u = ROTL(u, 5); \
    a ^= t; \
    c ^= u; \
    a = ROTL(a, u) + key[n]; \
    c = ROTL(c, t) + key[(n) + 1]; \
} while (0)

/* Encrypts one block of four words from in to out with RC6 (20 rounds) and the key schedule of the state.
   The first and the last round are written out: the last one takes in the two closing key words. */
s32 rc6_encrypt_block(Rc6Cipher *cipher, u32 *output, u32 *input) {
    u32 *key = cipher->key;
    s32 a, b, c, d;
    u32 t, u;

    a = input[0];
    b = input[1];
    c = input[2];
    d = input[3];
    b += key[0];
    d += key[1];
    t = MIX(b);
    u = MIX(d);
    t = ROTL(t, 5);
    u = ROTL(u, 5);
    a ^= t;
    a = ROTL(a, u) + key[2];
    c ^= u;
    c = ROTL(c, t) + key[3];
    ROUND(b, c, d, a, 4);
    ROUND(c, d, a, b, 6);
    ROUND(d, a, b, c, 8);
    ROUND(a, b, c, d, 10);
    ROUND(b, c, d, a, 12);
    ROUND(c, d, a, b, 14);
    ROUND(d, a, b, c, 16);
    ROUND(a, b, c, d, 18);
    ROUND(b, c, d, a, 20);
    ROUND(c, d, a, b, 22);
    ROUND(d, a, b, c, 24);
    ROUND(a, b, c, d, 26);
    ROUND(b, c, d, a, 28);
    ROUND(c, d, a, b, 30);
    ROUND(d, a, b, c, 32);
    ROUND(a, b, c, d, 34);
    ROUND(b, c, d, a, 36);
    ROUND(c, d, a, b, 38);
    t = MIX(a);
    u = MIX(c);
    t = ROTL(t, 5);
    u = ROTL(u, 5);
    d ^= t;
    a += key[42];
    d = ROTL(d, u) + key[40];
    c += key[43];
    b ^= u;
    b = ROTL(b, t) + key[41];
    output[0] = a;
    output[1] = b;
    output[2] = c;
    output[3] = d;
    return 0;
}
