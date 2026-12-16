/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x8];
    s32 (*f8)(s32, s32);
    void (*fC)(s32);
    s32 (*f10)(s32, s32);
    void (*f14)(s32);
} Vt_18;

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
} Ent_C;

typedef struct {
    char _p0[0x8];
    u32 f8;
    u32 fC;
    char _p10[0x48 - 0x10];
    s32 f48;
    s32 f4C;
    void *f50;
    char _p54[0x60 - 0x54];
    void *f60;
} Params;

typedef struct {
    u32 f0;
    char _p4[0x78 - 0x4];
    u8 f78;
    char _p79[0x88 - 0x79];
    u16 *f88;
    u16 *f8C;
    Ent_C *f90;
    s32 f94;
    u32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
} Rec_B4;

extern Vt_18 *D_00167FD0;
extern s32 func_01EA9550(s32 *arg0, s64 arg1);
extern s32 func_01EA95C0(s32 *arg0);
typedef struct Blk Blk;
extern Blk *func_01ED3A50(void);
extern void func_01ED3AE0(s32 arg0);

/* Allocates and initialises the record for n (1..256) slots from params p; on any allocation failure releases what was
 * allocated and returns 0. */
Rec_B4 *func_01ED1E10__pal(u32 n, Params *p) {
    Rec_B4 *r;
    s32 fail;
    s32 w;
    s32 h;
    u32 i;

    fail = 1;
    if (n - 1 >= 0x100) {
        return 0;
    }
    do {
        if (func_01EA9550((s32 *)&r, sizeof(Rec_B4)) != 0) {
            break;
        }
        if (func_01EA9550((s32 *)&r->f8C, n * 2) != 0) {
            break;
        }
        r->f98 = 0x800;
        if (p->f50 != 0) {
            w = p->f48;
            h = p->f4C;
            if (func_01EA9550(&r->fB0, n * 4) != 0) {
                break;
            }
            r->fA0 = D_00167FD0->f8(w, h);
            r->fA4 = D_00167FD0->f8(w / 2, h / 2);
            r->fA8 = D_00167FD0->f8(w / 2, h / 2);
            r->fAC = D_00167FD0->f10(w, h);
            if (r->fA0 == 0 || r->fA4 == 0 || r->fA8 == 0 || r->fAC == 0) {
                break;
            }
            r->f98 = 0x7E00;
        } else if (p->f60 != 0) {
            if (func_01EA9550(&r->fB0, n * 4) != 0) {
                break;
            }
            r->f98 = 0x7E00;
        }
        if (func_01EA9550(&r->f94, r->f98) != 0) {
            break;
        }
        if (func_01EA9550((s32 *)&r->f88, p->fC * p->f8 * 2) != 0) {
            break;
        }
        if (func_01EA9550((s32 *)&r->f90, p->fC * sizeof(Ent_C)) != 0) {
            break;
        }
        for (i = 0; i < p->fC; i++) {
            r->f90[i].f8 = 0xFFFE;
            r->f90[i].f4 = (s32)func_01ED3A50();
            if (r->f90[i].f4 == 0) {
                break;
            }
        }
        fail = 0;
    } while (0);
    if (fail != 0) {
        if (r->fAC != 0) {
            D_00167FD0->f14(r->fAC);
        }
        if (r->fA0 != 0) {
            D_00167FD0->fC(r->fA0);
        }
        if (r->fA4 != 0) {
            D_00167FD0->fC(r->fA4);
        }
        if (r->fA8 != 0) {
            D_00167FD0->fC(r->fA8);
        }
        for (i = 0; i < p->fC; i++) {
            func_01ED3AE0(r->f90[i].f4);
        }
        func_01EA95C0(&r->fB0);
        func_01EA95C0((s32 *)&r->f90);
        func_01EA95C0((s32 *)&r->f88);
        func_01EA95C0(&r->f94);
        func_01EA95C0((s32 *)&r->f8C);
        func_01EA95C0((s32 *)&r);
        return 0;
    }
    for (i = 0; i < p->f8 * p->fC; i++) {
        r->f88[i] = 0xFFFE;
    }
    for (i = 0; i < n; i++) {
        r->f8C[i] = 0xFFFE;
    }
    r->f0 = n;
    r->f78 = 0xFF;
    return r;
}
