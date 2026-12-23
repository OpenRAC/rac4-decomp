/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 cap;
    s32 n;
    u64 *d;
} Big;

extern void func_00410468(s32 *);
extern void func_00410478(Big *);
extern s32 func_004105C0__pal(s32, Big *);
extern s32 func_0040EAE0(Big *, Big *);
extern s32 func_0040EA70(Big *, Big *);
extern s32 func_00412D68__pal(Big *, s32 *);
extern s32 func_00412A38(s32, Big *);
extern s32 func_00412BB0(s32, Big *);
extern s32 func_00412620(Big *, Big *);
extern s32 func_00411658(s64, Big *);
extern s32 func_00411710(Big *, Big *, Big *, Big *);
extern s32 func_00412C08(s32, Big *);

/* Reduce a modulo b using 64-bit digits. */
s32 func_00411388__pal(Big *a, Big *b, Big *r)
{
    Big t0;
    Big t1;
    s32 shift;
    s32 na;
    s32 nb;
    s32 i;
    s32 err;

    func_00410468(&t0.cap);
    func_00410468(&t1.cap);
    for (;;) {
        if (func_0040EAE0(a, b) < 0) {
            err = func_0040EA70(a, r);
            break;
        }
        if ((err = func_00412D68__pal(b, &shift)) != 0)
            break;
        if (shift == 64) {
            err = 0x107;
            break;
        }
        if (shift > 0) {
            if ((err = func_00412A38(shift, b)) != 0)
                break;
            if ((err = func_00412A38(shift, a)) != 0)
                break;
        }
        na = a->n;
        nb = b->n;
        if ((err = func_0040EA70(a, r)) != 0)
            break;
        if (nb < na) {
            if ((err = func_00412BB0(na - nb, r)) != 0)
                break;
        } else {
            if ((err = func_00412620(b, r)) != 0)
                break;
        }
        if ((err = func_004105C0__pal(na, &t1)) != 0)
            break;
        if ((err = func_004105C0__pal(2, &t0)) != 0)
            break;
        for (i = na - nb - 1; i >= 0; i--) {
            if (func_0040EAE0(r, b) >= 0) {
                if ((err = func_00412620(b, r)) != 0)
                    break;
            }
            if ((err = func_00411658(a->d[i], r)) != 0)
                break;
            if (nb < r->n) {
                if ((err = func_00411710(r, b, &t0, &t1)) != 0)
                    break;
                while (func_0040EAE0(&t1, r) > 0) {
                    if ((err = func_00412620(b, &t1)) != 0)
                        break;
                }
                if (err != 0)
                    break;
                if ((err = func_00412620(&t1, r)) != 0)
                    break;
            }
        }
        if (err != 0)
            break;
        if (shift > 0) {
            func_00412C08(shift, r);
            func_00412C08(shift, a);
            func_00412C08(shift, b);
        }
        if (func_0040EAE0(r, b) >= 0)
            err = func_00412620(b, r);
        break;
    }
    func_00410478(&t0);
    func_00410478(&t1);
    return err;
}
