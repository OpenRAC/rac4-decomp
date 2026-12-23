/* cflags: @ee29 @eeas -G8 -fno-strict-aliasing */
#include "common.h"

extern void func_L00_00521E30(unsigned long *d, void *key);
extern void func_L00_00523C58(unsigned long *d, void *key);

/* Four bytes to a word, little endian. */
#define LOAD32(c, l) (l = ((unsigned long)(*((c)++))), \
                      l |= ((unsigned long)(*((c)++))) << 8L, \
                      l |= ((unsigned long)(*((c)++))) << 16L, \
                      l |= ((unsigned long)(*((c)++))) << 24L)

/* A final block of n bytes to two words. */
#define LOAD32_TAIL(c, l1, l2, n) { \
    c += n; \
    l1 = l2 = 0; \
    switch (n) { \
    case 8: l2 = ((unsigned long)(*(--(c)))) << 24L; \
    case 7: l2 |= ((unsigned long)(*(--(c)))) << 16L; \
    case 6: l2 |= ((unsigned long)(*(--(c)))) << 8L; \
    case 5: l2 |= ((unsigned long)(*(--(c)))); \
    case 4: l1 = ((unsigned long)(*(--(c)))) << 24L; \
    case 3: l1 |= ((unsigned long)(*(--(c)))) << 16L; \
    case 2: l1 |= ((unsigned long)(*(--(c)))) << 8L; \
    case 1: l1 |= ((unsigned long)(*(--(c)))); \
    } \
}

/* A word to four bytes, little endian. */
#define STORE32(l, c) (*((c)++) = (unsigned char)(((l)) & 0xff), \
                       *((c)++) = (unsigned char)(((l) >> 8L) & 0xff), \
                       *((c)++) = (unsigned char)(((l) >> 16L) & 0xff), \
                       *((c)++) = (unsigned char)(((l) >> 24L) & 0xff))

/* Two words to a final block of n bytes. */
#define STORE32_TAIL(l1, l2, c, n) { \
    c += n; \
    switch (n) { \
    case 8: *(--(c)) = (unsigned char)(((l2) >> 24L) & 0xff); \
    case 7: *(--(c)) = (unsigned char)(((l2) >> 16L) & 0xff); \
    case 6: *(--(c)) = (unsigned char)(((l2) >> 8L) & 0xff); \
    case 5: *(--(c)) = (unsigned char)(((l2)) & 0xff); \
    case 4: *(--(c)) = (unsigned char)(((l1) >> 24L) & 0xff); \
    case 3: *(--(c)) = (unsigned char)(((l1) >> 16L) & 0xff); \
    case 2: *(--(c)) = (unsigned char)(((l1) >> 8L) & 0xff); \
    case 1: *(--(c)) = (unsigned char)(((l1)) & 0xff); \
    } \
}

/* SSLeay / OpenSSL RC2_cbc_encrypt: CBC mode over the RC2 block functions (built -O0). */
void func_L00_005210B0(const unsigned char *in, unsigned char *out, long length, void *ks, unsigned char *iv, int encrypt) {
    register unsigned long in0, in1;
    register unsigned long out0, out1, prev0, prev1;
    register long l = length;
    unsigned long block[2];

    if (encrypt) {
        LOAD32(iv, out0);
        LOAD32(iv, out1);
        iv -= 8;
        for (l -= 8; l >= 0; l -= 8) {
            LOAD32(in, in0);
            LOAD32(in, in1);
            in0 ^= out0;
            in1 ^= out1;
            block[0] = in0;
            block[1] = in1;
            func_L00_00521E30(block, ks);
            out0 = block[0];
            STORE32(out0, out);
            out1 = block[1];
            STORE32(out1, out);
        }
        if (l != -8) {
            LOAD32_TAIL(in, in0, in1, l + 8);
            in0 ^= out0;
            in1 ^= out1;
            block[0] = in0;
            block[1] = in1;
            func_L00_00521E30(block, ks);
            out0 = block[0];
            STORE32(out0, out);
            out1 = block[1];
            STORE32(out1, out);
        }
        STORE32(out0, iv);
        STORE32(out1, iv);
    } else {
        LOAD32(iv, prev0);
        LOAD32(iv, prev1);
        iv -= 8;
        for (l -= 8; l >= 0; l -= 8) {
            LOAD32(in, in0);
            block[0] = in0;
            LOAD32(in, in1);
            block[1] = in1;
            func_L00_00523C58(block, ks);
            out0 = block[0] ^ prev0;
            out1 = block[1] ^ prev1;
            STORE32(out0, out);
            STORE32(out1, out);
            prev0 = in0;
            prev1 = in1;
        }
        if (l != -8) {
            LOAD32(in, in0);
            block[0] = in0;
            LOAD32(in, in1);
            block[1] = in1;
            func_L00_00523C58(block, ks);
            out0 = block[0] ^ prev0;
            out1 = block[1] ^ prev1;
            STORE32_TAIL(out0, out1, out, l + 8);
            prev0 = in0;
            prev1 = in1;
        }
        STORE32(prev0, iv);
        STORE32(prev1, iv);
    }
    in0 = in1 = out0 = out1 = prev0 = prev1 = 0;
    block[0] = block[1] = 0;
}
