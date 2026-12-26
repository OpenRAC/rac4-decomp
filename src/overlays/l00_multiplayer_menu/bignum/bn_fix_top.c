#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004FC318 (src/levels/39_multiplayer_menu/L39_004FC318.c, GPL-3.0), the same code in both games. */

typedef struct {
    unsigned long *d;
    s32 top;
} Bignum;
/* Lowers a bignum's word count past any zero words at the top. */
void bn_fix_top(void *bn) {
    Bignum *num = bn;
    s32 word_count = num->top;
    if (word_count > 0) {
        unsigned long *top_word = &num->d[word_count - 1];
        if (*top_word-- == 0) {
            while ((num->top = word_count - 1) > 0 && *top_word-- == 0) {
                word_count = num->top;
            }
        }
    }
}
