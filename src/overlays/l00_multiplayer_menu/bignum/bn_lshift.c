/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *libc_memset(void *, s32, s32);
extern void bn_fix_top(void *p);
extern int bn_expand(int a1, int a2);

/* Shifts bignum source left by `bits` bits into result, growing it if needed, and copies the sign.
   Returns 1 on success, 0 if it cannot grow. */
s32 bn_lshift(void *result, void *source, s32 bits) {
    s32 words_needed;
    s32 word_shift;
    s32 bit_shift;
    s32 carry_shift;
    s32 i;
    u64 *result_words;
    u64 *source_words;
    u64 word;

    words_needed = *(s32 *)((u8 *)source + 4) + bits / 64 + 1;
    if ((*(s32 *)((u8 *)result + 8) < words_needed) ? bn_expand((int)result, words_needed) == 0 : result == 0) {
        return 0;
    }
    result_words = *(u64 **)result;
    *(s32 *)((u8 *)result + 0xC) = *(s32 *)((u8 *)source + 0xC);
    word_shift = bits / 64;
    source_words = *(u64 **)source;
    bit_shift = bits - (word_shift << 6);
    carry_shift = 64 - bit_shift;
    result_words[*(s32 *)((u8 *)source + 4) + word_shift] = 0;
    if (bit_shift == 0) {
        for (i = *(s32 *)((u8 *)source + 4) - 1; i >= 0; i--) {
            result_words[word_shift + i] = source_words[i];
        }
    } else {
        for (i = *(s32 *)((u8 *)source + 4) - 1; i >= 0; i--) {
            word = source_words[i];
            result_words[word_shift + i + 1] |= word >> carry_shift;
            result_words[word_shift + i] = word << bit_shift;
        }
    }
    libc_memset(result_words, 0, word_shift * 8);
    *(s32 *)((u8 *)result + 4) = *(s32 *)((u8 *)source + 4) + word_shift + 1;
    bn_fix_top(result);
    return 1;
}
