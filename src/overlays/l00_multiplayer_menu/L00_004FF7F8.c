/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C39F8 (L39); names from relocations vs retail. */
#include "common.h"




struct S_004C37E0;

struct S_004C39F8;

typedef struct {
    u8 b[32];
} B_004C37E0;

typedef struct S_004C37E0 S_004C37E0;

typedef struct {
    char _p0[0x4];
    s32 (*f4)(S_004C37E0 *);
} V_004C37E0;

typedef struct {
    char _p0[0x10];
    void *f10;
} K_004C37E0;

typedef struct {
    K_004C37E0 *f0;
    char _p4[0x8 - 0x4];
    u64 f8;
    char _p10[0x78 - 0x10];
    char f78[0xA0 - 0x78];
    char *fA0;
    char _pA4[0xA8 - 0xA4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    B_004C37E0 fB8;
} A_004C37E0;

typedef struct {
    char _p0[0x114];
    s32 f114;
    s32 f118;
} D_004C37E0;

struct S_004C37E0 {
    char _p0[0x8];
    V_004C37E0 *f8;
    char _pC[0x24 - 0xC];
    s32 f24;
    char _p28[0x84 - 0x28];
    char *f84;
    s32 f88;
    s32 f8C;
    B_004C37E0 f90;
    char _pB0[0xB4 - 0xB0];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    char _pC0[0xDC - 0xC0];
    D_004C37E0 *fDC;
    char _pE0[0xE8 - 0xE0];
    u64 fE8;
    char fF0[0xFC - 0xF0];
    s32 fFC;
    u64 f100;
    char _p108[0x110 - 0x108];
    s32 f110;
    s32 f114;
    char _p118[0x128 - 0x118];
    void *f128;
    char _p12C[0x130 - 0x12C];
};

extern s32 *func_L00_00507D60(void);

extern void func_L00_004FAD28(void *);

extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);

extern void func_L00_0051A7B8(void *);

extern void func_L00_005004A8(A_004C37E0 *);

typedef struct S_004C39F8 S_004C39F8;
typedef struct {
    char _p0[0xC];
    void (*fC)(S_004C39F8 *);
} M_004C39F8;
struct S_004C39F8 {
    char _p0[0x8];
    M_004C39F8 *f8;
    void *fC;
    void *f10;
    void *f14;
    char _p18[0x3C - 0x18];
    void *f3C;
    char _p40[0x60 - 0x40];
    void *f60;
    void *f64;
    char _p68[0x84 - 0x68];
    void *f84;
    void *f88;
    char _p8C[0xB0 - 0x8C];
    void *fB0;
    char _pB4[0xDC - 0xB4];
    void *fDC;
    char _pE0[0xF0 - 0xE0];
    char fF0[0xF8 - 0xF0];
    void *fF8;
    s32 fFC;
    char _p100[0x128 - 0x100];
    void *f128;
};

extern char D_004AC9F0[];
extern void func_L00_0051AC70(s32, void *, void *);
extern void *func_L00_00516DC0(void *);
extern void func_L00_005168B0(void *);
extern void func_L00_00516E40(void *);
extern void func_L00_00516F68(void *);
extern void func_L00_00508338(void *);
extern void func_L00_00507BC0(S_004C39F8 *);
extern void func_L00_00507938(void *);
extern void func_L00_00500AA8(S_004C39F8 *);
extern void func_L00_004F79A0(void *);
extern void D_004F7C28(void *);
extern void func_L00_00508310(void *, void (*)(void *));
extern void func_L00_004FF298(void *);

void func_L00_004FF7F8(S_004C39F8 *s) {
    s32 g;

    g = *func_L00_00507D60();
    if (func_L00_004FAAF0(&s->fFC, -1, 0xF, D_004AC9F0, 0x160) > 0) {
        return;
    }
    func_L00_0051AC70(g, s, s->fF0);
    if (s->f14 != 0) {
        if (s->f14 == s->f10) {
            s->f10 = func_L00_00516DC0(s->f10);
        }
        func_L00_005168B0(s->f14);
        s->f14 = 0;
    }
    if (s->fC != 0) {
        func_L00_00516E40(s->fC);
    }
    if (s->f10 != 0 && s->f10 != s->fC) {
        func_L00_00516E40(s->f10);
    }
    if (s->f3C != 0) {
        func_L00_00516F68(s->f3C);
    }
    if (s->f60 != 0) {
        func_L00_00508338(s->f60);
    }
    if (s->f64 != 0) {
        func_L00_00508338(s->f64);
    }
    if (s->fB0 != 0) {
        func_L00_00507BC0(s);
        func_L00_00507938(s->fB0);
    }
    func_L00_00500AA8(s);
    if (s->f88 != 0) {
        func_L00_00508310(s->f88, func_L00_004F79A0);
    }
    if (s->f84 != 0) {
        func_L00_004FF298(s->f84);
    }
    if (s->f128 != 0) {
        func_L00_0051A7B8(s->f128);
    }
    if (s->fDC != 0) {
        func_L00_005004A8(s->fDC);
    }
    if (s->fF8 != 0) {
        func_L00_00508310(s->fF8, D_004F7C28);
    }
    if (s->f8 != 0) {
        s->f8->fC(s);
    }
    func_L00_004FAD28(s);
}
