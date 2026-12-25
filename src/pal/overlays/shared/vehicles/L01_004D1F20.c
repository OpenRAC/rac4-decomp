/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Cls;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 f58;
    u8 pad59[0x7E - 0x59];
    s16 f7E;
    u8 pad80[0x200 - 0x80];
    s32 f200;
    u8 pad204[8];
    Moby *target;
    s32 f210;
    s32 f214;
    f32 f218;
    s32 f21C;
    u8 pad220[4];
    s32 f224;
    f32 f228;
    f32 f22C;
    f32 f230;
    s32 f234;
    s32 f238;
    s32 f23C;
    u8 pad240[4];
    s32 f244;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[3];
    Cls *f24;
    u8 pad28[0xC];
    u16 f34;
    u16 f36;
    u8 pad38[0x10];
    f32 f48;
    u8 pad4C[8];
    u8 f54;
    u8 f55;
    u8 pad56[0x11];
    u8 f67;
    u8 pad68[0xC];
    u16 f74;
    u8 pad76[0x22];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 fBE;
    u8 padBF[0x31];
    vu0_q fF0;
};

typedef struct {
    u8 pad0[0x28];
    s32 f28;
} Guber;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    s32 joint[4];
} Barrels;

typedef struct {
    s32 f0;
    s32 f4;
} Colors;

extern s32 D_0021EE54;
extern const s32 D_002204B0;
extern Barrels D_L01_002220F8;
extern Colors D_L01_003BDDC8[];

extern void func_0046D160(Moby *, s32, vu0_q *);
extern void func_004740D0(void *, s32, f32);
extern void func_00474148(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 func_004767E0(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void func_004E29B8(Moby *, s32);
extern Guber *func_005123A0(Moby *);
extern s32 anim_passed_frame_mp(void *, f32);
extern void func_L00_006ACEE0(Moby *, s32);
extern Moby *shot_1b1e_spawn(void *, vu0_q *, vu0_q *, s32, s32, f32, f32, void *, s32, s32, f32);
extern void func_L01_004D26C8(void *);
extern s32 func_L01_0066AFB8(void);
extern void func_L01_006B9310(void *, s32, s32);

/* Whether this is the first run of the current state. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->fBE ^ 1) & 1;

    if (first != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs the turret: idle, opening, aiming, firing at its target and dead. */
void func_L01_004D1F20(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 slot = vars->f21C;

    moby->f55 |= 0x10;
    if (moby->f20 != 0) {
        Guber *guber = func_005123A0(moby);

        vars->f21C = slot;
        if (guber != 0) {
            guber->f28 = slot;
        }
    }
    if ((moby->f36 & 0x8000) && slot != -2) {
        moby->f36 = (moby->f36 & 0x87FF) | (slot << 11);
    }
    switch (moby->f20) {
    case 0: {
        Timer *t;

        func_L01_006B9310(moby, -1, 1);
        if (D_0021EE54 == 1) {
            vars->f224 = func_L01_0066AFB8();
            if (vars->f224 >= 0) {
                func_L00_006ACEE0(moby, vars->f224);
            }
        }
        t = (Timer *)&vars->f200;
        vars->f200 = D_002204B0;
        t->f4 = 0;
        t->f8 = 0;
        vars->target = 0;
        vars->f210 = 0;
        vars->f214 = 0;
        vars->f22C = 0.0f;
        vars->f218 = 15.0f;
        vars->f230 = 1.0f;
        vars->f234 = 540;
        vars->f238 = 90;
        vars->f21C = -2;
        vars->f23C *= 1000;
        vars->f228 = ((f32 *)&moby->fF0)[2];
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (moby->fBC == 0x2557) {
            moby->f74 |= 3;
            moby->f36 = (moby->f36 & 0xD7FF) | 0xD000;
        }
        func_00474368(moby, 1, -1);
        func_004740D0(moby, 0, 0.0f);
        break;
    }
    case 1:
        vars->f7E = slot;
        if (enterState(moby)) {
            moby->f34 &= 0xEFFF;
            moby->f98 = 0;
            if (moby->f54 != 0) {
                if (moby->fBC == 0x2557) {
                    if (moby->f54 != 4) {
                        func_00474148(moby, 4, 5, 0.0f);
                    }
                    moby->f48 = 1.0f;
                } else {
                    if (moby->f54 != 1) {
                        func_00474148(moby, 1, 5, 0.0f);
                    }
                    moby->f48 = -1.0f;
                }
            }
        }
        if (moby->fBC == 0x2557) {
            func_004767E0(&((f32 *)&moby->fF0)[2], vars->f228, &vars->f22C, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        if (moby->f55 & 2) {
            func_004740D0(moby, 0, 0.0f);
            if (moby->fBC == 0x2557) {
                moby->fF0 = 0;
                ((f32 *)&moby->fF0)[2] = vars->f228;
            }
        }
        break;
    case 2:
        func_L01_004D26C8(moby);
        if (enterState(moby)) {
            moby->f34 |= 0x1000;
            moby->f98 = moby->f24->f10;
            if (moby->f54 != 1) {
                func_00474148(moby, 1, 5, 0.0f);
            }
            moby->f48 = 1.0f;
        }
        if (moby->f55 & 2) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        func_L01_004D26C8(moby);
        if (enterState(moby)) {
            moby->f34 |= 0x1000;
            moby->f98 = moby->f24->f10;
            if (moby->f54 != 2) {
                func_00474148(moby, 2, 1, 0.0f);
            }
            moby->f48 = 1.0f;
        }
        if (moby->f55 & 2) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        func_L01_004D26C8(moby);
        if (enterState(moby)) {
            moby->f34 |= 0x1000;
            moby->f98 = moby->f24->f10;
            if (moby->f54 != 3) {
                func_00474148(moby, 3, 2, 0.0f);
            }
            if (moby->fBC == 0x2557) {
                moby->f48 = 0.7f;
            } else {
                moby->f48 = 0.3f;
            }
        }
        if (vars->target != 0) {
            Barrels barrels = D_L01_002220F8;

            if (anim_passed_frame_mp(moby, moby->fBC == 0x2557 ? 4.0f : 1.0f) != 0) {
                vu0_q m[4];
                Point muzzle;
                Point velocity;

                func_0046D160(moby, barrels.joint[vars->f244], m);
                if (moby->fBC == 0x2557) {
                    if (++vars->f244 >= 4) {
                        vars->f244 = 0;
                    }
                }
                velocity.q = vu0_sub_xyz(vu0_add_z(vars->target->position, vu0_const_x(0x3F000000)), m[3]);
                velocity.q = vu0_resize_at(&velocity.q, 0.90000004f);
                muzzle.q = m[3];
                shot_1b1e_spawn(moby, &muzzle.q, &velocity.q, vars->f58, D_L01_003BDDC8[vars->f21C].f4, 0.15f,
                                  (f32)vars->f234 * 0.017453292f * 0.020000001f, vars->target, vars->f238,
                                  vars->f21C, vars->f230);
            }
        }
        if (moby->f55 & 2) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 6:
        if (enterState(moby)) {
            moby->f34 &= 0xEFFF;
            moby->f98 = 0;
        }
        if (moby->f67 != 0) {
            func_00474368(moby, 1, -1);
            func_004740D0(moby, 0, 0.0f);
        }
        if (!(moby->f34 & 1)) {
            moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
            moby->f98 = 0;
            func_004E29B8(moby, 1);
        }
        break;
    case 7:
        if (enterState(moby)) {
            moby->f34 &= 0xEFFF;
            moby->f98 = 0;
        }
        if (moby->f67 != 0) {
            func_00474368(moby, 1, -1);
            if (moby->f54 != 0) {
                func_00474148(moby, 0, 1, 0.0f);
            }
        }
        if (!(moby->f34 & 1)) {
            moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
            moby->f98 = 0;
            func_004E29B8(moby, 1);
        }
        break;
    }
    if (moby->f67 != 0) {
        vars->f50 = vars->f54;
        moby->f67 = 0;
    }
}
