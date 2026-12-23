/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct { s32 f0, f4; u64 *f8; } Big;
s32 func_004105C0__pal(s32, Big *);
s32 func_00412D00(s32, Big *);
extern void func_00403330(void *, const void *, u32);

/* r = a - b on 64-bit limbs; 0x109 when a < b or on a final borrow */
s32 func_0040EDE8__pal(Big *a, Big *b, Big *r) {
    s32 m = b->f4;
    s32 n = a->f4;
    u64 *bd = b->f8;
    u64 *ad = a->f8;
    u64 *rd;
    s32 i;
    s32 j;
    s32 borrow;
    s32 ret;

    if (n < m) {
        return 0x109;
    }
    if (r->f0 < n) {
        ret = func_004105C0__pal(n + 1, r);
        if (ret != 0) {
            return ret;
        }
    }
    rd = r->f8;
    rd[0] = ad[0] - bd[0];
    borrow = ad[0] < rd[0];
    for (i = 1; i < m; i++) {
        u64 t = ad[i] - bd[i];
        rd[i] = t;
        if (!borrow) {
            borrow = ad[i] < t;
        } else {
            rd[i] = t - 1;
            borrow = ad[i] <= t - 1;
        }
    }
    if (i == n) {
        if (borrow) {
            return 0x109;
        }
        return func_00412D00(n - 1, r);
    }
    if (!borrow) {
        func_00403330(rd + i, ad + i, (n - i) * 8);
        r->f4 = n;
        return 0;
    }
    for (j = i; j < n; j++) {
        rd[j] = ad[j] - borrow;
        borrow = ad[j] < rd[j];
    }
    if (borrow) {
        return 0x109;
    }
    while (r->f8[n - 1] == 0 && n > 1) {
        n--;
    }
    r->f4 = n;
    return 0;
}
