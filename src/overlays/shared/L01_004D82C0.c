/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 f104;
    u8 pad108;
    u8 f109;
    u8 f10A;
    u8 f10B;
    s32 f10C;
    u8 pad110[4];
    s16 f114;
    s16 f116;
    f32 f118;
    f32 f11C;
    u8 pad120[4];
    s32 f124;
    u8 f128;
} Vars4D82C0;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x47];
    u8 f68;
    u8 pad69[0x43];
    Vars4D82C0 *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x39];
    f32 fF8;
} Moby4D82C0;

extern s32 func_L01_004D88A0(Moby4D82C0 *);
extern s32 func_L01_00626740(s32, Moby4D82C0 *);
extern void func_004E19D8(s32, Moby4D82C0 *);
extern void func_004E2038(s32, s32, Moby4D82C0 *, s32);
extern void func_004E1F90(s32, s32, Moby4D82C0 *);
extern s32 func_00453508(s16 *);
extern void func_00473A88(Moby4D82C0 *, s32, s32);
extern void func_00476F88(Moby4D82C0 *, s32, s32, s32);
extern void func_L01_00586440(Moby4D82C0 *, s32);
extern f32 func_00453BF8(f32, f32);
extern void func_L01_005A4648(Moby4D82C0 *);
extern void func_L01_005A4680(Moby4D82C0 *);
extern void func_004771B0(Moby4D82C0 *, s32);
extern void func_L01_004D89B0(Moby4D82C0 *);
extern void func_L01_004D8AF0(Moby4D82C0 *, s32);

static inline s32 first_time_4D82C0(Moby4D82C0 *m) {
    if ((m->fBE ^ 1) & 1) {
        m->fBE |= 1;
        return 1;
    }
    return 0;
}

void func_L01_004D82C0(Moby4D82C0 *arg0) {
    Vars4D82C0 *v = arg0->fAC;
    s32 done;

    if (v == NULL) {
        if (arg0->f20 == 0) {
            arg0->f20++;
        }
        return;
    }
    if (func_L01_004D88A0(arg0) != 0) {
        return;
    }

    done = 0;
    switch (arg0->f20) {
        case 1:
            if (first_time_4D82C0(arg0)) {
                if (arg0->f68 == 2) {
                    if (v->f124 == -1) {
                        v->f114 = (s32)(v->f104 * 60.0f) - v->f116;
                    } else {
                        f32 tot = (s32)(v->f124 * 60.0f);
                        f32 len = (s32)(v->f104 * 60.0f);
                        f32 cur = v->f116;
                        f32 r;
                        r = cur / tot;
                        v->f114 = (s32)(len * (1.0f - r));
                    }
                } else if (arg0->f68 == 5) {
                    v->f114 = (s32)(v->f104 * 60.0f);
                }
                if (func_L01_00626740(0, arg0) == 0) {
                    func_004E19D8(1, arg0);
                    func_004E2038(0, 4, arg0, 0x2077);
                }
                if (0.0f < v->f11C && func_00453508(&v->f114) && v->f10B == 0) {
                    func_00473A88(arg0, 4, -1);
                }
                break;
            }
            func_00473A88(arg0, 2, -1);
        case 2:
        case 3:
            if (first_time_4D82C0(arg0)) {
                func_004E19D8(0, arg0);
                func_004E2038(1, 4, arg0, 0x2077);
                if (v->f124 == -1) {
                    v->f116 = (s32)(v->f104 * 60.0f) - v->f114;
                } else {
                    f32 len = (s32)(v->f104 * 60.0f);
                    f32 tot = (s32)(v->f124 * 60.0f);
                    f32 cur = v->f114;
                    f32 r;
                    r = cur / len;
                    v->f116 = (s32)(tot * (1.0f - r));
                }
            }
            if (v->f11C < 0.0f && func_00453508(&v->f116)) {
                func_00473A88(arg0, (arg0->f20 == 2) ? 5 : 6, -1);
            }
            break;
        case 4:
            if (first_time_4D82C0(arg0)) {
                if (v->f109 == 0) {
                    func_00476F88(arg0, 4, 0, 0);
                    func_004E1F90(3, 0, arg0);
                }
                func_004E19D8(0, arg0);
                func_004E2038(2, 4, arg0, 0x2077);
                if (v->f10C != -1) {
                    v->f116 = (s32)(v->f10C * 60.0f);
                }
                if (v->f128 != 0) {
                    func_L01_00586440(arg0, 1);
                }
            }
            if (v->f10C != -1 && func_00453508(&v->f116)) {
                if (v->f124 == -1) {
                    v->f116 = (s32)(v->f104 * 60.0f) - v->f114;
                } else {
                    f32 len = (s32)(v->f104 * 60.0f);
                    f32 tot = (s32)(v->f124 * 60.0f);
                    f32 cur = v->f114;
                    f32 r;
                    r = cur / len;
                    v->f116 = (s32)(tot * (1.0f - r));
                }
                func_00473A88(arg0, 2, -1);
            }
            break;
        case 5:
        case 6:
            if (func_00453BF8(arg0->fF8, v->f118) < 0.017453292f) {
                func_004E19D8(1, arg0);
            }
            done = 1;
            break;
    }

    if (arg0->f20 == 4 || arg0->f20 == 6) {
        func_L01_005A4648(arg0);
    } else {
        func_L01_005A4680(arg0);
    }
    if (arg0->f20 != 6 || v->f10A == 0) {
        func_004771B0(arg0, 0);
    }
    func_L01_004D89B0(arg0);
    func_L01_004D8AF0(arg0, done);
}
