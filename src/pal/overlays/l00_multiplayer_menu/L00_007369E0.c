/* PAL version of func_L00_00732418: the label of the second record is empty. */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    void *f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
} Rec2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    char f54[0xBC];
} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    void *f48[98];
} Lists;

typedef struct {
    char pad0[0x58];
    void *f58;
    char pad5C[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 f240;
    char pad244[0x24C - 0x244];
    void *f24C;
    char pad250[0x260 - 0x250];
    s32 f260;
    s32 f264;
    s32 f268;
    s32 f26C;
    char pad270[0x139C - 0x270];
    s32 f139C;
    s32 f13A0;
    s32 f13A4;
    u8 f13A8;
} Type5;

extern s32 func_0045E850(s32);
extern void func_L00_0071ADF0(void *, u32, s32, void *);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071AFE8(void *, void *);
extern u8 D_L00_004BC658[];
extern char D_L00_002210C0[];

static inline void init_r2(Rec2 *p, s32 a, s32 b, void *c, s32 d, s32 e) {
    p->f0 = -1;
    func_L00_0071ADF0(p, 0xFFFFFFFF, 0, 0);
    p->f0 = 0xC;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
    p->f4C = d;
    p->f50 = e;
}

static inline void init_t1(Type1 *p, u32 id, s32 a, void *b) {
    p->f0 = -1;
    func_L00_0071ADF0(p, id, a, b);
    p->f0 = 0;
}

static inline void init_rec(Rec *p, s32 a, void *b) {
    p->f0 = -1;
    func_L00_0071ADF0(p, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(p, 0xFFFFFFFF, 0, 0, a, b);
}

void *func_L00_007369E0(Type5 *arg0) {
    func_L00_0071AEF0(arg0);
    arg0->f58 = D_L00_004BC658;
    arg0->f238 = 0xFFFFFFFFU;
    arg0->f23C = 0x11;
    arg0->f240 = 0x59000000;
    arg0->f24C = (u8 *)arg0 + 0x13B0;
    {
        s32 ids[7] = { arg0->f240 | 0x2D, arg0->f240 | 0x2C, arg0->f240 | 0x2B, arg0->f240 | 0x2A, arg0->f240 | 0x28, arg0->f240 | 0x27, arg0->f240 | 0x26 };
        Rec2 r0;
        Type1 t0;
        Type1 t1;
        Type1 t2;
        Type1 t3;
        Rec r4;
        Rec r5;
        Rec r6;
        Rec r7;
        Rec r8;
        Lists lists;
        Lists *lp;

        init_r2(&r0, arg0->f240 | 0x10, 7, ids, 0, 0);
        init_t1(&t0, 0xD, arg0->f240 | 0x22, 0);
        init_t1(&t1, 0xC, arg0->f240 | 0x21, 0);
        init_t1(&t2, 0xB, arg0->f240 | 0x20, 0);
        init_t1(&t3, 0xA, arg0->f240 | 0x1F, 0);
        init_rec(&r4, arg0->f240 | 0x1D, D_L00_002210C0);
        init_rec(&r5, arg0->f240 | 0x1C, D_L00_002210C0);
        init_rec(&r6, arg0->f240 | 0x1B, (void *)func_0045E850(0x12C1));
        init_rec(&r7, arg0->f240 | 0x1A, (void *)func_0045E850(0x23C6));
        init_rec(&r8, arg0->f240 | 0x19, (void *)func_0045E850(0x23C1));
        lp = &lists;
        lists.f0 = -1;
        func_L00_0071ADF0(lp, 0xFFFFFFFF, 0, 0);
        lp->f40 = -1;
        lists.f44 = 0xA;
        lists.f48[0] = &r0;
        lists.f48[1] = &t0;
        lists.f48[2] = &t1;
        lists.f48[3] = &t2;
        lists.f48[4] = &t3;
        lists.f48[5] = &r4;
        lists.f48[6] = &r5;
        lists.f48[7] = &r6;
        lists.f48[8] = &r7;
        lists.f48[9] = &r8;
        func_L00_0071AFE8(arg0, lp);
    }
    arg0->f260 = 1;
    arg0->f264 = 0;
    arg0->f268 = 0;
    arg0->f26C = 0;
    arg0->f139C = -1;
    arg0->f13A0 = -1;
    arg0->f13A4 = -1;
    arg0->f13A8 = 0;
    return arg0;
}
