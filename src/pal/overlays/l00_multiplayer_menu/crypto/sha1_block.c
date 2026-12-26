/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004EDE58. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u64 h0, h1, h2, h3, h4;
} Sha1State;

/* Runs the SHA-1 compression function over num bytes of 16-word blocks and adds each result to
   the hash state. */
s32 sha1_block(Sha1State *ctx, u64 *block, s32 bytes_left) {
    u64 A, B, C, D, E, T;
    u64 a, b, c, d, e;
    u64 X[16];
    u64 *ia, *ib, *ic;
    s32 i;

    A = a = ctx->h0;
    B = b = ctx->h1;
    C = c = ctx->h2;
    D = d = ctx->h3;
    E = e = ctx->h4;

    for (;;) {
        for (i = 0; i < 16; i++) {
            T = block[i] + e + 0x5A827999 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (((c ^ d) & b) ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = T;
        }
        ia = block;
        for (i = 16; i < 20; i++) {
            if (i == 19) ia = X;
            T = block[i & 15] ^ block[(i + 2) & 15] ^ block[(i + 8) & 15] ^ ia[(i + 13) & 15];
            X[i & 15] = T = ((T << 1) | ((T & 0xffffffff) >> 31));
            T += e + 0x5A827999 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (((c ^ d) & b) ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = T;
        }
        ia = ib = ic = block;
        for (i = 20; i < 40; i++) {
            if (i == 24) ic = X;
            if (i == 30) ib = X;
            if (i == 32) ia = X;
            T = ia[i & 15] ^ ib[(i + 2) & 15] ^ ic[(i + 8) & 15] ^ X[(i + 13) & 15];
            X[i & 15] = T = ((T << 1) | ((T & 0xffffffff) >> 31));
            T += e + 0x6ED9EBA1 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (b ^ c ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = T;
        }
        for (i = 40; i < 60; i++) {
            T = X[i & 15] ^ X[(i + 2) & 15] ^ X[(i + 8) & 15] ^ X[(i + 13) & 15];
            X[i & 15] = T = ((T << 1) | ((T & 0xffffffff) >> 31));
            T += e + 0x8F1BBCDC + ((a << 5) | ((a & 0xffffffff) >> 27)) + ((b & c) | ((b | c) & d));
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = T;
        }
        for (i = 60; i < 80; i++) {
            T = X[i & 15] ^ X[(i + 2) & 15] ^ X[(i + 8) & 15] ^ X[(i + 13) & 15];
            X[i & 15] = T = ((T << 1) | ((T & 0xffffffff) >> 31));
            T = X[i & 15] + e + 0xCA62C1D6 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (b ^ c ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = T;
        }

        ctx->h0 = (A + a) & 0xffffffff;
        ctx->h1 = (B + b) & 0xffffffff;
        ctx->h2 = (C + c) & 0xffffffff;
        ctx->h3 = (D + d) & 0xffffffff;
        ctx->h4 = (E + e) & 0xffffffff;
        bytes_left -= 64;
        if (bytes_left <= 0) break;
        A = a = ctx->h0;
        B = b = ctx->h1;
        C = c = ctx->h2;
        D = d = ctx->h3;
        E = e = ctx->h4;
        block += 16;
    }
}
