/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/resident_big_integer.h"

extern s32 func_004105C0__pal(s32, ResidentBigInt *);
extern s32 func_00412D68__pal(ResidentBigInt *, s32 *);
extern s32 func_00412A38(s32, ResidentBigInt *);
extern s32 func_00412BB0(s32, ResidentBigInt *);
extern s32 func_00412620(ResidentBigInt *, ResidentBigInt *);
extern s32 func_0040ED08__pal(u64, void *);
extern s32 func_00411658(s64, ResidentBigInt *);
extern s32 func_00412878__pal(s32, ResidentBigInt *);
extern s32 func_00411710(ResidentBigInt *, ResidentBigInt *, ResidentBigInt *, ResidentBigInt *);
extern s32 func_0040F000__pal(s32, ResidentBigInt *);
extern s32 func_00412C08(s32, ResidentBigInt *);

/* Divides a by b with 64-bit digits: quotient in q, remainder in r. Returns 0 or an error code. */
s32 func_00410FF0__pal(ResidentBigInt *a, ResidentBigInt *b, ResidentBigInt *q, ResidentBigInt *r)
{
    ResidentBigInt t0;
    ResidentBigInt t1;
    s32 shift;
    s32 na;
    s32 nb;
    s32 i;
    s32 err;

    func_00410468(&t0.capacity);
    func_00410468(&t1.capacity);
    do {
        if (q->capacity <= 0 && (err = func_004105C0__pal(2, q)) != 0)
            break;
        q->digits[0] = 0;
        q->count = 1;
        if (func_0040EAE0(a, b) < 0) {
            err = func_0040EA70(a, r);
            break;
        }
        if ((err = func_00412D68__pal(b, &shift)) != 0)
            break;
        if (shift == 64) {
            err = 0x106;
            break;
        }
        if (shift > 0) {
            if ((err = func_00412A38(shift, b)) != 0)
                break;
            if ((err = func_00412A38(shift, a)) != 0)
                break;
        }
        na = a->count;
        nb = b->count;
        if ((err = func_0040EA70(a, r)) != 0)
            break;
        if (nb < na) {
            if ((err = func_00412BB0(na - nb, r)) != 0)
                break;
        } else {
            q->digits[0] = 1;
            q->count = 1;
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
                if ((err = func_0040ED08__pal(1, q)) != 0)
                    break;
            }
            if ((err = func_00411658(a->digits[i], r)) != 0)
                break;
            if ((err = func_00412878__pal(1, q)) != 0)
                break;
            if (nb < r->count) {
                if ((err = func_00411710(r, b, &t0, &t1)) != 0)
                    break;
                while (func_0040EAE0(&t1, r) > 0) {
                    if ((err = func_0040F000__pal(1, &t0)) != 0)
                        break;
                    if ((err = func_00412620(b, &t1)) != 0)
                        break;
                }
                if (err != 0)
                    break;
                if ((err = func_0040ED08__pal(t0.digits[0], q)) != 0)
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
        if (func_0040EAE0(r, b) < 0)
            break;
        if ((err = func_00412620(b, r)) != 0)
            break;
        err = func_0040ED08__pal(1, q);
    } while (0);
    func_00410478(&t0);
    func_00410478(&t1);
    return err;
}
