/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005090B8. */
#include "common.h"

typedef struct N {
    s32 w[3];
} N;

typedef struct S {
    s32 len;
    void *buf;
    s32 f8;
    N n;
    N e;
} S;

typedef struct In {
    u8 *n;
    s32 nlen;
    u8 *e;
    s32 elen;
} In;

extern void func_00410468(void *);
extern void func_00410478(void *);
extern s32 func_0040F138(u8 *, s32, void *);
extern s32 func_0040F570(s32, void *);
extern s32 func_0040EAE0(void *, void *);
extern s32 func_0040F0C0__pal(void *);
extern void *func_004033B0(s32);
extern s32 func_0040A600(s32);

s32 func_004090A0__pal(S *s, In *in) {
    N t;
    s32 r;

    func_00410468(&s->n);
    func_00410468(&s->e);
    func_00410468(&t);
    s->buf = 0;
    do {
        if ((r = func_0040F138(in->n, in->nlen, &s->n)) != 0)
            break;
        if ((r = func_0040F138(in->e, in->elen, &s->e)) != 0)
            break;
        if ((r = func_0040F570(1, &t)) != 0)
            break;
        if (!func_0040EAE0(&s->e, &t)) {
            r = 0x11;
            break;
        }
        s->len = (func_0040F0C0__pal(&s->n) + 7) / 8;
        if ((s->buf = func_004033B0(s->len)) == 0) {
            r = 0x10;
            break;
        }
        s->f8 = 0;
    } while (0);
    func_00410478(&t);
    if (r == 0) {
        return 0;
    }
    return func_0040A600(r);
}
