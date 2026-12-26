/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Player Player;
typedef struct Limb {
    u8 f0;
    u8 f1;
    char _p2[0xE];
} Limb;
typedef struct AmmoPadVars {
    f32 ring;
    f32 spin;
    s32 serving;
    Player *user;
    Limb f10;
    vu0_q rotation;
    vu0_q f30;
    char _p40[0x14];
    s32 team;
    s32 recharge_time;
    s32 use_time;
    s32 pulse_color;
    s32 ready_color;
    s32 empty_color;
} AmmoPadVars;
struct Moby {
    char _p0[0x10];
    vu0_q position;
    u8 state;
    char _p21[0xF];
    u8 f30;
    u8 f31;
    char _p32[2];
    u16 mode_flags;
    u16 f36;
    char _p38[0x2C];
    u8 f64;
    u8 f65;
    char _p66[4];
    u16 state_frames;
    char _p6C[8];
    u16 f74;
    char _p76[0x36];
    AmmoPadVars *pvars;
    char _pB0[0xE];
    u8 fBE;
    char _pBF[1];
    vu0_q basis[3];
};
typedef struct Camera {
    char _p0[0x27B];
    u8 riding_vehicle;
} Camera;
struct Player {
    s32 id;
    char _p4[0x2E8];
    Moby *f2EC;
    char _p2F0[0xE];
    s16 airborne_frames;
    char _p300[0x22CC];
    s32 state;
    char _p25D0[0x114];
    void *inventory;
    char _p26E8[0x738];
    f32 health;
    char _p2E24[0xD8];
    Camera *view_camera;
    char _p2F00[0x14];
    s32 team;
    char _p2F18[0xD2];
    u8 net_slot;
    char _p2FEB[0x205];
};
typedef struct Flag {
    u8 f0;
} Flag;
typedef struct {
    u16 f0;
} Kind;

typedef struct MatchRules {
    char _p0[9];
    u8 f9;
} MatchRules;
typedef struct OnlineSessionState {
    char _p0[0x218];
    s32 time;
} OnlineSessionState;
typedef struct TeamColors {
    char _p0[0x50];
    s32 f50;
    s32 f54;
} TeamColors;

extern MatchRules *match_rules;
extern TeamColors team_colors;
extern vu0_q coll_hit_point;
extern s32 *hero_count_ptr;
extern OnlineSessionState online_session_state_pal;
extern Player local_heroes[];
extern s32 D_00222618;

extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 ammo_pad_is_usable(Moby *);
extern void moby_delete_pal(Moby *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern void moby_add_joint_modifier(Moby *, s32, Limb *);
extern void moby_remove_joint_modifier_pal(Moby *, Limb *);
extern void moby_make_guber(Moby *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 hero_net_is_responsive(Player *);
extern s32 ammo_pad_hero_ammo_is_full(Player *);
extern s32 weapon_get_max_ammo_pal(void *, s32);
extern void weapon_set_ammo_pal(void *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void hud_popup_show_text_id(s32, s32);
extern s32 ammo_pad_event_pending(Moby *);
extern void ammo_pad_send_use_event(Moby *, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void ammo_pad_draw(Moby *);
extern f32 math_approach(f32 *, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void pad_store_pulse_color(Moby *, s32 *, s32, s32, f32);
extern f32 angle_sub_pal(f32, f32);

static __inline__ s32 time_since(s32 start) {
    return online_session_state_pal.time - start;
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
    if (player->view_camera != 0 && player->view_camera->riding_vehicle != 0) {
        on.f0 = player->state == 0x31;
    }
    return on.f0;
}

/* Whether the player is dead or in a state in which he cannot act. */
#define CANNOT_ACT(p)                                                                             \
    ((p)->health <= 0.0f || (p)->state == 0x39 || (p)->state == 0x68 || (p)->state == 0x6A ||      \
     (p)->state == 0x76 || (p)->state == 0x7A || (p)->state == 0x7B || (p)->state == 0x7E ||      \
     (p)->state == 0x7F || (p)->state == 0x94 || (p)->state == 0x99 || func_00540958(p))

/* Updates a pad that refills a player's weapons: it settles on the ground, serves the player who
   stands on it, then recharges. The recharge time is in milliseconds and team 10 means anyone
   may use it. */
void ammo_pad_update(Moby *moby) {
    AmmoPadVars *vars = moby->pvars;
    vu0_q sphere;
    s32 visible_flag;
    s32 i;
    s32 weapon;
    s32 since_use;
    Player *player;

    if (moby->state_frames < 0x7FFD) {
        moby->state_frames++;
    }
    sphere = moby->position;
    sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
    if (camera_test_sphere(sphere, moby->f30, 0) == -1) {
        vars->serving = 0;
    }
    visible_flag = ammo_pad_is_usable(moby);
    switch (moby->state) {
    case 0: {
        f32 ground;
        Kind kind;

        if (match_rules->f9 == 0) {
            moby_delete_pal(moby);
            return;
        }
        kind.f0 = 0xA;
        vars->team = 0xA;
        vars->user = 0;
        vars->ready_color = team_colors.f50;
        vars->empty_color = team_colors.f54;
        moby->f36 = (moby->f36 & 0xD7FF) | 0xD000;
        if (vars->recharge_time == 0) {
            vars->recharge_time = 30;
        }
        vars->recharge_time *= 1000;
        vars->use_time = 0;
        vars->serving = 0;
        moby->f64 = 0;
        moby->f65 = kind.f0;
        ground = collision_ground_height(moby->position, 0, 0, 1.0f, 32.0f);
        if (lower(vec_z(moby->position), ground)) {
            moby->position = vu0_set_z(moby->position, vu0_float_x(ground));
        } else {
            vu0_q from, to;

            from = moby->position;
            to = vu0_sub_xyz(moby->position, vu0_scale_xyz(moby->basis[2], vu0_const_x(0x40000000)));
            if (coll_test_line(&from, &to, 0x82, 0, 0)) {
                moby->position = coll_hit_point;
            }
        }
        if (vars->f10.f1 == 0) {
            moby_add_joint_modifier(moby, 0, &vars->f10);
        }
        moby->f74 |= 2;
        moby_make_guber(moby, -1, 1);
        func_00474368(moby, 1, -1);
        break;
    }
    case 1:
        if (vars->user != 0) {
            if (vars->user->f2EC != moby) {
                vars->user = 0;
            }
        } else {
            since_use = time_since(vars->use_time);
            for (i = 0, player = &local_heroes[0]; i < *hero_count_ptr; i++, player = &local_heroes[i]) {
                if (player != 0 && player->f2EC == moby && player->airborne_frames == 0 && visible_flag && !CANNOT_ACT(player) &&
                    !is_riding(player) && hero_net_is_responsive(player) && !ammo_pad_hero_ammo_is_full(player) &&
                    (vars->team == 0xA || player->team == vars->team) && vars->recharge_time < since_use) {
                    if (vars->serving == 0) {
                        vars->serving = 1;
                        vars->use_time = online_session_state_pal.time;
                        for (weapon = 1; weapon < 20; weapon++) {
                            weapon_set_ammo_pal(player->inventory, weapon, weapon_get_max_ammo_pal(player->inventory, weapon));
                        }
                        vars->user = player;
                        sound_play_moby_pal(0, 0, moby);
                        func_00474368(moby, 2, -1);
                        hud_popup_show_text_id(player->net_slot, 0x2332);
                        if (!ammo_pad_event_pending(moby)) {
                            ammo_pad_send_use_event(moby, player->id);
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
            callback_list_append_pal(&D_00222618, ammo_pad_draw, moby);
            math_approach(&vars->ring, 0.85f, 0.040000003f);
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    if (moby->f31 != 0) {
        f32 charge_fraction;
        s32 since_use_draw;
        s32 color;

        if (vars->f10.f1 == 0) {
            moby_add_joint_modifier(moby, 0, &vars->f10);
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
        color = color_mix_pal(vars->empty_color, vars->ready_color, charge_fraction);
        pad_store_pulse_color(moby, &vars->pulse_color, color, vars->empty_color, 0.12566371f);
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
        vars->rotation = vu0_axis_quat_of(2, vars->spin);
        moby->mode_flags &= ~0x40;
    } else {
        if (vars->f10.f1 != 0) {
            moby_remove_joint_modifier_pal(moby, &vars->f10);
        }
        moby->mode_flags |= 0x40;
    }
    vars->spin = angle_sub_pal(vars->spin, 0.06981318f);
}
