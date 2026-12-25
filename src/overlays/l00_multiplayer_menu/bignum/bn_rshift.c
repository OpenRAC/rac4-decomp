/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void bn_fix_top(void *p);
extern int bn_expand(int a1, int a2);
extern s32 func_L00_00538508(void *a0, void *a1);

/* Shifts a big integer right by n bits into r. Returns 1, or 0 on allocation failure. */
s32 BN_rshift(u8 *r, u8 *a, s32 n) {
    s32 word_shift;
    s32 bit_shift;
    s32 left_shift;
    s32 top;
    s32 len;
    s32 need;
    s32 i;
    u64 *ap;
    u64 *rp;
    u64 w;

    bit_shift = n / 64;
    word_shift = bit_shift;
    bit_shift = n - (word_shift << 6);
    left_shift = 64 - bit_shift;
    top = *(s32 *)(a + 4);
    if (top < word_shift) {
        func_L00_00538508(r, 0);
        return 1;
    }
    if (r != a) {
        need = top - word_shift + 2;
        if ((*(s32 *)(r + 8) < need ? (u8 *)bn_expand((int)r, need) : r) == 0) {
            return 0;
        }
        *(s32 *)(r + 0xC) = *(s32 *)(a + 0xC);
        top = *(s32 *)(a + 4);
    }
    len = top - word_shift;
    rp = *(u64 **)r;
    ap = (u64 *)(*(u8 **)a + word_shift * 8);
    *(s32 *)(r + 4) = len;
    if (bit_shift == 0) {
        for (i = len + 1; i > 0; i--) {
            *rp++ = *ap++;
        }
    } else {
        w = *ap++;
        for (i = 1; i < len; i++) {
            u64 v = w >> bit_shift;
            w = *ap++;
            *rp++ = v | (w << left_shift);
        }
        rp[1] = 0;
        rp[0] = w >> bit_shift;
    }
    bn_fix_top(r);
    return 1;
}
