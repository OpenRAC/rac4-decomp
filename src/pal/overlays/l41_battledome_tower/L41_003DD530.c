/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct Moby Moby;
typedef struct Player Player;
typedef struct Limb {
    u8 f0;
    u8 f1;
    char _p2[0xE];
} Limb;
typedef struct Vars {
    f32 f0;
    f32 f4;
    s32 f8;
    Player *fC;
    Limb f10;
    vu0_q f20;
    vu0_q f30;
    char _p40[0x14];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q f10;
    u8 f20;
    char _p21[0xF];
    u8 f30;
    u8 f31;
    char _p32[2];
    u16 f34;
    u16 f36;
    char _p38[0x2C];
    u8 f64;
    u8 f65;
    char _p66[4];
    u16 f6A;
    char _p6C[8];
    u16 f74;
    char _p76[0x36];
    Vars *fAC;
    char _pB0[0xE];
    u8 fBE;
    char _pBF[1];
    vu0_q fC0[3];
};
typedef struct Camera {
    char _p0[0x27B];
    u8 f27B;
} Camera;
struct Player {
    s32 f0;
    char _p4[0x2E8];
    Moby *f2EC;
    char _p2F0[0xE];
    s16 f2FE;
    char _p300[0x22CC];
    s32 f25CC;
    char _p25D0[0x114];
    void *f26E4;
    char _p26E8[0x738];
    f32 f2E20;
    char _p2E24[0xD8];
    Camera *f2EFC;
    char _p2F00[0x14];
    s32 f2F14;
    char _p2F18[0xD2];
    u8 f2FEA;
    char _p2FEB[0x205];
};
typedef struct Flag {
    u8 f0;
} Flag;
typedef struct {
    u16 f0;
} Kind;

typedef struct Match {
    char _p0[9];
    u8 f9;
} Match;
typedef struct Clock {
    char _p0[0x218];
    s32 f218;
} Clock;
typedef struct Colors {
    char _p0[0x50];
    s32 f50;
    s32 f54;
} Colors;

extern Match *D_0021E078;
extern Colors D_003982C8;
extern vu0_q D_0023FA20;
extern s32 *D_0021DE2C;
extern Clock D_001721E0;
extern Player D_00347AA0[];
extern s32 D_00222618;

extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern s32 func_L00_005011E8(Moby *);
extern void func_0046C6B0(Moby *);
extern f32 func_004748C0(vu0_q, s32, s32, f32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_0046CFF8(Moby *, s32, Limb *);
extern void func_0046D0B0(Moby *, Limb *);
extern void func_L01_006B9310(Moby *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_00540958(Player *);
extern s32 func_00527668(Player *);
extern s32 func_L41_003DD368(Player *);
extern s32 func_00549398(void *, s32);
extern void func_00549330(void *, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_00497908__pal(s32, s32);
extern s32 func_L41_003DD418(Moby *);
extern void func_L41_003DD440(Moby *, s32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_L41_003DDCA0(Moby *);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_L01_005A45A0(Moby *, s32 *, s32, s32, f32);
extern f32 func_00454370(f32, f32);

static __inline__ s32 time_since(s32 start) {
    return D_001721E0.f218 - start;
}

static __inline__ s32 first_time(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 lower(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static __inline__ s32 is_riding(Player *player) {
    Flag on;

    on.f0 = 0;
    if (player->f2EFC != 0 && player->f2EFC->f27B != 0) {
        on.f0 = player->f25CC == 0x31;
    }
    return on.f0;
}

/* Whether the player is dead or in a state in which he cannot act. */
#define CANNOT_ACT(p)                                                                             \
    ((p)->f2E20 <= 0.0f || (p)->f25CC == 0x39 || (p)->f25CC == 0x68 || (p)->f25CC == 0x6A ||      \
     (p)->f25CC == 0x76 || (p)->f25CC == 0x7A || (p)->f25CC == 0x7B || (p)->f25CC == 0x7E ||      \
     (p)->f25CC == 0x7F || (p)->f25CC == 0x94 || (p)->f25CC == 0x99 || func_00540958(p))

/* Updates a pad that refills a player's weapons: it settles on the ground, serves the player who stands on it, then recharges. */
void func_L41_003DD530(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q sphere;
    s32 enabled;
    s32 i;
    s32 weapon;
    s32 elapsed;
    Player *player;

    if (moby->f6A < 0x7FFD) {
        moby->f6A++;
    }
    sphere = moby->f10;
    sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
    if (func_0047C6F8(sphere, moby->f30, 0) == -1) {
        vars->f8 = 0;
    }
    enabled = func_L00_005011E8(moby);
    switch (moby->f20) {
    case 0: {
        f32 ground;
        Kind kind;

        if (D_0021E078->f9 == 0) {
            func_0046C6B0(moby);
            return;
        }
        kind.f0 = 0xA;
        vars->f54 = 0xA;
        vars->fC = 0;
        vars->f64 = D_003982C8.f50;
        vars->f68 = D_003982C8.f54;
        moby->f36 = (moby->f36 & 0xD7FF) | 0xD000;
        if (vars->f58 == 0) {
            vars->f58 = 30;
        }
        vars->f58 *= 1000;
        vars->f5C = 0;
        vars->f8 = 0;
        moby->f64 = 0;
        moby->f65 = kind.f0;
        ground = func_004748C0(moby->f10, 0, 0, 1.0f, 32.0f);
        if (lower(vec_z(moby->f10), ground)) {
            moby->f10 = vu0_set_z(moby->f10, vu0_float_x(ground));
        } else {
            vu0_q from, to;

            from = moby->f10;
            to = vu0_sub_xyz(moby->f10, vu0_scale_xyz(moby->fC0[2], vu0_const_x(0x40000000)));
            if (func_004416B0(&from, &to, 0x82, 0, 0)) {
                moby->f10 = D_0023FA20;
            }
        }
        if (vars->f10.f1 == 0) {
            func_0046CFF8(moby, 0, &vars->f10);
        }
        moby->f74 |= 2;
        func_L01_006B9310(moby, -1, 1);
        func_00474368(moby, 1, -1);
        break;
    }
    case 1:
        if (vars->fC != 0) {
            if (vars->fC->f2EC != moby) {
                vars->fC = 0;
            }
        } else {
            elapsed = time_since(vars->f5C);
            for (i = 0, player = &D_00347AA0[0]; i < *D_0021DE2C; i++, player = &D_00347AA0[i]) {
                if (player != 0 && player->f2EC == moby && player->f2FE == 0 && enabled && !CANNOT_ACT(player) &&
                    !is_riding(player) && func_00527668(player) && !func_L41_003DD368(player) &&
                    (vars->f54 == 0xA || player->f2F14 == vars->f54) && vars->f58 < elapsed) {
                    if (vars->f8 == 0) {
                        vars->f8 = 1;
                        vars->f5C = D_001721E0.f218;
                        for (weapon = 1; weapon < 20; weapon++) {
                            func_00549330(player->f26E4, weapon, func_00549398(player->f26E4, weapon));
                        }
                        vars->fC = player;
                        func_004E2EF0(0, 0, moby);
                        func_00474368(moby, 2, -1);
                        func_00497908__pal(player->f2FEA, 0x2332);
                        if (!func_L41_003DD418(moby)) {
                            func_L41_003DD440(moby, player->f0);
                        }
                        break;
                    }
                } else {
                    vars->f8 = 0;
                }
            }
        }
        break;
    case 2:
        if (first_time(moby)) {
            vars->f0 = 0.0f;
        }
        if (vars->f0 < 0.85f) {
            func_00449A28(&D_00222618, func_L41_003DDCA0, moby);
            func_00476080(&vars->f0, 0.85f, 0.040000003f);
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    if (moby->f31 != 0) {
        f32 charge;
        s32 passed;
        s32 color;

        if (vars->f10.f1 == 0) {
            func_0046CFF8(moby, 0, &vars->f10);
        }
        charge = 1.0f;
        passed = time_since(vars->f5C);
        if (vars->f5C != 0) {
            if (vars->f58 < passed) {
                charge = passed - vars->f58;
                if (charge > 1000.0f) {
                    charge = 1000.0f;
                }
                charge /= 1000.0f;
            } else {
                f32 left = passed;
                if (left > 1000.0f) {
                    left = 1000.0f;
                }
                charge -= left / 1000.0f;
            }
        }
        color = func_00454480(vars->f68, vars->f64, charge);
        func_L01_005A45A0(moby, &vars->f60, color, vars->f68, 0.12566371f);
        if (enabled) {
            f32 lit = 0.0f;

            s32 since = time_since(vars->f5C);

            if (vars->f5C == 0 || vars->f58 < since) {
                lit = 1.0f;
            }
            vars->f30 = vu0_set_x(vars->f30, vu0_float_x(lit));
        } else {
            vars->f30 = vu0_set_x(vars->f30, vu0_const_x(0));
        }
        vars->f20 = vu0_axis_quat_of(2, vars->f4);
        moby->f34 &= ~0x40;
    } else {
        if (vars->f10.f1 != 0) {
            func_0046D0B0(moby, &vars->f10);
        }
        moby->f34 |= 0x40;
    }
    vars->f4 = func_00454370(vars->f4, 0.06981318f);
}
