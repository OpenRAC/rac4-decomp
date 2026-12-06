/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CB730). */
typedef struct Type2 {
    u8 pad0[0x1C];
    void *f1C;
    u8 pad20[0x38 - 0x20];
    unsigned long f38;
} Type2;

typedef struct Type3 {
    s32 f0;
    u8 pad4[0x44 - 0x4];
    s32 f44;
    u8 f48[0x68 - 0x48];
    s32 f68;
    u8 f6C[0xA0 - 0x6C];
    unsigned long fA0;
} Type3;

typedef struct Type4 {
    s32 f0;
    u8 pad4[0x8C - 0x4];
    s32 f8C;
    u8 f90[0xB0 - 0x90];
    Type3 *fB0;
    u8 padB4[0xDC - 0xB4];
    Type2 *fDC;
} Type4;

extern void *func_L00_00507498(void);
extern unsigned long func_L00_005285D8(Type4 *);
extern void func_L00_00507938();
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_00520E90(void);
extern void func_L00_00520DC8(s32, void *, s32);
extern s32 func_L00_004FAAC0(s32, s32, char *, s32);
extern s32 func_L00_004F8BE0(void *, Type3 *);
extern void func_0011A370(void *, void *, s32);
extern char D_004ACE68[];

s32 func_L00_00507530(Type4 *a0, s32 a1)
{
    Type3 *s;
    unsigned long v;
    s32 x;
    s32 r;

    s = func_L00_00507498();
    if (s == 0) {
        return 0;
    }
    v = a0->fDC->f38;
    if (v != 0) {
        s->fA0 = v;
    } else {
        s->fA0 = func_L00_005285D8(a0);
    }
    if (a0->fB0 != 0) {
        func_L00_00507938(a0->fB0);
        a0->fB0 = 0;
    }
    if (a1 != 0) {
                if (a0->f0 == 2) {
            s->f0 = a0->f0;
            s->f44 = 0x10;
        } else if (a0->f0 == 0x300) {
            s->f0 = a0->f0;
            s->f44 = 0x20;
        } else if (a0->f0 == 0x301) {
            s->f0 = a0->f0;
            s->f44 = 0x20;
        } else {
            func_L00_004F84C8(0x14, 0xB5, 0x103, 0, 0);
            func_L00_00507938(s);
            return 0;
        }
        do {
            func_L00_00520DC8(func_L00_00520E90(), s->f48, s->f44);
            func_L00_004FAAC0(5, 0xC, D_004ACE68, 0x87);
            r = func_L00_004F8BE0(a0->fDC->f1C, s);
            func_L00_004FAAC0(6, 0xC, D_004ACE68, 0x8A);
        } while (r != 0);
    } else {
        s->f44 = 0;
    }
    func_0011A370(s->f6C, a0->f90, a0->f8C);
    s->f68 = a0->f8C;
    a0->fB0 = s;
    s->f0 = a0->f0;
    return 1;
}
