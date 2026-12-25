/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Player Player;
typedef struct Limb {
    u8 f0;
    u8 f1;
    char _p2[0xE];
} Limb;
typedef struct Vars {
    f32 ring;
    f32 spin;
    s32 serving;
    Player *user;
    Limb f10;
    vu0_q f20;
    vu0_q f30;
    char _p40[0x14];
    s32 team;
    s32 recharge_time;
    s32 use_time;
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

extern Match *match_rules;
extern Colors team_colors;
extern vu0_q D_0023F920;
extern s32 *hero_count_ptr;
extern Clock online_session_state;
extern Player D_00347AA0[];
extern s32 D_00222518;

extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern s32 func_L00_00500CE8(Moby *);
extern void moby_delete(Moby *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_0046C718(Moby *, s32, Limb *);
extern void func_0046C7D0(Moby *, Limb *);
extern void func_L01_006B3D48(Moby *, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_0053F550(Player *);
extern s32 func_00526470(Player *);
extern s32 func_L41_003DCBD0(Player *);
extern s32 weapon_get_max_ammo(void *, s32);
extern void weapon_set_ammo(void *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_00496CB0(s32, s32);
extern s32 ammo_pad_event_pending(Moby *);
extern void func_L41_003DCCA8(Moby *, s32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void ammo_pad_draw(Moby *);
extern f32 math_approach(f32 *, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern void func_L01_005A0228(Moby *, s32 *, s32, s32, f32);
extern f32 angle_sub(f32, f32);

static __inline__ s32 time_since(s32 start) {
    return online_session_state.f218 - start;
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
     (p)->f25CC == 0x7F || (p)->f25CC == 0x94 || (p)->f25CC == 0x99 || func_0053F550(p))

/* Updates a pad that refills a player's weapons: it settles on the ground, serves the player who
   stands on it, then recharges. The recharge time is in milliseconds and team 10 means anyone
   may use it. */
void ammo_pad_update(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q sphere;
    s32 visible_flag;
    s32 i;
    s32 weapon;
    s32 since_use;
    Player *player;

    if (moby->f6A < 0x7FFD) {
        moby->f6A++;
    }
    sphere = moby->f10;
    sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
    if (func_0047BDC0(sphere, moby->f30, 0) == -1) {
        vars->serving = 0;
    }
    visible_flag = func_L00_00500CE8(moby);
    switch (moby->f20) {
    case 0: {
        f32 ground;
        Kind kind;

        if (match_rules->f9 == 0) {
            moby_delete(moby);
            return;
        }
        kind.f0 = 0xA;
        vars->team = 0xA;
        vars->user = 0;
        vars->f64 = team_colors.f50;
        vars->f68 = team_colors.f54;
        moby->f36 = (moby->f36 & 0xD7FF) | 0xD000;
        if (vars->recharge_time == 0) {
            vars->recharge_time = 30;
        }
        vars->recharge_time *= 1000;
        vars->use_time = 0;
        vars->serving = 0;
        moby->f64 = 0;
        moby->f65 = kind.f0;
        ground = collision_ground_height(moby->f10, 0, 0, 1.0f, 32.0f);
        if (lower(vec_z(moby->f10), ground)) {
            moby->f10 = vu0_set_z(moby->f10, vu0_float_x(ground));
        } else {
            vu0_q from, to;

            from = moby->f10;
            to = vu0_sub_xyz(moby->f10, vu0_scale_xyz(moby->fC0[2], vu0_const_x(0x40000000)));
            if (coll_test_line(&from, &to, 0x82, 0, 0)) {
                moby->f10 = D_0023F920;
            }
        }
        if (vars->f10.f1 == 0) {
            func_0046C718(moby, 0, &vars->f10);
        }
        moby->f74 |= 2;
        func_L01_006B3D48(moby, -1, 1);
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if (vars->user != 0) {
            if (vars->user->f2EC != moby) {
                vars->user = 0;
            }
        } else {
            since_use = time_since(vars->use_time);
            for (i = 0, player = &D_00347AA0[0]; i < *hero_count_ptr; i++, player = &D_00347AA0[i]) {
                if (player != 0 && player->f2EC == moby && player->f2FE == 0 && visible_flag && !CANNOT_ACT(player) &&
                    !is_riding(player) && func_00526470(player) && !func_L41_003DCBD0(player) &&
                    (vars->team == 0xA || player->f2F14 == vars->team) && vars->recharge_time < since_use) {
                    if (vars->serving == 0) {
                        vars->serving = 1;
                        vars->use_time = online_session_state.f218;
                        for (weapon = 1; weapon < 20; weapon++) {
                            weapon_set_ammo(player->f26E4, weapon, weapon_get_max_ammo(player->f26E4, weapon));
                        }
                        vars->user = player;
                        sound_play_moby(0, 0, moby);
                        moby_set_state(moby, 2, -1);
                        func_00496CB0(player->f2FEA, 0x2332);
                        if (!ammo_pad_event_pending(moby)) {
                            func_L41_003DCCA8(moby, player->f0);
                        }
                        break;
                    }
                } else {
                    vars->serving = 0;
                }
            }
        }
        break;
    case 2:
        if (first_time(moby)) {
            vars->ring = 0.0f;
        }
        if (vars->ring < 0.85f) {
            callback_list_append(&D_00222518, ammo_pad_draw, moby);
            math_approach(&vars->ring, 0.85f, 0.033333335f);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->f31 != 0) {
        f32 charge_fraction;
        s32 since_use_draw;
        s32 color;

        if (vars->f10.f1 == 0) {
            func_0046C718(moby, 0, &vars->f10);
        }
        charge_fraction = 1.0f;
        since_use_draw = time_since(vars->use_time);
        if (vars->use_time != 0) {
            if (vars->recharge_time < since_use_draw) {
                charge_fraction = since_use_draw - vars->recharge_time;
                if (charge_fraction > 1000.0f) {
                    charge_fraction = 1000.0f;
                }
                charge_fraction /= 1000.0f;
            } else {
                f32 left = since_use_draw;
                if (left > 1000.0f) {
                    left = 1000.0f;
                }
                charge_fraction -= left / 1000.0f;
            }
        }
        color = color_mix(vars->f68, vars->f64, charge_fraction);
        func_L01_005A0228(moby, &vars->f60, color, vars->f68, 0.104719765f);
        if (visible_flag) {
            f32 lit = 0.0f;

            s32 since = time_since(vars->use_time);

            if (vars->use_time == 0 || vars->recharge_time < since) {
                lit = 1.0f;
            }
            vars->f30 = vu0_set_x(vars->f30, vu0_float_x(lit));
        } else {
            vars->f30 = vu0_set_x(vars->f30, vu0_const_x(0));
        }
        vars->f20 = vu0_axis_quat_of(2, vars->spin);
        moby->f34 &= ~0x40;
    } else {
        if (vars->f10.f1 != 0) {
            func_0046C7D0(moby, &vars->f10);
        }
        moby->f34 |= 0x40;
    }
    vars->spin = angle_sub(vars->spin, 0.058177646f);
}
