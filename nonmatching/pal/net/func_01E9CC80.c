/* cflags: @ee296 -O2 -G0 -fno-gcse -fno-strict-aliasing */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with an unprototyped func_01E9B700 called with three arguments.
 * It passes three arguments to func_01E9B700, which src/net/01E9B700.c defines with one
 * (u8 *arg0), so it stays out of src/ until that definition is reconciled with the PAL call.
 * Reproduce: python3 tools/check_func.py --version pal func_01E9CC80 nonmatching/pal/net/func_01E9CC80.c --diff
 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { s32 f0; s32 f4; s32 f8; } Msg_0C;
typedef struct { u8 b[4]; } Addr;
typedef struct { s8 b[2]; } Pair;

typedef struct {
    char _p0[0x30];
    Addr f30;
    Pair f34;
} Type3;

typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x18];
    Type3 *f18;
    s32 f1C;
    s32 f20;
    char _p24[0x8];
    Type2 *f2C;
};

typedef struct {
    char _p0[0x10];
    s32 f10;
    char _p14[0x14];
    s32 f28;
    s32 f2C;
    char _p30[0x4];
    Type2 *f34;
    Type2 *f38;
} Type1;

typedef struct {
    char _p0[0x4];
    Addr f4;
    char _p8[0x8];
} Type4;

extern s32 D_00167EF4;
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9B700();
extern s32 func_01E9D828(void *, s32, void *);

/* Fills in the address and two bytes of the current entry and releases it, then sends request 0x10 once when the list is empty. */
s32 func_01E9CC80(s32 a, s32 b, Type1 *p, Pair *out2, Type4 *out)
{
    Msg_0C m;
    IovList l;
    Type2 *e;
    s32 ret;

    ret = 0;
    func_0011A518(out, 0, 0x10);
    if (p->f28 != 0) {
        e = p->f34;
    } else {
        e = p->f38;
    }
    if (e != NULL) {
        out->f4 = e->f18->f30;
        *out2 = e->f18->f34;
        if (p->f28 != 0) {
            func_0011A518(p->f34, 0, 0x30);
        } else {
            func_01E9B700(D_00167EF4, e->f18, e->f1C);
            p->f38 = p->f38->f2C;
        }
    }
    if (p->f28 != 0) {
        e = p->f34;
        if (p->f2C == 0 && e->f18 == NULL && e->f20 == 0) {
            m.f0 = 0x10;
            m.f4 = p->f10;
            l.count = 0;
            l.total = 0;
            ret = func_01E9D828(&m, sizeof(m), &l);
            if (ret == 0) {
                p->f2C = 1;
            }
        }
    }
    return ret;
}
