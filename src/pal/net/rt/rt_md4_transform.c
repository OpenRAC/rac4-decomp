/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[64];
} Md4State;

extern void rt_md4_decode(s32 *arg0, u8 *arg1, u32 arg2);
extern void libc_memset(void *, s32, s32);

#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define FF(a, b, c, d, x, s) { (a) += F((b), (c), (d)) + (x); (a) = ROTL((a), (s)); }
#define GG(a, b, c, d, x, s) { (a) += G((b), (c), (d)) + (x) + 0x5A827999; (a) = ROTL((a), (s)); }
#define HH(a, b, c, d, x, s) { (a) += H((b), (c), (d)) + (x) + 0x6ED9EBA1; (a) = ROTL((a), (s)); }

/* MD4 block transform: decodes the 64-byte block into sixteen words, runs the three rounds, adds
   the result into the state and clears the words. */
void rt_md4_transform(Md4State *context, u8 *block) {
    u32 a = context->state[0], b = context->state[1], c = context->state[2], d = context->state[3];
    u32 x[16];

    rt_md4_decode((s32 *)x, block, 64);

    FF(a, b, c, d, x[0], 3);
    FF(d, a, b, c, x[1], 7);
    FF(c, d, a, b, x[2], 11);
    FF(b, c, d, a, x[3], 19);
    FF(a, b, c, d, x[4], 3);
    FF(d, a, b, c, x[5], 7);
    FF(c, d, a, b, x[6], 11);
    FF(b, c, d, a, x[7], 19);
    FF(a, b, c, d, x[8], 3);
    FF(d, a, b, c, x[9], 7);
    FF(c, d, a, b, x[10], 11);
    FF(b, c, d, a, x[11], 19);
    FF(a, b, c, d, x[12], 3);
    FF(d, a, b, c, x[13], 7);
    FF(c, d, a, b, x[14], 11);
    FF(b, c, d, a, x[15], 19);

    GG(a, b, c, d, x[0], 3);
    GG(d, a, b, c, x[4], 5);
    GG(c, d, a, b, x[8], 9);
    GG(b, c, d, a, x[12], 13);
    GG(a, b, c, d, x[1], 3);
    GG(d, a, b, c, x[5], 5);
    GG(c, d, a, b, x[9], 9);
    GG(b, c, d, a, x[13], 13);
    GG(a, b, c, d, x[2], 3);
    GG(d, a, b, c, x[6], 5);
    GG(c, d, a, b, x[10], 9);
    GG(b, c, d, a, x[14], 13);
    GG(a, b, c, d, x[3], 3);
    GG(d, a, b, c, x[7], 5);
    GG(c, d, a, b, x[11], 9);
    GG(b, c, d, a, x[15], 13);

    HH(a, b, c, d, x[0], 3);
    HH(d, a, b, c, x[8], 9);
    HH(c, d, a, b, x[4], 11);
    HH(b, c, d, a, x[12], 15);
    HH(a, b, c, d, x[2], 3);
    HH(d, a, b, c, x[10], 9);
    HH(c, d, a, b, x[6], 11);
    HH(b, c, d, a, x[14], 15);
    HH(a, b, c, d, x[1], 3);
    HH(d, a, b, c, x[9], 9);
    HH(c, d, a, b, x[5], 11);
    HH(b, c, d, a, x[13], 15);
    HH(a, b, c, d, x[3], 3);
    HH(d, a, b, c, x[11], 9);
    HH(c, d, a, b, x[7], 11);
    HH(b, c, d, a, x[15], 15);

    context->state[0] += a;
    context->state[1] += b;
    context->state[2] += c;
    context->state[3] += d;

    libc_memset(x, 0, sizeof(x));
}
