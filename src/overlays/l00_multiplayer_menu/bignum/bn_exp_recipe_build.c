/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_0050BD10 (src/levels/39_multiplayer_menu/L39_0050B2B8.c, GPL-3.0), the same code in both games. */

typedef struct {
    unsigned long *d;
    s32 top;
} BigNum;
extern u8 *bn_exp_window_tables[];
/* Writes the sliding window recipe (squaring counts and odd window values) for an exponent with
   the given window size, and returns its length in bytes. */
s32 bn_exp_recipe_build(u8 *recipe, BigNum *exponent, s32 window_bits) {
    u8 *tab;
    s32 mask;
    u8 *p;
    unsigned long *d;
    s32 top;
    unsigned long cur, next, window;
    s32 last;
    u32 carry, bits;
    s32 v, c;
    s32 ret;
    s32 n;
    if (window_bits > 6) window_bits = 6;
    tab = bn_exp_window_tables[window_bits];
    mask = (1 << window_bits) - 1;
    bits = 0;
    next = 0;
    n = ((exponent->top * 64 + window_bits - 1) / window_bits) * 2 + 2;
    p = &recipe[n];
    *p = 0;
    p--;
    *p = 0;
    p--;
    d = exponent->d;
    top = exponent->top;
    window = *d++;
    cur = window;
    last = top < 2;
    if (!last) next = *d++;
    carry = 0;
    for (;;) {
        for (;;) {
            v = (s32)window & mask;
            if ((c = tab[v]) == 0) break;
            carry += c;
            if (carry >= 256) {
                *p-- = carry;
                carry -= 256;
                *p-- = 0;
            }
            bits += c;
            if (bits >= 64) {
                if (last) break;
                top--;
                last = top < 2;
                cur = next;
                next = last ? 0 : *d++;
                bits -= 64;
            }
            if (bits == 0) window = cur; else window = (cur >> bits) | (next << (64 - bits));
        }
        if (v == 0) break;
        *p-- = carry;
        carry = window_bits;
        *p-- = v;
        bits += carry;
        if (bits >= 64) {
            if (last) break;
            top--;
            last = top < 2;
            cur = next;
            next = last ? 0 : *d++;
            bits -= 64;
        }
        if (bits == 0) window = cur; else window = (cur >> bits) | (next << (64 - bits));
    }
    p++;
    ret = 2;
    while (*p) {
        recipe[0] = p[0];
        ret += 2;
        recipe[1] = p[1];
        p += 2;
        recipe += 2;
    }
    recipe[0] = 0;
    recipe[1] = 0;
    return ret;
}
