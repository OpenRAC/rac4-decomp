/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* PAL donor: src/pal/game/00412478.c at 3323b240. */

typedef struct {
    s32 cap;
    s32 len;
    u64 *digits;
} Type1;

extern s32 func_004104C8(s32 n, Type1 *s);
extern void func_00403308(void *, s32, s32);

/* Adds the number b to a in place, 64-bit digit by digit with carry, growing a as needed; returns the
 * error of func_004104C8 when growing fails, else 0. */
s32 func_00412478(Type1 *b, Type1 *a) {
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
            r = func_004104C8(i + 1, a);
            if (r != 0) {
                return r;
            }
        }
        func_00403308(a->digits + a->len, 0, (i - a->len) * 8);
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
        r = func_004104C8(i, a);
        if (r != 0) {
            return r;
        }
    }
    a->digits[i - 1] = 1;
    a->len = i;
    return 0;
}
