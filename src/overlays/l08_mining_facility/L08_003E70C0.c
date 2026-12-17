#include "common.h"

typedef struct {
    void (*fn)(u8 *);
} Hook;

typedef struct {
    s32 x0[2];
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    u8 pad18[0x20 - 0x18];
    s32 x20;
} Vars;

typedef struct {
    u8 pad0[0xBC];
    s16 oclass;
    u8 padBE[0x100 - 0xBE];
} Moby;

extern Moby *D_L08_00222694;

extern s32 func_L08_003E74D0(u8 *);
extern s32 func_00472590(s32, s32);
extern void func_004737F0(void *, s32, f32);
extern s32 func_L08_00670C30(s32);
extern s32 func_L08_00670D50(s32);
extern void func_00473A88(u8 *, s32, s32);
extern void func_L08_00670FB8(s32);
extern void func_L08_006710E8(s32);
extern void func_L01_005241D8(s32);
extern void func_L01_00591C70(u8 *, s32);
extern s32 func_L01_005243A8(s32);
extern s32 func_004534D0(void *);
extern Hook *func_0046D428(s32, s32, s32);
extern void func_L08_003E7578(u8 *);

void func_L08_003E70C0(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    s32 first;
    u8 f;
    s32 i;
    Hook *h;
    f32 t;

    if (func_L08_003E74D0(moby) != 0) {
        return;
    }
    switch (moby[0x20]) {
    case 1:
        f = moby[0xBE];
        if ((f ^ 1) & 1) {
            moby[0xBE] = f | 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            func_004737F0(moby, 0, func_00472590(0, 0x19));
            *(s32 *)(moby + 0x48) = 0;
        }
        if ((vars->x8 != -1 && func_L08_00670C30(vars->x8) != 0) ||
            (vars->xC != -1 && func_L08_00670C30(vars->xC) != 0)) {
            if (vars->x14 != -1 && (vars->x8 == -1 || func_L08_00670D50(vars->x8) == 0) &&
                (vars->xC == -1 || func_L08_00670D50(vars->xC) == 0)) {
                func_00473A88(moby, 3, -1);
            } else {
                func_00473A88(moby, 2, -1);
            }
        } else {
            return;
        }
    case 2:
    case 3:
        f = moby[0xBE];
        if ((f ^ 1) & 1) {
            moby[0xBE] = f | 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            func_L08_00670FB8(vars->x8);
            func_L08_00670FB8(vars->xC);
            func_L08_006710E8(vars->x10);
            if (moby[0x20] == 3) {
                func_L01_005241D8(vars->x14);
            }
            func_L01_00591C70(moby, 0);
        }
        if (moby[0x20] == 3 && func_L01_005243A8(vars->x14) == 0) {
            return;
        }
        switch (moby[0x67]) {
        case 0:
            f = moby[0xBE];
            if (!(f & 0x20)) {
                moby[0xBE] = f | 0x20;
                first = 1;
            } else {
                first = 0;
            }
            if (first) {
                vars->x20 = (moby[0x20] == 2) ? 15 : 90;
            }
            if (func_004534D0(&vars->x20) != 0) {
                for (i = 0; i < 2; i++) {
                    if (vars->x0[i] != -1) {
                        h = func_0046D428(D_L08_00222694[vars->x0[i]].oclass, 0x13, 0xC);
                        if (h != NULL && h->fn != NULL) {
                            h->fn((u8 *)&D_L08_00222694[vars->x0[i]]);
                        }
                    }
                }
                func_L01_00591C70(moby, 1);
            }
            break;
        case 1:
            f = moby[0xBE];
            if (!(f & 0x20)) {
                moby[0xBE] = f | 0x20;
                first = 1;
            } else {
                first = 0;
            }
            if (first) {
                vars->x20 = (moby[0x20] == 2) ? 30 : 60;
            }
            if (func_004534D0(&vars->x20) != 0) {
                func_L08_003E7578(moby);
                func_L01_00591C70(moby, 2);
            }
            break;
        case 2:
            f = moby[0xBE];
            if (!(f & 0x20)) {
                moby[0xBE] = f | 0x20;
                first = 1;
            } else {
                first = 0;
            }
            if (first) {
                vars->x20 = (moby[0x20] == 2) ? 15 : 240;
            }
            if (func_004534D0(&vars->x20) != 0) {
                t = *(f32 *)(moby + 0x48) + 0.01f;
                *(f32 *)(moby + 0x48) = t;
                if (1.0f <= t) {
                    *(f32 *)(moby + 0x48) = 1.0f;
                    func_00473A88(moby, 4, -1);
                }
            }
            break;
        }
        break;
    case 4:
        f = moby[0xBE];
        if ((f ^ 1) & 1) {
            moby[0xBE] = f | 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        break;
    }
}
