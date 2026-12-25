/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004FC5C0). */
typedef struct {
    unsigned long *words;
    s32 word_count;
    s32 capacity;
    s32 negative;
} Bignum;

extern void *bn_expand(void *, s32);
extern void *libc_memcpy(void *, const void *, unsigned int);

/* Copies the words and sign of bignum source into dest, growing it if needed. Returns dest, or 0
   on failure. */
s32 bn_copy(s32 dest, s32 source) {
    Bignum *to = (Bignum *)dest;
    Bignum *from = (Bignum *)source;
    if (to == from) {
        return (s32)to;
    }
    if (from->word_count > to->capacity) {
        if (bn_expand(to, from->word_count) == 0) {
            return 0;
        }
    } else if (to == 0) {
        return 0;
    }
    libc_memcpy(to->words, from->words, from->word_count * 8);
    if ((to->word_count = from->word_count) == 0) {
        if (to->words != 0) {
            *to->words = 0;
        }
    }
    to->negative = from->negative;
    return (s32)to;
}
