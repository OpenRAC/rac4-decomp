/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long *d;
    int top;
    int dmax;
} BigNum;

extern void bn_fix_top(BigNum *a);
extern BigNum *bn_new(void);
extern BigNum *bn_expand(BigNum *a, int words);

/* Reads len big-endian bytes into a bignum, allocating one if ret is null. Returns null on
   allocation failure. */
BigNum *bn_bin2bn(unsigned char *bytes, int length, BigNum *bn) {
    unsigned int word_index, byte_in_word;
    unsigned int n;
    unsigned long word;

    if (bn == 0) bn = bn_new();
    if (bn == 0) return 0;
    word = 0;
    n = length;
    if (n == 0) {
        bn->top = 0;
        return bn;
    }
    if (((((int)(n + 2) + 7) / 8) <= bn->dmax ? bn : bn_expand(bn, (int)(n + 2) / 8 + 1)) == 0) return 0;
    word_index = ((n - 1) / 8) + 1;
    byte_in_word = ((n - 1) % 8);
    bn->top = word_index;
    while (n-- > 0) {
        word = (word << 8) | *(bytes++);
        if (byte_in_word-- == 0) {
            { unsigned long *d = bn->d; d[--word_index] = word; }
            word = 0;
            byte_in_word = 8 - 1;
        }
    }
    bn_fix_top(bn);
    return bn;
}
