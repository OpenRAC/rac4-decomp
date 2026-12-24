/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x46];
    u8 f46;
} Kind;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Kind *f24;
    u8 pad28[0x60 - 0x28];
    s32 f60;
    u8 pad64[3];
    u8 f67;
    u8 f68;
    u8 pad69[0x98 - 0x69];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 fBE;
    u8 padBF[0xE0 - 0xBF];
    vu0_q fE0;
} Moby;

typedef struct {
    u8 pad000[0x270];
    vu0_q f270;
    u8 pad280[0x2B0 - 0x280];
    Moby *f2B0;
    u8 pad2B4[0x2D0 - 0x2B4];
    s32 f2D0;
    u8 pad2D4[0x330 - 0x2D4];
    s32 f330;
} Vehicle;

struct Vars {
    Vehicle *f0;
    Moby *f4;
    f32 f8;
    u8 padC[0x14 - 0xC];
    f32 f14;
    u8 pad18[4];
    s32 f1C;
    vu0_q f20;
};

typedef struct {
    s32 f0;
} Word;

extern Word D_0021E824;
extern s32 D_00222A98;
extern Moby *D_00247800[];

extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0046BDD0(Moby *);
extern void *func_0046D428(s32, s32, s32);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_0053CC88(Moby *);
extern s32 func_L00_005A7230(vu0_q *, f32, s32, Moby *, void *);
extern s32 func_L00_005E8130(Moby *);
extern void func_L01_004DA958(Moby *);
extern void func_L01_004DA9C8(Moby *);
extern void func_L01_004DAA50(Moby *);
extern void func_L01_004DAAE0(Moby *);

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->fBE ^ 1) & 1;

    if (fresh != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs an object that a vehicle lays down, by its state: it brightens up until something is near, rises into place,
 * waits, and fades out again. Another object shows its colour. */
void func_L01_004D9BD0(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 count, i;

    if (vars->f0 != 0 && vars->f0->f2B0->f67 == 8) {
        vars->f0->f330 = 0;
        vars->f0 = 0;
    }
    switch (moby->f20) {
    case 1:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
        }
        if (vars->f0 == 0) {
            func_00473A88(moby, 4, -1);
        } else {
            vars->f8 += 0.008333334f;
            if (vars->f8 > 1.0f) {
                vars->f8 = 1.0f;
                if (D_0021E824.f0 == 1) {
                    count = func_L00_005A7230(&vars->f0->f270, vars->f14 + 0.5f, 1, vars->f4, 0);
                } else {
                    count = func_L00_005A7230(&vars->f0->f270, vars->f14, 1, vars->f4, 0);
                }
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        if (func_0053CC88(D_00247800[i])) {
                            break;
                        }
                        if (D_00247800[i]->fBC == 0x2039 || D_00247800[i]->fBC == 0x205E ||
                            D_00247800[i]->fBC == 0x2722 || D_00247800[i]->fBC == 0x2737) {
                            break;
                        }
                        if (func_L00_005E8130(D_00247800[i]) && !func_0046D428(D_00247800[i]->fBC, 7, 0xC) &&
                            (D_00247800[i]->f24 == 0 ||
                             (D_00247800[i]->f24->f46 != 0 && D_00247800[i]->f24->f46 != 0x16))) {
                            break;
                        }
                    }
                    if (i == count) {
                        count = 0;
                    }
                }
                if (count != 0) {
                    vars->f0->f2D0 = 0xF0;
                } else {
                    func_00473A88(moby, 2, -1);
                }
            }
        }
        if (vars->f8 < 1.0f) {
            vars->f4->f60 = func_00453C68(vars->f4->f60, vars->f1C, vars->f8);
        } else {
            vars->f4->f60 = vars->f1C;
        }
        func_004493E8(&D_00222A98, func_L01_004DA958, moby);
        break;
    case 2:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
        }
        vars->f8 += 0.033333335f;
        if (vars->f8 > 1.0f) {
            moby->f10 = vars->f20;
            vars->f8 = 1.0f;
            func_00473A88(moby, 3, -1);
        } else {
            moby->f10 = vu0_sub_xyz(vars->f20, vu0_scale_xyz(moby->fE0, vu0_float_x(vars->f14 * 1.41f * (1.0f - vars->f8))));
        }
        vars->f4->f60 = vars->f1C;
        func_004493E8(&D_00222A98, func_L01_004DA9C8, moby);
        break;
    case 3:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
            if (vars->f0 != 0) {
                vars->f0->f2D0 = 1;
            }
        }
        vars->f8 += 0.033333335f;
        if (vars->f8 > 1.0f) {
            vars->f8 = 1.0f;
            func_00473A88(moby, 4, -1);
        }
        vars->f4->f60 = vars->f1C;
        func_004493E8(&D_00222A98, func_L01_004DAA50, moby);
        break;
    case 4:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
            if (vars->f0 != 0) {
                vars->f0->f330 = 0;
            } else if (moby->f68 == 1) {
                vars->f8 = 1.0f;
            }
            moby->f98 = 0;
        }
        vars->f8 += 0.008333334f;
        if (vars->f8 > 1.0f) {
            func_0046BDD0(moby);
        } else {
            vars->f4->f60 = func_00453C68(vars->f1C, vars->f4->f60, vars->f8);
            func_004493E8(&D_00222A98, func_L01_004DAAE0, moby);
        }
        break;
    }
}
