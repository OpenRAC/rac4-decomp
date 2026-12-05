/* cflags: @divpad */
#include "common.h"

typedef struct Vars {
    u8 _p0[0x104];
    s32 x104;
    u8 _p108;
    u8 x109;
    u8 x10A;
    u8 x10B;
    s32 x10C;
    u8 _p110[4];
    s16 x114;
    s16 x116;
    f32 x118;
    f32 x11C;
    u8 _p120[4];
    s32 x124;
    u8 x128;
} Vars;

extern s32 func_00453D20(s16 *);
extern f32 func_00454410(f32, f32);
extern void func_004E2938(s32, u8 *);
extern s32 func_004E2F98(s32, s32, u8 *, s32);
extern s16 func_004E2EF0(s32, s32, u8 *);
extern void func_004778A8(u8 *, s32, s32, s32);
extern void func_00477AD0(u8 *, s32);
extern void func_00474368(void *, s32, s32);
extern void func_L01_0058A700(u8 *, s32);
extern s32 func_L01_0062B6C0(s32, u8 *);
extern s32 func_L01_004DA820(u8 *);
extern void func_L01_004DA930(u8 *);
extern void func_L01_004DAA70(u8 *, s32);
extern s32 func_L01_005A89F8(void *);
extern s32 func_L01_005A89C0(const u8 *);

static inline s32 first_time(u8 *moby) {
    s32 first;
    u8 flags = moby[0xBE];
    if ((flags ^ 1) & 1) {
        first = 1;
        moby[0xBE] = flags | 1;
    } else {
        first = 0;
    }
    return first;
}

static inline s16 scaledA(Vars *v, s16 *other) {
    s32 a;
    s32 b;
    f32 r;

    if (v->x124 == -1) {
        return (s32)(v->x104 * 50.0f) - *other;
    }
    a = v->x124 * 50.0f;
    b = v->x104 * 50.0f;
    r = (f32)*other / (f32)a;
    return (f32)b * (1.0f - r);
}

static inline s16 scaledB(Vars *v, s16 *other) {
    s32 a;
    s32 b;
    f32 r;

    if (v->x124 == -1) {
        return (s32)(v->x104 * 50.0f) - *other;
    }
    b = v->x104 * 50.0f;
    a = v->x124 * 50.0f;
    r = (f32)*other / (f32)b;
    return (f32)a * (1.0f - r);
}

static inline void storeA(Vars *v, s16 *other) {
    s32 a;
    s32 b;
    f32 r;

    if (v->x124 == -1) {
        v->x114 = (s32)(v->x104 * 50.0f) - *other;
        return;
    }
    a = v->x124 * 50.0f;
    b = v->x104 * 50.0f;
    r = (f32)*other / (f32)a;
    v->x114 = (s16)((f32)b * (1.0f - r));
}

void func_L01_004DA240(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    s32 done;

    if (vars == NULL) {
        if (moby[0x20] == 0) {
            moby[0x20]++;
        }
        return;
    }
    if (func_L01_004DA820(moby) != 0) {
        return;
    }
    done = 0;
    switch (moby[0x20]) {
    case 1:
        if (first_time(moby)) {
            if (moby[0x68] == 2) {
                storeA(vars, &vars->x116);
            } else if (moby[0x68] == 5) {
                vars->x114 = vars->x104 * 50.0f;
            }
            if (func_L01_0062B6C0(0, moby) == 0) {
                func_004E2938(1, moby);
                func_004E2F98(0, 4, moby, 0x2077);
            }
            if (vars->x11C > 0.0f && func_00453D20(&vars->x114) != 0 && vars->x10B == 0) {
                func_00474368(moby, 4, -1);
            }
            break;
        }
        func_00474368(moby, 2, -1);
    case 2:
    case 3:
        if (first_time(moby)) {
            func_004E2938(0, moby);
            func_004E2F98(1, 4, moby, 0x2077);
            vars->x116 = scaledB(vars, &vars->x114);
        }
        if (vars->x11C < 0.0f && func_00453D20(&vars->x116) != 0) {
            func_00474368(moby, moby[0x20] == 2 ? 5 : 6, -1);
        }
        break;
    case 4:
        if (first_time(moby)) {
            if (vars->x109 == 0) {
                func_004778A8(moby, 4, 0, 0);
                func_004E2EF0(3, 0, moby);
            }
            func_004E2938(0, moby);
            func_004E2F98(2, 4, moby, 0x2077);
            if (vars->x10C != -1) {
                vars->x116 = vars->x10C * 50.0f;
            }
            if (vars->x128 != 0) {
                func_L01_0058A700(moby, 1);
            }
        }
        if (vars->x10C != -1 && func_00453D20(&vars->x116) != 0) {
            vars->x116 = scaledB(vars, &vars->x114);
            func_00474368(moby, 2, -1);
        }
        break;
    case 5:
    case 6:
        if (func_00454410(*(f32 *)(moby + 0xF8), vars->x118) < 0.017453292f) {
            func_004E2938(1, moby);
        }
        done = 1;
        break;
    }
    if (moby[0x20] == 4 || moby[0x20] == 6) {
        func_L01_005A89C0(moby);
    } else {
        func_L01_005A89F8(moby);
    }
    if (moby[0x20] != 6 || vars->x10A == 0) {
        func_00477AD0(moby, 0);
    }
    func_L01_004DA930(moby);
    func_L01_004DAA70(moby, done);
}
