/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x10];
    f32 scale;
} Class;

typedef struct {
    u8 pad000[0x50];
    vu0_q aim_point;
    Moby *enemy;
    u8 pad064[0x11C];
    s32 encounter;
    u8 pad184[0x104];
    s32 f288;
    s32 charge_frames;
    s32 f290;
    u8 pad294[0xC];
    s32 beam;
    f32 spin;
    s32 f2A8;
    s32 f2AC;
    s32 f2B0;
    s32 fire_timer_frames;
    f32 yaw;
    f32 turn_speed;
    Moby *shield;
    s16 f2C4;
    s16 f2C6;
    f32 fire_yaw;
    f32 f2CC;
    u8 pad2D0[4];
    s32 f2D4;
    u8 pad2D8[0x18];
    vu0_q target;
    u8 pad300[0x10];
    vu0_q aim;
    vu0_q hit;
    u8 pad330[0x70];
    f32 pitch;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[9];
    u8 f31;
    s16 f32_;
    u16 mode_flags;
    u8 pad36[0x1E];
    u8 anim;
    u8 animFlags;
    u8 pad56[0x11];
    u8 mode;
    u8 pad68[8];
    f32 scale;
    u8 pad74[0x24];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 flags;
    u8 padBF[0x39];
    f32 yaw;
};

typedef struct {
    u8 pad00[0x672];
    u8 slot;
    u8 pad673[6];
    u8 f679;
    u8 pad67A[0xE];
    u8 f688;
    u8 pad689[0x4B];
    s32 text;
} BotVars;

typedef struct {
    u8 pad00[0xAC];
    BotVars *vars;
} Bot;

typedef struct {
    u32 taken : 1;
    u32 rest : 31;
} Place;

typedef struct {
    u8 pad00[0x18];
    s32 f18;
    u8 pad1C[0x34];
    s32 f50;
    u8 pad54[0x17C];
    Bot *members[4];
    s32 places[4];
} Squad;

typedef struct {
    u8 pad00[0xA0];
    vu0_q pos;
    vu0_q turn;
} Hero;

extern u16 shield_turret_hint_record[];
extern s32 game_frame_count;
extern s32 D_00221388[2];
extern s16 D_0024AE4C[];
extern Hero *hero_pointers_pal[];

extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern void message_request_once_pal(s32, s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_angle_pal(void);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 angle_approach_accel_pal(f32 *, f32, f32 *, f32, f32, f32, s32);
extern Squad *squad_get_pal(void);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern s32 gun_turret_init(Moby *);
extern void gun_turret_reactivate(Moby *);
extern void gun_turret_explode(Moby *);
extern s32 gun_turret_take_damage(Moby *);
extern void func_L01_00488B18(Moby *, s32);
extern void gun_turret_post_update(Moby *);
extern void approach_point_update(Moby *);
extern void turret_beam_charge(Moby *, f32);
extern s32 encounter_request_reinforcement(s32, Moby *, s32);
extern s32 encounter_refund_reinforcement(Moby *);
extern void moby_set_phase(Moby *, s32);
extern s32 line_sound_create_empty_pal(void);
extern s32 line_sound_set_radius(s32, f32);
extern s32 line_sound_set_ends(s32, vu0_q *, vu0_q *);
extern s32 line_sound_set_source(s32, s32, Moby *, s32);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);

/* A number of 60 Hz frames as 50 Hz frames. */
static inline s32 to_frames(s32 count) {
    return (count * 5 + 2) / 6;
}

/* Whether the state has just been entered; marks it as seen. */
static inline s32 enter_state(Moby *moby) {
    s32 first = (moby->flags ^ 1) & 1;

    if (first != 0) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Whether the mode has just been entered; marks it as seen. */
static inline s32 enter_mode(Moby *moby) {
    if (!(moby->flags & 0x20)) {
        moby->flags |= 0x20;
        return 1;
    }
    return 0;
}

typedef struct {
    u8 on;
} Flag;

/* Whether a place in the squad is not taken by a player. */
static inline s32 is_free(Squad *squad, s32 slot) {
    Flag free;

    free.on = (squad->places[slot] & 1) == 0;
    return free.on;
}

/* Sets the number of a text. */
static inline void set_text(s32 *text, s32 id) {
    *text = id;
}

/* Turns an angle towards another one. */
static inline void turn_to(f32 *angle, f32 yaw, f32 *speed) {
    angle_approach_accel_pal(angle, yaw, speed, 0.010053097f, 0.0050265486f, 0.18849558f, 0);
}

/* The angle of one point seen from another on the ground. */
static inline f32 yaw_to(vu0_q to, vu0_q from) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Turns a moby to a point. */
static inline void face(Moby *moby, Vars *vars, vu0_q point) {
    f32 *angle = &moby->yaw;

    turn_to(angle, yaw_to(point, moby->pos), &vars->turn_speed);
}

/* Turns the turret to its target; whether it points at it and nothing is in the way. */
static inline u8 aim(Moby *moby, Vars *vars) {
    Flag aimed;

    aimed.on = 0;
    face(moby, vars, vars->target);
    if (moby->mode == 2 && angle_distance(moby->yaw, yaw_to(vars->target, moby->pos)) < 0.05235988f) {
        aimed.on = encounter_request_reinforcement(vars->encounter, moby, 0) != 0;
    }
    return aimed.on;
}

/* The distance between two points on the ground. */
static inline f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

/* The length of a vector. */
static inline f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Raises the barrel to a point at a distance and a height. */
static inline void raise_to(Vars *vars, f32 distance, f32 height) {
    f32 pitch = math_atan2_pal(distance, height);

    if (vars->f2C6 == 0) {
        pitch = -pitch;
    }
    vars->pitch = pitch;
}

/* Where the barrel of the turret is. */
static inline vu0_q barrel_of(Moby *moby) {
    return vu0_add_z(moby->pos, vu0_const_x(0x3F4CCCCD));
}

/* Follows the enemy with the target. */
static inline void track(Moby *moby, Vars *vars) {
    if (vars->enemy != 0) {
        f32 step = difficulty_scale_value(1.3400002f);

        vars->target = vars->aim_point = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), step, 0.0f);
    }
}

/* Starts an animation that goes on unless it is the one that plays. */
static inline void loop_anim(Moby *moby, s32 anim) {
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, 0, 0.0f);
        moby->animFlags &= 0xEF;
        moby->mode_flags |= 0x1000;
    }
}

/* Starts an animation that ends unless it is the one that plays. */
static inline void play_anim(Moby *moby, s32 anim) {
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, 0, 0.0f);
        moby->animFlags |= 0x10;
        moby->mode_flags &= 0xEFFF;
    }
}

/* Whether a hero is inside the turret. */
static inline u8 is_inside(Moby *moby, Hero *hero) {
    Flag result;

    result.on = length(vu0_sub_xyz(vu0_add_z(moby->pos, vu0_float_x(moby->scale / moby->class_->scale * 0.5f)), hero->pos)) <
                moby->scale / moby->class_->scale;
    return result.on;
}

/* Sets x, y and z of a point. */
static inline void set_ground(vu0_q *point, vu0_q to) {
    *point = vu0_set_xyz(*point, to);
}

/* Updates a turret: grows its shield, watches for enemies, turns to them, charges and fires its beam. The spot that a hero
 * is pushed to is read before it is set, as on the disc: only its w is left. */
void shield_beam_turret_update(Moby *moby) {
    Vars *vars = moby->vars;
    s32 active;

    if (gun_turret_init(moby)) {
        return;
    }
    if (gun_turret_take_damage(moby)) {
        return;
    }
    active = 1;
    if (moby->f31 != 0 && shield_turret_hint_record[0] == 0) {
        if (effect_sphere_is_visible(D_00221388, &moby->pos, (f32)moby->f32_, 1.0f) == 1) {
            vars->f2D4++;
            if (vars->f2D4 >= 100 && D_0024AE4C[0] == 0) {
                s32 i;

                for (i = 0; i < 4; i++) {
                    Bot *bot = squad_get_pal()->members[i];

                    if (bot != 0) {
                        BotVars *own = bot->vars;
                        Squad *squad = squad_get_pal();

                        if (is_free(squad, own->slot) && own->f679 == 1 && own->f688 == 0) {
                            squad->f18 = game_frame_count;
                            set_text(&own->text, 0x27AC);
                            squad->f50 = game_frame_count;
                            message_request_once_pal(0x27AC, 0x14B, 2);
                            break;
                        }
                    }
                }
            }
            vars->f2D4++;
        } else {
            vars->f2D4 = 0;
        }
    }
    switch (moby->state) {
    case 1:
    case 8:
        if (enter_state(moby)) {
            vars->f2B0 = rand_int_pal(12, 50);
        }
        if (moby->mode != 0 && moby->mode != 6) {
            moby_set_phase(moby, 6);
        }
        if (vars->f2C4 != 0 && timer_tick_pal(&vars->f2B0) && moby->mode == 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            vars->f2B0 = rand_int_pal(12, 50);
            vars->f2AC = rand_int_pal(250, 500);
            vars->f2A8 = rand_int_pal(50, 100);
            vars->yaw = moby->yaw;
        }
        if (moby->mode == 0) {
            moby_set_phase(moby, 1);
        }
        if (moby->mode == 2) {
            turn_to(&moby->yaw, vars->yaw, &vars->turn_speed);
            if (timer_tick_pal(&vars->f2A8)) {
                vars->f2A8 = rand_int_pal(50, 100);
                vars->yaw = rand_angle_pal();
            }
            if (timer_tick_pal(&vars->f2AC)) {
                func_00474368(moby, 1, -1);
            }
            if (timer_tick_pal(&vars->f2B0) && vars->f2C4 != 0) {
                func_00474368(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (enter_state(moby)) {
            vars->f2AC = rand_int_pal(250, 500);
        }
        active = 0;
        if (moby->mode == 0) {
            moby_set_phase(moby, 1);
        }
        if (vars->f2C4 == 0) {
            if (timer_tick_pal(&vars->f2AC) && moby->mode == 2) {
                func_00474368(moby, 2, -1);
                break;
            }
        } else {
            vars->f2AC = rand_int_pal(4, 12);
        }
        if (moby->mode == 2) {
            if (aim(moby, vars)) {
                moby_set_phase(moby, 3);
            }
        } else if (moby->mode == 3 || moby->mode == 4 || moby->mode == 5) {
            face(moby, vars, vars->aim);
        }
        break;
    case 5:
        if (enter_state(moby)) {
            gun_turret_reactivate(moby);
            func_00474368(moby, 5, -1);
            enter_state(moby);
            if (vars->shield != 0) {
                moby->scale = moby->class_->scale * 0.0f;
            }
        }
        if (vars->shield != 0) {
            moby->scale = moby->class_->scale * (moby->scale / moby->class_->scale) + 0.01f;
            if (vars->shield->class_ == 0 || vars->shield->class_->scale == 0.0f) {
                func_00474368(moby, 4, -1);
            } else {
                if (moby->scale / moby->class_->scale >= vars->shield->scale / vars->shield->class_->scale) {
                    moby->scale = moby->class_->scale * (vars->shield->scale / vars->shield->class_->scale);
                    func_00474368(moby, 1, -1);
                }
            }
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    case 4:
        if (enter_state(moby)) {
            gun_turret_explode(moby);
        }
        break;
    case 6:
    case 7:
    case 9:
        break;
    }
    if (moby->state != 4 && moby->state < 7) {
        switch (moby->mode) {
        case 0:
            if (moby->anim != 0) {
                moby_set_anim(moby, 0, 0, 0.0f);
                moby->animFlags &= 0xEF;
                moby->mode_flags &= 0xEFFF;
            }
            moby->collision = 0;
            break;
        case 1:
            play_anim(moby, 1);
            moby->collision = 0;
            if (moby->animFlags & 2) {
                Hero *hero;
                s32 i;

                for (i = 0, hero = hero_pointers_pal[0]; i < 10; hero = hero_pointers_pal[++i]) {
                    if (hero != 0 && is_inside(moby, hero)) {
                        vu0_q spot;
                        f32 pair[2];
                        s32 vf15;
                        f32 reach = moby->scale / moby->class_->scale;

                        vu0_sin_cos(rand_angle_pal(), pair, vf15);
                        set_ground(&spot, vu0_pack(vu0_pair_floats(pair[1] * reach, pair[0] * reach), vu0_pair_const(0, 0)));
                        spot = vu0_add_xyz(spot, hero->pos);
                        hero_teleport(hero, &spot, &hero->turn, -1, 1, 1, 0, 1);
                    }
                }
                moby_set_phase(moby, 2);
            }
            break;
        case 2:
            loop_anim(moby, 2);
            if (moby->state == 3) {
                vu0_q from = barrel_of(moby);

                raise_to(vars, distance_xy(from, vars->target), vu0_lane_z(vars->target) - vec_z(from));
            }
            moby->collision = moby->class_->collision;
            break;
        case 3:
            track(moby, vars);
            if (enter_mode(moby)) {
                approach_point_update(moby);
                sound_play_moby_pal(10, 4, moby);
            }
            loop_anim(moby, 5);
            vars->aim = vars->target;
            moby->collision = moby->class_->collision;
            turret_beam_charge(moby, 1.0f - (f32)vars->fire_timer_frames / (f32)to_frames(vars->charge_frames));
            {
                vu0_q from = barrel_of(moby);

                raise_to(vars, distance_xy(from, vars->aim), vu0_lane_z(vars->aim) - vec_z(from));
            }
            if (timer_tick_pal(&vars->fire_timer_frames)) {
                moby_set_phase(moby, 4);
            }
            break;
        case 4:
            track(moby, vars);
            if (enter_mode(moby)) {
                sound_stop_by_index(10, moby);
                vars->f2CC = 0.0f;
                vars->fire_timer_frames = to_frames(vars->f290);
                vars->beam = line_sound_create_empty_pal();
                line_sound_set_source(vars->beam, 7, moby, -1);
                line_sound_set_radius(vars->beam, 35.0f);
                line_sound_set_ends(vars->beam, &moby->pos, &moby->pos);
                sound_play_moby_pal(9, 0, moby);
            }
            loop_anim(moby, 6);
            moby->collision = moby->class_->collision;
            turret_beam_charge(moby, 1.0f);
            {
                vu0_q from = barrel_of(moby);

                raise_to(vars, distance_xy(from, vars->aim), vu0_lane_z(vars->aim) - vec_z(from));
            }
            if (timer_tick_pal(&vars->fire_timer_frames)) {
                moby_set_phase(moby, 5);
            }
            break;
        case 5:
            if (enter_mode(moby)) {
                vars->fire_timer_frames = to_frames(vars->f288);
                encounter_refund_reinforcement(moby);
            }
            loop_anim(moby, 2);
            raise_to(vars, distance_xy(moby->pos, vars->hit), vu0_lane_z(vars->hit) - vu0_lane_z(moby->pos));
            moby->collision = moby->class_->collision;
            if (timer_tick_pal(&vars->fire_timer_frames)) {
                moby_set_phase(moby, 2);
            }
            break;
        case 6:
            turn_to(&moby->yaw, vars->fire_yaw, &vars->turn_speed);
            if (angle_distance(moby->yaw, vars->fire_yaw) < 0.05235988f) {
                play_anim(moby, 4);
                moby->collision = 0;
                if (moby->animFlags & 2) {
                    moby_set_phase(moby, 0);
                }
            }
            break;
        case 7:
            if (enter_mode(moby)) {
                vars->spin = 520.0f;
            }
            moby->yaw = angle_add_pal(moby->yaw, vars->spin * 0.017453292f * 0.020000001f);
            vars->spin -= 6.2f;
            if (vars->spin <= 0.0f) {
                moby_set_phase(moby, 2);
            }
            break;
        }
    }
    func_L01_00488B18(moby, active);
    gun_turret_post_update(moby);
}
