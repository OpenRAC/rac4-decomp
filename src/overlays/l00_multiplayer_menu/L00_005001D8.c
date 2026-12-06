/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C43D8). */
/* Best: ee29check.sh 155 diff, but all of it is one shifted instruction: retail loads arg0->f50
 * (lw $v0,0x50($s1)) after the first stores to p and leaves jalr with a nop delay slot; ours hoists
 * the load above the stores into the jalr delay. Everything else lines up (gotos fail/cleanup
 * are the original error-macro shape). Tried p->f0->f50, an s32 field with a cast (worse). */
typedef struct {
    char _p0[0x50];
    u64 (*f50)(void);
} Type2;
typedef struct {
    Type2 *f0;
    char _p4[0x10 - 0x4];
    s32 *f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u64 f20;
    s32 f28;
    s32 f2C;
    s32 f30;
    char _p34[0x38 - 0x34];
    u64 f38;
    s32 f40;
    s32 f44;
    s32 f48;
    char f4C[0x78 - 0x4C];
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    char _pB4[0xD8 - 0xB4];
    s32 fD8;
    s32 fDC;
    void *fE0;
    char _pE4[0xF8 - 0xE4];
    char fF8[0x100 - 0xF8];
    s32 f100;
    s32 f104;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118;
    char _p11C[0x120 - 0x11C];
} Type3;
typedef struct {
    char _p0[0x8];
    s32 f8;
} Type4;

extern char D_00528600[];
extern char D_00528630[];
extern char D_004ACB00[];
extern char D_004ACB30[];
extern char D_004ACB40[];
extern char D_004ACB50[];
extern char D_004ACB60[];
extern Type4 *func_L00_00507D60(void);
extern void func_L00_004F84C8(s32, s32, s32, void *, s32);
extern void *func_L00_00508028(void *);
extern void *func_L00_004FACD8(s32);
extern void * func_0011A518(void *, s32, s32);
extern s32 func_L00_004FF228(void);
extern s32 func_L00_004F8888(void *, void *);
extern s32 func_L00_004F7E90(void);
extern s32 func_L00_00528568(void);
extern void func_L00_005063D0(Type2 *, s32 **, s32 *, char *);
extern s32 func_L00_0051A970(char *);
extern s32 func_L00_00500D30(s32);
extern void func_L00_0051AD48(s32, Type3 *, void *);
extern void func_L00_005004A8(Type3 *);

Type3 *func_L00_005001D8(Type2 *arg0) {
    Type3 *p;
    s32 g;

    g = func_L00_00507D60()->f8;
    if (arg0 == 0) {
        func_L00_004F84C8(0x14, 0xA8, 0xC4, 0, 0);
        return 0;
    }
    p = func_L00_004FACD8(sizeof(Type3));
    if (p == 0) {
        goto fail;
    }
    func_0011A518(p, 0, sizeof(Type3));
    p->f30 = 2;
    p->f20 = 0x5000;
    p->f0 = arg0;
    p->f18 = 0;
    p->f28 = 0;
    p->f2C = 0;
    p->f38 = p->f0->f50();
    p->f40 = 0;
    p->f44 = 0;
    p->f48 = 0;
    func_0011A518(p->f4C, 0, sizeof(p->f4C));
    p->f7C = 0;
    p->f80 = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f8C = 0;
    p->f90 = 0;
    p->f94 = 0;
    p->f98 = 0;
    p->f9C = 0;
    p->fA4 = 0;
    p->fAC = 0;
    p->fB0 = 0;
    p->f78 = 1;
    p->fA8 = -1;
    if ((p->fA0 = func_L00_004FF228()) == 0) {
        goto fail;
    }
    p->fD8 = 0;
    p->fDC = 0;
    if ((p->f1C = func_L00_004F8888(D_00528600, D_00528630)) == 0) {
        goto fail;
    }
    if ((p->f18 = func_L00_004F7E90()) != 0) {
        if (func_L00_00528568() < 0) {
            func_L00_004F84C8(0x14, 0xA8, 0x10D, 0, 0);
            goto fail;
        }
    }
    func_L00_005063D0(p->f0, &p->f10, &p->f14, D_004ACB00);
    if (p->f10 == 0 || *p->f10 <= 0) {
        func_L00_004F84C8(0x14, 0xA8, 0xA1, 0, 0);
        goto cleanup;
    }
    if ((p->f100 = func_L00_0051A970(D_004ACB30)) == 0) {
        func_L00_004F84C8(0x14, 0xA8, 0xF1, 0, 0);
        goto cleanup;
    }
    if ((p->f104 = func_L00_0051A970(D_004ACB40)) == 0) {
        func_L00_004F84C8(0x14, 0xA8, 0xF2, 0, 0);
        goto cleanup;
    }
    if ((p->f108 = func_L00_0051A970(D_004ACB50)) == 0) {
        func_L00_004F84C8(0x14, 0xA8, 0xF3, 0, 0);
        goto cleanup;
    }
    if (func_L00_00500D30(2)) {
        if ((p->f10C = func_L00_0051A970(D_004ACB60)) == 0) {
            func_L00_004F84C8(0x14, 0xA8, 0x44E, 0, 0);
            goto cleanup;
        }
    } else {
        p->f10C = 0;
    }
    if ((p->fE0 = func_L00_00508028(0)) == 0) {
        goto fail;
    }
    func_L00_0051AD48(g, p, p->fF8);
    p->f118 = 0x1000;
    p->f114 = 0x4000;
    p->f110 = 0;
    return p;
fail:
    func_L00_004F84C8(0x14, 0xA8, 0x21, 0, 0);
cleanup:
    if (p != 0) {
        func_L00_005004A8(p);
    }
    return 0;
}
