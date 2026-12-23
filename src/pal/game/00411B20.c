/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00513FA0. */
#include "common.h"

extern void func_00410468(s32 *);
extern s32 func_00411388(void *, void *, void *);
extern s32 func_0040EAE0(void *, void *);
typedef struct BN { s32 s; s32 n; u64 *p; s32 pad; } BN;
extern s32 func_0040EA70(void *, void *);
extern void func_00410478(void *);

s32 func_00411B20__pal(BN *a, BN *b, BN *c)
{
    BN t0, t1;
    BN *x;
    s32 rc;
    s32 k;

    func_00410468((s32 *)&t0);
    func_00410468((s32 *)&t1);
    goto start;
again:
    rc = func_00411388(c, &t1, &t0);
    k = 2;
    if (rc != 0) goto out;
    if (t0.p[t0.n - 1] == 0) goto done;
    rc = func_00411388(&t1, &t0, c);
    k = 1;
    if (rc != 0) goto out;
loop:
    if (c->p[c->n - 1] == 0) goto done;
    rc = func_00411388(&t0, c, &t1);
    k = 0;
    if (rc != 0) goto out;
    if (t1.p[t1.n - 1] != 0) goto again;
done:
    if (rc == 0) {
        switch (k) {
        case 1:
            rc = func_0040EA70(&t0, c);
            break;
        case 2:
            rc = func_0040EA70(&t1, c);
            break;
        case 3:
            if (t0.p[t0.n - 1] == 0) {
                rc = 0x10A;
            } else {
                rc = func_0040EA70(&t0, c);
            }
            break;
        }
    }
    goto out;
start:
    if (func_0040EAE0(a, b) >= 0) {
        rc = func_0040EA70(a, &t0);
        if (rc != 0) goto out;
        x = b;
    } else {
        rc = func_0040EA70(b, &t0);
        if (rc != 0) goto out;
        x = a;
    }
    rc = func_0040EA70(x, c);
    k = 3;
    if (rc == 0) goto loop;
out:
    func_00410478(&t0);
    func_00410478(&t1);
    return rc;
}
