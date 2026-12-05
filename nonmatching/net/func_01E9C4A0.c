/* Not matching yet: BYTES 31/380 (tools/try_func.py func_01E9C4A0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Node {
    s32 f0;
    char _p4[4];
    s32 f8;
    char _pC[4];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    char _p2C[8];
    void *f34;
    s32 f38;
    struct Node *f3C;
} Node;

typedef struct {
    char _p0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    char _p14[4];
    s32 f18;
    char _p1C[8];
    s32 f24;
} Req;

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9D828(void *, s32, void *);
extern s32 func_01E9DCF0(void *, s32);
extern s32 func_01E9DD18(void *);
extern s32 D_00167EE8;
extern Node *D_00167EEC[];
extern Node *D_00167EF0;

s32 func_01E9C4A0(s32 a0, s32 a1, Node **arg2, Req *arg3) {
    Node *p;
    IovList l;

    s32 t;
    s32 r;

    p = 0;
    *arg2 = 0;
    while (l.count = 0, l.total = 0, func_01E9DCF0(&p, 0x40) == 0) {
        func_0011A518(p, 0, 0x40);
        p->f10 = D_00167EE8++;

        p->f0 = 0;

        p->f14 = -1;
        p->f18 = arg3->fC;
        p->f1C = arg3->f10;
        p->f20 = arg3->f24;
        t = arg3->f8;
        p->f28 = t;
        if (t != 0) {
            if (func_01E9DCF0(&p->f34, 0x2000) != 0) {
                r = -0x21F;
                goto cleanup;
            }
            func_0011A518(p->f34, 0, 0x2000);
        }
        p->f24 = arg3->f18;
        r = func_01E9D828(p, 0x40, &l);
        *arg2 = p;
        if (D_00167EF0 != 0) {
            D_00167EF0->f3C = p;
            D_00167EF0 = p;
        } else {
            D_00167EF0 = p;
            D_00167EEC[0] = p;
        }
        goto cleanup;
    }
    r = -0x21F;
cleanup:
    if (r != 0) {
        if (p != 0) {
            if (p->f34 != 0) {
                func_01E9DD18(&p->f34);
            }
            func_01E9DD18(&p);
            *arg2 = 0;
        }
    }
    return r;
}
