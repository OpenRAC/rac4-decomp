/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 cap;
    s32 len;
    u64 *digits;
} BigInt;

extern s32 bigint_grow_keep(s32 n, BigInt *s);
extern void mem_set_checked(void *, s32, s32);

/* Adds the number b to a in place, 64-bit digit by digit with carry, growing a as needed; returns the
 * error of `bigint_grow_keep` when growing fails, else 0. */
s32 bigint_add_in_place(BigInt *b, BigInt *a) {
    s32 r;
    s32 i;
    u64 carry;
    u64 *ad;
    u64 *bd;
    u64 s;
    u64 t;

    if (a->len < b->len) {
        i = b->len;
        if (a->cap < i) {
            r = bigint_grow_keep(i + 1, a);
            if (r != 0) {
                return r;
            }
        }
        mem_set_checked(a->digits + a->len, 0, (i - a->len) * 8);
        a->len = i;
    }
    ad = a->digits;
    bd = b->digits;
    carry = 0;
    for (i = 0; i < b->len; i++) {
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
    for (; i < a->len; i++, ad++) {
        *ad += carry;
        carry = *ad == 0;
        if (!carry) {
            break;
        }
    }
    if (carry == 0) {
        return 0;
    }
    i = a->len + 1;
    if (a->cap < i) {
        r = bigint_grow_keep(i, a);
        if (r != 0) {
            return r;
        }
    }
    a->digits[i - 1] = 1;
    a->len = i;
    return 0;
}
