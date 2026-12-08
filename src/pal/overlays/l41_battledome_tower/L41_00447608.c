#include "common.h"

typedef struct Type3 {
    s32 f0;
    char _p4[0xC];
    s32 f10;
    char _p14[0x60];
    u8 f74;
} Type3;

typedef struct Type1 {
    char _p0[0xAC];
    Type3 *fAC;
} Type1;

typedef struct Type4 {
    char _p0[0x27B];
    u8 f27B;
} Type4;

typedef struct Type2 {
    char _p0[0x2EC];
    Type1 *f2EC;
    char _p2F0[0xE];
    s16 f2FE;
    char _p300[0x25CC - 0x300];
    s32 f25CC;
    char _p25D0[0x266D - 0x25D0];
    u8 f266D;
    char _p266E[0x26E4 - 0x266E];
    s32 f26E4;
    char _p26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    char _p2E24[0x2EFC - 0x2E24];
    Type4 *f2EFC;
    char _p2F00[0x14];
    s32 f2F14;
} Type2;

typedef struct Type5 {
    char _p0[9];
    s8 f9;
    char _pA[0x16];
    u8 f20;
    char _p21[0xE];
    s8 f2F;
} Type5;

extern Type5 *D_0021E078;

extern s32 func_L41_004475C0(void *);
extern s32 func_0053F550(void *);
extern s32 func_00527668(void *);
extern s32 func_L41_00447520(s32);
extern s32 func_00548DA0(u8 *, s32);
extern s16 func_00547E00(u8 *, s32);
extern s16 func_00547E30(s32, s32);
extern s32 func_L41_00446010(void *);
extern s32 func_L41_00445FA8(s32);
extern s32 func_0054A190(s32, s32);
extern s32 func_0045D950(s16, s16, s32);

/* Whether b's linked object (+0x2EFC) has its 0x27B flag set while b is in state 0x31. */
static inline long func_L41_00447608_flag(Type2 *b) {
    long r = 0;
    s32 t;
    if (b->f2EFC != 0 && b->f2EFC->f27B != 0) {
        t = b->f25CC == 0x31;
        r = t;
    }
    return r;
}

#define CAN_ACT(b) \
    (!((b)->f2E20 <= 0.0f) && \
     (b)->f25CC != 0x39 && \
     (b)->f25CC != 0x68 && \
     (b)->f25CC != 0x6A && \
     (b)->f25CC != 0x76 && \
     (b)->f25CC != 0x7A && \
     (b)->f25CC != 0x7B && \
     (b)->f25CC != 0x7E && \
     (b)->f25CC != 0x7F && \
     (b)->f25CC != 0x94 && \
     (b)->f25CC != 0x99 && \
     func_0053F550(b) == 0 && \
     !(func_L41_00447608_flag(b) & 0xFF))

/* Checks whether b may act on a; runs the per-kind check or reports the failure. */
s32 func_L41_00447608(Type1 *a, Type2 *b) {
    s32 ret = 0;
    Type3 *c = a->fAC;
    s32 busy = func_L41_004475C0(b);
    s32 id, t, n;

    if (b != 0 && b->f2EC == a && b->f2FE == 0 && busy == 0 && CAN_ACT(b) &&
        func_00527668(b) != 0 &&
        (b->f2F14 == c->f74 || (c->f74 == 10 && D_0021E078->f9 == 0 && D_0021E078->f2F != 0))) {
        switch (c->f0) {
        case 1:
        case 2:
            ret = 1;
            break;
        case 3:
        case 4:
            id = func_L41_00447520(c->f10);
            if (!(u8)func_00548DA0((u8 *)b->f26E4, id) ||
                (D_0021E078->f20 == 0 && func_00547E00((u8 *)b->f26E4, id) < func_00547E30(b->f26E4, id))) {
                ret = 1;
            }
            break;
        case 5:
            t = func_L41_00446010(b);
            if (t > 0) {
                n = func_L41_00445FA8(c->f10);
                if (n > 0) {
                    ret = func_0054A190(t, n) != 0;
                }
            }
            break;
        }
    } else if (b != 0 && b->f266D != 0 && b->f2EC == a && b->f2FE == 0 && CAN_ACT(b) &&
               b->f2F14 != c->f74 && D_0021E078->f9 != 0 && D_0021E078->f2F != 0) {
        func_0045D950(0x2F5E, 0x63F, 2);
    }
    return ret;
}
