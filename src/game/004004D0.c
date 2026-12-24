/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0[3];
    u32 key[44];
} Type1;

/* Turn a word left and right by n bits. */
#define ROTL(x, n) (((u32)(x) >> (32 - (n))) | ((x) << (n)))
#define ROTR(x, n) (((x) << (32 - (n))) | ((u32)(x) >> (n)))
/* x * (2x + 1), the mixing function of the cipher. */
#define MIX(x) ((x) * (2 * (x) + 1))

/* The steps of one round of the decryption, which starts with the key words n and n + 1. */
#define STEPS(a, b, c, d, n) \
    t = MIX(b); \
    u = MIX(d); \
    t = ROTL(t, 5); \
    u = ROTL(u, 5); \
    a -= key[n]; \
    c -= key[(n) + 1]; \
    a = ROTR(a, u) ^ t; \
    c = ROTR(c, t) ^ u;

/* A round in the middle: a do block, so that the rounds stay apart. */
#define ROUND(a, b, c, d, n) do { STEPS(a, b, c, d, n) } while (0)

/* Decrypts one block of four words from in to out with RC6 (20 rounds) and the key schedule of the state.
   The first and the last round stand without the do block. */
s32 func_004004D0(Type1 *state, u32 *out, u32 *in) {
    u32 *key = state->key;
    s32 a, b, c, d;
    u32 t, u;

    a = in[0];
    b = in[1];
    c = in[2];
    d = in[3];
    a -= key[42];
    c -= key[43];
    STEPS(d, a, b, c, 40)
    ROUND(c, d, a, b, 38);
    ROUND(b, c, d, a, 36);
    ROUND(a, b, c, d, 34);
    ROUND(d, a, b, c, 32);
    ROUND(c, d, a, b, 30);
    ROUND(b, c, d, a, 28);
    ROUND(a, b, c, d, 26);
    ROUND(d, a, b, c, 24);
    ROUND(c, d, a, b, 22);
    ROUND(b, c, d, a, 20);
    ROUND(a, b, c, d, 18);
    ROUND(d, a, b, c, 16);
    ROUND(c, d, a, b, 14);
    ROUND(b, c, d, a, 12);
    ROUND(a, b, c, d, 10);
    ROUND(d, a, b, c, 8);
    ROUND(c, d, a, b, 6);
    ROUND(b, c, d, a, 4);
    STEPS(a, b, c, d, 2)
    b -= key[0];
    d -= key[1];
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    return 0;
}
