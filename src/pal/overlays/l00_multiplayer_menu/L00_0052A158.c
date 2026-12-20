/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004EDE58. */
#include "common.h"

typedef struct {
    u64 h0, h1, h2, h3, h4;
} SHA;

s32 func_L00_0052A158(SHA *ctx, u64 *W, s32 num) {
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
            T = W[i] + e + 0x5A827999 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (((c ^ d) & b) ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = T;
        }
        ia = W;
        for (i = 16; i < 20; i++) {
            if (i == 19) ia = X;
            T = W[i & 15] ^ W[(i + 2) & 15] ^ W[(i + 8) & 15] ^ ia[(i + 13) & 15];
            X[i & 15] = T = ((T << 1) | ((T & 0xffffffff) >> 31));
            T += e + 0x5A827999 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (((c ^ d) & b) ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = T;
        }
        ia = ib = ic = W;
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
        num -= 64;
        if (num <= 0) break;
        A = a = ctx->h0;
        B = b = ctx->h1;
        C = c = ctx->h2;
        D = d = ctx->h3;
        E = e = ctx->h4;
        W += 16;
    }
}
