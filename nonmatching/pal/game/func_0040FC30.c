/* cflags: @ee296 -O2 -G0 */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with `for (;;) { ... break; }` around the body as the error exit.
 * That loop-as-error-block form is excluded from src/, so the exact version stays here.
 * Reproduce: python3 tools/check_func.py --version pal func_0040FC30 nonmatching/pal/game/func_0040FC30.c --diff
 */
#include "common.h"

typedef struct {
    s32 cap;
    s32 n;
    u64 *d;
} S;

extern void func_00410468(s32 *);
extern s32 func_0040EA30(S *, S *);
extern void func_00403308(void *, s32, s32);
extern s32 func_00411388(S *, S *, S *);
extern s32 func_0040F5D0(S *, S *, S *, S *, s32);
extern s32 func_004033B0(s32);
extern s32 func_0040EA70(S *, S *);
extern s32 func_0040EAE0(S *, S *);
extern s32 func_0040EDE8(S *, S *, S *);
extern s32 func_00410ED0(S *, S *, S *);
extern s32 func_00412478(S *, S *);
extern s32 func_00412760(s32, s32, s32, s32, s32, s32 *);
extern s32 func_00413B10(s32);
extern void func_00410478(S *);
extern void func_00403440(void *);

/* Swaps x[0]/x[1] and y[0]/y[1], builds a table of n numbers (tab[0] = first, the others allocated)
 * from m, x, y and q, combines them over i = 1..n-1, frees the table and swaps back; returns the error. */
s32 func_0040FC30(S *m, s32 n, S *x, S *y, S *z, S *first, s32 q) {
    S t;
    S u;
    s32 sign;
    S **tab = 0;
    s32 r;
    s32 i;

    func_00410468((s32 *)&u);
    func_00410468((s32 *)&t);

    func_0040EA30(x, &x[1]);
    func_0040EA30(y, &y[1]);
    for (;;) {
        r = func_00413B10(q);
        if (r != 0) {
            break;
        }
        tab = (S **)func_004033B0(n * 4);
        if (tab == 0) {
            r = 0x100;
            break;
        }
        func_00403308(tab, 0, n * 4);
        for (i = 0; i < n; i++) {
            if (i == 0) {
                tab[0] = first;
            } else {
                tab[i] = (S *)func_004033B0(0xC);
                if (tab[i] == 0) {
                    r = 0x100;
                    break;
                }
                func_00410468((s32 *)tab[i]);
            }
            r = func_00411388(m, &x[i], &u);
            if (r != 0) {
                break;
            }
            r = func_0040F5D0(&u, &y[i], &x[i], tab[i], q);
            if (r != 0) {
                break;
            }
        }
        if (r != 0) {
            break;
        }
        r = func_0040EA70(x, &t);
        if (r != 0) {
            break;
        }
        for (i = 1; ; i++) {
            r = func_00412760((s32)tab[i], 1, (s32)tab[0], 1, (s32)&u, &sign);
            if (r != 0) {
                break;
            }
            if (sign < 0) {
                if (func_0040EAE0(&x[i], &u) >= 0) {
                    r = func_0040EDE8(&x[i], &u, tab[i]);
                    if (r != 0) {
                        break;
                    }
                } else {
                    r = func_00411388(&u, &x[i], tab[i]);
                    if (r != 0) {
                        break;
                    }
                    r = func_0040EDE8(&x[i], tab[i], &u);
                    if (r != 0) {
                        break;
                    }
                    func_0040EA30(&u, tab[i]);
                }
            } else {
                func_0040EA30(&u, tab[i]);
            }
            r = func_00410ED0(tab[i], &z[i - 1], &u);
            if (r != 0) {
                break;
            }
            r = func_00411388(&u, &x[i], tab[i]);
            if (r != 0) {
                break;
            }
            if (func_00410ED0(&t, tab[i], &u) != 0) {
                break;
            }
            if (func_00412478(&u, tab[0]) != 0) {
                break;
            }
            if (i >= n - 1) {
                break;
            }
            r = func_00410ED0(&t, &x[i], &u);
            if (r != 0) {
                break;
            }
            r = func_0040EA30(&t, &u);
            if (r != 0) {
                break;
            }
        }
        break;
    }
    if (tab != 0) {
        for (i = 1; i < n; i++) {
            if (tab[i] != 0) {
                func_00410478(tab[i]);
                func_00403440(tab[i]);
            }
        }
        func_00403440(tab);
    }
    func_00410478(&u);
    func_00410478(&t);
    func_0040EA30(x, &x[1]);
    func_0040EA30(y, &y[1]);
    return r;
}
