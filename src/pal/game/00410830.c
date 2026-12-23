/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00512CB0. */
#include "common.h"

typedef struct Big {
    s32 cap;
    s32 count;
    unsigned long *words;
} Big;

extern s32 func_004105C0__pal(s32, Big *);
extern s32 func_0040EA70(Big *, Big *);
extern s32 func_00412878__pal(s32, Big *);
extern void func_00410478(Big *);

s32 func_00410830__pal(Big *a, Big *b, Big *out) {
    Big tmp;
    Big *t;
    s32 n = b->count;
    s32 i;
    s32 ret;
    s32 m;

    if (n < a->count) {
        return 0x108;
    }
    if (n == a->count) {
        for (i = n - 1; i >= 0; i--) {
            if (b->words[i] != a->words[i]) {
                break;
            }
        }
        if (i < 0) {
            return 0x108;
        }
        if (b->words[i] < a->words[i]) {
            return 0x108;
        }
    }
    do { m = n * 2; } while (0);
    t = &tmp;
    m += 1;
    func_00410468((s32 *)t);
    ret = func_004105C0__pal(m, t);
    if (ret == 0) {
        ret = func_0040EA70(a, t);
        if (ret == 0) {
            ret = func_00412878__pal(n, t);
            if (ret == 0) {
                ret = func_00411388(t, b, out);
            }
        }
    }
    func_00410478(t);
    return ret;
}
