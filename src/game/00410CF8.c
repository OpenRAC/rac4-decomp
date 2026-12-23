/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern void func_00403308(void *, s32, s32);
extern s32 func_0040EAE0(void *, void *);
extern s32 func_004105C0(s32, void *);
extern void func_00412DD8(unsigned long, void *, s32, s32, void *, s32);
extern unsigned long func_0012FE48(unsigned long, unsigned long);
extern s32 func_00412BB0();
extern s32 func_00412D00(s32, void *);
extern s32 func_00412620(void *, void *);
typedef struct {
    s32 cap;
    s32 size;
    unsigned long *data;
} S_00410CF8;

/* Montgomery multiplication: r = a * b * R^-1 mod m, interleaving the multiply and the reduction word by word with the constant minv, and subtracting m at the end when needed.
 * Parameters: a, b the factors, m the modulus, minv its constant, r the result. Returns 0 or an error. */
s32 func_00410CF8(S_00410CF8 *a, S_00410CF8 *b, S_00410CF8 *m, unsigned long minv, S_00410CF8 *r) {
    s32 n;
    s32 n2;
    s32 i;
    s32 an;
    s32 err;
    unsigned long *ad;
    unsigned long *d;

    n = m->size;
    n2 = n * 2;
    if (r->cap < n2 + 3) {
        err = func_004105C0(n2 + 3, r);
        if (err != 0) {
            return err;
        }
    }
    d = r->data;
    i = 0;
    func_00403308(d, 0, n * 16 + 24);
    r->size = 1;
    an = a->size;
    ad = a->data;
    for (; i < an; i++) {
        func_00412DD8(ad[i], b, 0, b->size, r, i);
        func_00412DD8(func_0012FE48(d[i], minv), m, 0, n, r, i);
    }
    for (; i < n; i++) {
        func_00412DD8(func_0012FE48(d[i], minv), m, 0, n, r, i);
    }
    r->size = n2 + 1;
    func_00412BB0(n, r);
    func_00412D00(n, r);
    if (func_0040EAE0(r, m) >= 0) {
        err = func_00412620(m, r);
        if (err != 0) {
            return err;
        }
    }
    return 0;
}
