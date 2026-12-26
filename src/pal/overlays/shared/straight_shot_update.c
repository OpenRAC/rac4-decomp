/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 owner;
} Player;

/* The gun a turret shot comes from. */
typedef struct {
    u8 pad00[0x24];
    struct {
        u8 pad00[0x10];
        s32 rate;
    } *settings;
    u8 pad28[0x98 - 0x28];
    s32 wait;
} Gun;

typedef struct {
    vu0_q direction, bounce;
    f32 spin, damage;
    s32 flags;
    f32 travelled;
    Player *owner;
    u8 still, pad35;
    u8 life, pad37;
    u8 age, sound;
    u8 landed, bounces;
    f32 push;
    f32 length, width, bright;
    u8 pad4C[4];
    vu0_q contact, last, start;
    s32 step;
    u8 pad84[0x94 - 0x84];
    s32 splits;
    Moby *skip;
} Vars;

/* What a turret keeps for its shots. */
typedef struct {
    u8 pad000[0x618];
    Gun *gun;
    u8 pad61C[0x750 - 0x61C];
    s32 hits;
} Turret;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0xAC - 0x24];
    void *vars;
    u8 padB0[8];
    Moby *parent;
    s16 kind;
    u8 entered;
};

typedef struct {
    vu0_q direction;
    void *source;
    s32 flags;
    u8 b18, level;
    u16 kind;
    f32 damage;
    s32 pad20[4];
} DamageRecord;

/* What the last trace hit. */
typedef struct {
    u8 pad00[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
    u8 pad30[0x10];
    vu0_q normal;
} Hit;

extern Hit trace_result;
extern Moby *coll_hit_moby[];
extern vu0_q coll_normal;
extern s32 draw_callbacks;
extern f32 D_002213EC;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, DamageRecord *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_byte(void *);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void moby_update_bounds(Gun *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_00474368(Moby *, s32, s32);
extern void damage_record_init_pal(DamageRecord *, Moby *, s32, vu0_q, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 timer_tick_byte_unclamped(void *);
extern s32 straight_shot_exceeds_count_limit(Moby *);
extern void moby_orient_along_dir_random_roll(Moby *, vu0_q);
extern void shot_predict_impact(Moby *);
extern void straight_shot_draw_glow(Moby *);
extern void straight_shot_draw_laser_if_wide(Moby *);
extern void straight_shot_burst_spawn(Moby *, vu0_q);
extern void bouncing_shot_impact(Moby *, vu0_q, Moby *, f32);
extern void straight_shot_split(Moby *);

/* Marks the state of a moby as entered. Returns 1 the first time. */
static __inline__ s32 enter_state(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f
        || vec_z(p) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

/* A vector at a length of 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Turns the shot along the ground it hit and lets it burst there. */
static __inline__ void strike(Moby *moby) {
    vu0_q *point;

    moby_orient_along_dir_random_roll(moby, unit(coll_normal));
    point = &trace_result.point;
    bouncing_shot_impact(moby, *point, trace_result.moby, 0.6f);
}

/* Which frames a shot skips its test in, by the time a frame takes. */
static __inline__ s32 skipped_frames(s32 age, s32 step) {
    if (age < step) {
        if (D_002213EC > 0.65f && D_002213EC < 0.8f) {
            return 1;
        }
        if (D_002213EC >= 0.8f) {
            return 3;
        }
    }
    return 0;
}

/* Whether what was hit is alive and of one of two kinds. */
static __inline__ s32 is_target(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->kind == 0x186D || moby->kind == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for something between two points. */
static __inline__ s32 sweep(vu0_q *from, vu0_q *to, Moby *owner, DamageRecord *damage) {
    player_mobys_restore_collision_except(-1);
    return coll_test_line(from, to, 0, owner, damage);
}

/* Update of a shot: moves it, tests its way against the world and lets it burst, bounce or fade. */
void straight_shot_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (straight_shot_exceeds_count_limit(moby)) {
        moby_delete_pal(moby);
        return;
    }
    switch (moby->state) {
    case 0: {
        vu0_q old;

        if (enter_state(moby) && moby->parent != 0 && vars->bounces == 0) {
            moby_joint_world_position_pal(moby->parent, vars->sound, &moby->pos);
            vars->start = moby->pos;
        }
        old = moby->pos;
        moby->pos = vu0_add_xyz(old, vu0_scale_xyz(vars->direction, vu0_load_x(vars->push)));
        vars->travelled += vars->push;
        timer_tick_byte_unclamped(&vars->life);
        if (is_outside(moby->pos)) {
            moby_delete_pal(moby);
            return;
        }
        if (vars->bounces >= 5) {
            func_00474368(moby, 1, -1);
            return;
        }
        vars->age++;
        shot_predict_impact(moby);
        if (timer_tick_byte(&vars->still)) {
            s32 hit = 0;

            if (vars->landed == 0) {
                player_mobys_restore_collision_except(vars->owner->owner);
            }
            if (vars->bounces < 2) {
                if (vars->landed == 0 && coll_test_line(&vars->last, &vars->contact, 1, vars->owner->moby, 0)) {
                    hit = 1;
                    strike(moby);
                }
            } else {
                if (vars->landed == 0 && coll_test_line(&vars->last, &vars->contact, 1, vars->skip, 0)) {
                    hit = 1;
                    strike(moby);
                }
            }
            if (vars->landed == 0) {
                player_mobys_clear_collision();
            }
            if (!hit) {
                bouncing_shot_impact(moby, vars->contact, 0, 1.0f);
            }
        } else {
            s32 mask = skipped_frames(vars->age, (vars->step * 5 + 2) / 6);

            if ((vars->age & mask) == mask) {
                vu0_q from, to, way;

                if (vars->landed == 0) {
                    player_mobys_restore_collision_except(vars->owner->owner);
                }
                way = vu0_sub_xyz(moby->pos, vars->last);
                from = vu0_sub_xyz(vars->last, vu0_scale_xyz(way, vu0_const_x(0x3E4CCCCD)));
                to = vu0_add_xyz(moby->pos, vu0_scale_xyz(way, vu0_const_x(0x3F000000)));
                if (vars->bounces < 2) {
                    if (vars->landed == 0 && coll_test_line(&from, &to, 1, vars->owner->moby, 0)) {
                        strike(moby);
                    }
                } else {
                    if (vars->landed == 0 && coll_test_line(&from, &to, 1, vars->skip, 0)) {
                        strike(moby);
                    }
                }
                if (vars->landed == 0) {
                    player_mobys_clear_collision();
                }
                vars->last = moby->pos;
            }
        }
        if (vars->landed != 0) {
            DamageRecord damage;
            vu0_q from, to, push;
            Moby *parent = moby->parent;
            s32 hit;

            if (parent != 0 && parent->kind == 0x2510) {
                Turret *turret = parent->vars;

                if (turret != 0 && turret->gun != 0) {
                    turret->gun->wait = 0;
                    moby_update_bounds(turret->gun);
                }
            }
            push = vu0_scale_xyz(vars->direction, vu0_const_x(0x3F800000));
            push = vu0_set_z(push, vu0_const_x(0x3F800000));
            push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
            damage_record_init_pal(&damage, moby, 1, push, vars->damage);
            from = moby->pos;
            to = vu0_sub_xyz(moby->pos, vu0_scale_xyz(vu0_sub_xyz(old, moby->pos), vu0_const_x(0xC1000000)));
            damage.b18 = 0;
            damage.level = 1;
            damage.kind = moby->kind;
            hit = sweep(&from, &to, moby->parent, &damage);
            if (hit) {
                if (is_target(&trace_result)) {
                    Moby *target = trace_result.moby;

                    if ((u8)(target->state ^ 3) == 0) {
                        func_00474368(target, 4, -1);
                    }
                }
            }
            player_mobys_clear_collision();
            if (hit) {
                if (coll_hit_moby[0] != 0 && coll_hit_moby[0]->kind == 0x10A9) {
                    if (moby->parent != 0 && moby->parent->kind == 0x2510) {
                        ((Turret *)moby->parent->vars)->hits++;
                    }
                }
                func_00474368(moby, 1, -1);
            }
            parent = moby->parent;
            if (parent != 0 && parent->kind == 0x2510) {
                Turret *turret = parent->vars;

                if (turret != 0 && turret->gun != 0) {
                    turret->gun->wait = turret->gun->settings->rate;
                    moby_update_bounds(turret->gun);
                }
            }
        }
        if ((vars->landed == 0 && vars->age > (vars->step * 5 + 2) / 6) || (vars->landed != 0 && vars->age > 0x64)) {
            func_00474368(moby, 1, -1);
        }
        if (vars->bounces != 0 && vars->age > (vars->step * 5 + 2) / 6 - 10) {
            moby->alpha -= 8;
            if (moby->alpha > 200) {
                moby->alpha = 0;
            }
        }
        {
            Vars *look = moby->vars;

            look->length = rand_range_pal(0.3f, 0.5f);
            look->width = rand_range_pal(4.0f, 4.5f);
            look->bright = rand_angle_pal();
            look->spin = angle_add_pal(look->spin, 0.017453292f);
        }
        callback_list_append_pal(&draw_callbacks, straight_shot_draw_glow, moby);
        return;
    }
    case 1:
        if (enter_state(moby) && vars->age <= (vars->step * 5 + 2) / 6) {
            straight_shot_burst_spawn(moby, vu0_add_xyz(moby->pos, vu0_scale_xyz(vars->direction, vu0_const_x(0xBDCCCCCD))));
            if (vars->splits != 0) {
                straight_shot_split(moby);
            }
        }
        if (timer_tick_byte_unclamped(&vars->life)) {
            moby_delete_pal(moby);
            return;
        }
        callback_list_append_pal(&draw_callbacks, straight_shot_draw_laser_if_wide, moby);
        return;
    }
}
