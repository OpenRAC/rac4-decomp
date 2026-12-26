/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/bigint_add_in_place.c at 3323b240. */

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} BigInt;

extern s32 bigint_grow_keep(s32 n, BigInt *s);
extern void mem_set_checked(void *, s32, s32);

/* Adds one big number to another in place, 64-bit word by word with carry, growing the
   destination as needed. Returns the growing error, else 0. */
s32 bigint_add_in_place(BigInt *addend, BigInt *number) {
    s32 error;
    s32 i;
    u64 carry;
    u64 *ad;
    u64 *bd;
    u64 s;
    u64 t;

    if (number->count < addend->count) {
        i = addend->count;
        if (number->capacity < i) {
            error = bigint_grow_keep(i + 1, number);
            if (error != 0) {
                return error;
            }
        }
        mem_set_checked(number->words + number->count, 0, (i - number->count) * 8);
        number->count = i;
    }
    ad = number->words;
    bd = addend->words;
    carry = 0;
    for (i = 0; i < addend->count; i++) {
        s = *ad + *bd;
        t = s + carry;
        carry = 0;
        *ad = t;
        ad++;
        if (s < *bd || t < s) {
            carry = 1;
        }
        bd++;
    }
    if (carry == 0) {
        return 0;
    }
    for (; i < number->count; i++, ad++) {
        *ad += carry;
        carry = *ad == 0;
        if (!carry) {
            break;
        }
    }
    if (carry == 0) {
        return 0;
    }
    i = number->count + 1;
    if (number->capacity < i) {
        error = bigint_grow_keep(i, number);
        if (error != 0) {
            return error;
        }
    }
    number->words[i - 1] = 1;
    number->count = i;
    return 0;
}
