/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004FC158 (src/levels/39_multiplayer_menu/L39_004FB668.c, GPL-3.0), the same code in both games. */

typedef struct {
    unsigned long *f0;
    s32 f4;
} Bignum;
extern s32 func_L00_00546E70(unsigned long);
/* Returns the number of significant bits in a bignum, or 0 for zero. */
s32 bn_num_bits(Bignum *bn) {
    s32 word_count = bn->f4;
    s32 bits = 0;
    if (word_count != 0) {
        s32 low_bits = (word_count - 1) << 6;
        bits = low_bits + func_L00_00546E70(bn->f0[word_count - 1]);
    }
    return bits;
}
