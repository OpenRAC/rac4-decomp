#include "common.h"

typedef struct Moby4A4DF0 Moby4A4DF0;

typedef struct {
    s32 f0;
    Moby4A4DF0 *f4;
    u8 pad8[4];
    void (*fC)(Moby4A4DF0 *, Moby4A4DF0 *);
} Target4A4DF0;

typedef struct {
    u8 pad0[0x670];
    u8 f670;
    u8 pad671;
    u8 f672;
    u8 f673;
    u8 pad674[0x30];
    s16 f6A4;
    s16 f6A6;
    u8 pad6A8[0x10];
    s32 f6B8;
    Target4A4DF0 *f6BC;
} Vars4A4DF0;

struct Moby4A4DF0 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x46];
    u8 f67;
    u8 pad68;
    u8 f69;
    u16 f6A;
    u8 pad6C[0x40];
    Vars4A4DF0 *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[0x2FB8 - 0xBE];
    u8 f2FB8;
};

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x18];
} Elem20_4A4DF0;

extern Moby4A4DF0 *D_00247800[];
extern Moby4A4DF0 *D_0021E808;
extern Elem20_4A4DF0 D_003B7BB0[];

extern Target4A4DF0 *func_L01_005A54F0(u8);
extern Target4A4DF0 *func_L01_005A4CF0(Moby4A4DF0 *, Target4A4DF0 *);
extern void func_00473A88(Moby4A4DF0 *, s32, s32);
extern void *func_0046D428(s16, s32, s32);
extern void func_L01_005A4D30(Moby4A4DF0 *, Target4A4DF0 *);
extern void func_L01_004A8320(Moby4A4DF0 *, s32);
extern void func_L01_005A4D00(Moby4A4DF0 *, Target4A4DF0 *, s32);
extern s32 func_L00_005A7230(Moby4A4DF0 *, s32, Moby4A4DF0 *, s32, f32);
extern void func_0045D7B0(s32, s32, s32, Moby4A4DF0 *, f32, f32, f32, f32);

void func_L01_004A4DF0(Moby4A4DF0 *arg0) {
    Vars4A4DF0 *s1 = arg0->fAC;
    Target4A4DF0 *s2;

    if (s1->f670 != 0 && arg0->f20 != 0x13) {
        return;
    }

    s2 = func_L01_005A54F0(s1->f672);
    if (s2 == NULL) {
        return;
    }

    if (arg0->f69 == 7) {
        if (s2->f0 == 9 && arg0->f6A >= 3) {
            s1->f6BC = func_L01_005A4CF0(arg0, s2);
            func_00473A88(arg0, 0x17, 6);
        }
        return;
    }

    if (arg0->f20 == 0xE) {
        return;
    }

    if (s2->f0 == 1) {
        Target4A4DF0 *v1 = s1->f6BC;
        if (v1 != NULL) {
            if (arg0->f20 == 0x13) {
                if (arg0->f67 < 5) {
                    arg0->f67 = 2;
                }
                return;
            }
            if (arg0->f20 == 0x12) {
                Moby4A4DF0 *m = v1->f4;
                if (m != NULL && v1->f0 == 0xA) {
                    Target4A4DF0 *vt = (Target4A4DF0 *)func_0046D428(m->fBC, 5, 0x10);
                    if (vt != NULL) {
                        vt->fC(s1->f6BC->f4, arg0);
                    }
                }
            }
            func_L01_005A4D30(arg0, s1->f6BC);
            s1->f6BC = NULL;
        }
        if (s1->f6A6 == 0) {
            func_L01_004A8320(arg0, 1);
            s1->f6A6 = 0x258;
        } else {
            s1->f6A6 = 0x258;
        }
        return;
    }

    if (arg0->f69 == 6 || arg0->f69 == 3) {
        return;
    }

    if (s1->f6BC != NULL) {
        func_L01_005A4D00(arg0, s1->f6BC, 0);
        s1->f6BC = NULL;
    }

    s1->f6BC = func_L01_005A4CF0(arg0, s2);
    if (s1->f6BC == NULL) {
        return;
    }

    if (s1->f6BC->f0 == 0xA) {
        s32 n = func_L00_005A7230((Moby4A4DF0 *)((u8 *)s1->f6BC->f4 + 0x10), 1, arg0, 0, 2.0f);
        s32 i;
        for (i = 0; i < n; i++) {
            s16 oc = D_00247800[i]->fBC;
            if (oc == 0x2722 || oc == 0x2054 || oc == 0x2064 || oc == 0x205E) {
                func_0045D7B0(0x354B, -1, 3, arg0, 0.0f, 1.0f, 0.0f, 64.0f);
                func_L01_005A4D30(arg0, s1->f6BC);
                s1->f6BC = NULL;
                return;
            }
        }
    }

    if (s1->f6BC->f0 == 0xC && D_0021E808->f2FB8 == 0) {
        func_L01_005A4D30(arg0, s1->f6BC);
        s1->f6BC = NULL;
        return;
    }

    func_L01_004A8320(arg0, s1->f6BC->f0);
    switch (s1->f6BC->f0) {
    case 7:
        func_00473A88(arg0, 8, 6);
        break;
    case 2:
        func_00473A88(arg0, 0xD, 6);
        break;
    case 3:
        func_00473A88(arg0, 0xF, 6);
        break;
    case 4:
        func_00473A88(arg0, 0xC, 6);
        break;
    case 5:
        func_00473A88(arg0, 0x10, 6);
        break;
    case 6:
        func_00473A88(arg0, 0x13, 6);
        break;
    case 8:
        func_00473A88(arg0, 0x11, 6);
        break;
    case 10:
        func_00473A88(arg0, 0x12, 6);
        break;
    case 11:
        func_00473A88(arg0, 0x14, 6);
        break;
    case 12:
        func_00473A88(arg0, 0x15, 6);
        break;
    default:
        func_L01_005A4D30(arg0, s1->f6BC);
        s1->f6BC = NULL;
        break;
    }

    if (s1->f6BC != NULL) {
        s1->f6B8 = D_003B7BB0[s1->f6BC->f0].f4;
        s1->f673 = (u8)s1->f6BC->f0;
        s1->f6A4 = 0;
    }
}
