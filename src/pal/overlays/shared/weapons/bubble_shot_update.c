/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x30];
    Moby *target;
    u8 pad34[6];
    s16 f3A;
    u8 pad3C[4];
    u8 f40;
    u8 fade_step;
    u8 pad42;
    u8 f43;
    s16 f44;
    s16 f46;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[8];
    f32 damage;
    s32 tracked_handle;
    s32 f68;
    Moby *f6C;
    vu0_q speed;
    vu0_q pull;
    vu0_q last;
} BubbleShotVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *class;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x3A];
    f32 size;
    u8 pad74[0x38];
    BubbleShotVars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
    vu0_q angles;
};

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    u8 pad00[0x18];
    u8 kind;
    u8 count;
    u16 source;
    u8 pad1C[0x14];
} Damage;

extern s32 timer_tick_short(s16 *);
extern s32 rand_int_pal(s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 func_00511D80(Moby *);
extern s32 moby_collect_volumes(void *, s32);
extern s32 moby_has_collision(Moby *);
extern void bubble_hit_surface(Moby *, vu0_q, s32);
extern void bubble_set_up_axis(Moby *, vu0_q, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern Moby *vehicle_wreck_spawn(Moby *, Moby *, vu0_q, f32, s32);
extern void bubble_spawn_burst_effect(vu0_q, f32, s32);
extern void bubble_move(Moby *);
extern void charge_homing_update(Moby *, BubbleShotVars *, void (*)(Moby *), s32, vu0_q, s32, s32, s32, s32);
extern s32 moby_is_dead_or_excluded_pal(Moby *);
extern void moby_timed_attachment_update(Moby *, BubbleShotVars *, s16, s32, s32);
extern void damage_record_init_pal(Damage *, Moby *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void bubble_drift(Moby *);
extern f32 rand_range_pal(f32, f32);
extern void bubble_grow_and_split(Moby *);
extern void bubble_shot_start_fade(Moby *);
extern s32 tracked_moby_remove(s32);
extern void bubble_remove(Moby *);

extern s32 game_frame_count;
extern s32 multiplayer_match_mode;
extern Moby *D_002214F4;
extern Moby *coll_hit_moby[];
extern vu0_q collision_hit_point;
extern vu0_q coll_normal;

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f
        || vec_z(p) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

/* Marks the state of a moby as entered. Returns 1 the first time. */
static __inline__ s32 enter_state(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Whether the shot flies through a moby. */
static __inline__ s32 is_ignored(Moby *moby) {
    s32 ignored = 0;

    if (moby->kind == 0x20E3 || moby->kind == 0x2094 || moby->kind == 0x20AB) {
        ignored = 1;
    }
    return (u8)ignored;
}

/* Moves a shot by a frame, and its speed by the pull. */
static __inline__ void step(Moby *moby) {
    BubbleShotVars *vars = moby->vars;

    vars->last = moby->position;
    vars->speed = vu0_sub_xyz(vars->speed, vu0_scale_xyz(vars->pull, vu0_lit_x(0.004f)));
    moby->position = vu0_add_xyz(moby->position, vars->speed);
}

/* A tenth of the up axis of a moby. */
static __inline__ vu0_q bit_of_up(const vu0_q *basis) {
    return vu0_scale_xyz(basis[2], vu0_lit_x(0.1f));
}

/* Whether the shot can bite into what it has hit. */
static __inline__ s32 is_solid(s32 ground, Moby *hit) {
    s32 solid = 0;

    if (ground || (hit != 0 && moby_has_collision(hit))) {
        solid = 1;
    }
    return (u8)solid;
}

/* The shot flies, sticks to a moby or to the ground, grows weaker there and fades. */
void bubble_shot_update(Moby *moby) {
    BubbleShotVars *vars = moby->vars;

    timer_tick_short(&vars->f46);
    switch (moby->state) {
    case 0:
        vars->f43 = rand_int_pal(10, 18);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (is_outside(moby->position)) {
            moby->flags |= 1;
            moby->f31 = 0;
            func_00474368(moby, 8, -1);
            break;
        }
        if (((moby - D_002214F4 + game_frame_count) & 1) == 0) {
            Point from, to;
            vu0_q normal;
            s32 ground = 0;
            Moby *hit;

            from.q = vu0_sub_xyz(moby->position, vu0_scale_xyz(vars->speed, vu0_lit_x(0.2f)));
            to.q = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->speed, vu0_lit_x(2.2f)));
            if (coll_test_line(&from.q, &to.q, 2, moby, 0)) {
                vu0_q bit = vu0_scale_xyz(vars->speed, vu0_lit_x(0.1f));

                to.q = vu0_add_xyz(collision_hit_point, bit);
                ground = 1;
            }
            hit = 0;
            if (coll_test_line(&from.q, &to.q, 1, moby, 0)) {
                hit = coll_hit_moby[0];
            }
            if (ground || hit != 0) {
                vu0_q up;

                normal = coll_normal;
                vu0_normalize(&normal);
                up = normal;
                hit = coll_hit_moby[0];
                if (hit != 0 && !is_ignored(hit) && !func_00511D80(hit)
                    && (u32)(moby_collect_volumes(hit, 0x70000000) - 1) < 63) {
                    vars->target = hit;
                    func_00474368(moby, 2, -1);
                    break;
                }
                if (is_solid(ground, hit)) {
                    if (moby->size / moby->class->scale <= 0.9f) {
                        func_00474368(moby, 5, -1);
                    } else {
                        bubble_hit_surface(moby, up, 0);
                    }
                }
                if (moby->state != 1) {
                    moby->position = collision_hit_point;
                    bubble_set_up_axis(moby, up, 0);
                    if (moby->state == 8) {
                        sound_play_moby_pal(0, 0, moby);
                        vehicle_wreck_spawn(moby, vars->f6C, up, vars->damage, vars->f68);
                    }
                    break;
                }
            }
        }
        step(moby);
        bubble_spawn_burst_effect(moby->position, vars->f4C, vars->f43);
        break;
    case 2:
        charge_homing_update(moby, vars, bubble_move, 240, vars->last, 1, 3, 7, 0);
        break;
    case 3:
        if (moby_is_dead_or_excluded_pal(vars->target)) {
            vars->speed = vu0_scale_xyz(vars->pull, vu0_lit_x(-0.020000001f));
            func_00474368(moby, 1, -1);
            break;
        }
        moby_timed_attachment_update(moby, vars, 240, 7, 0);
        if (multiplayer_match_mode != 1) {
            s32 turn = (vars->f3A + 50) % 100;

            if (turn == 1) {
                Damage damage;

                damage_record_init_pal(&damage, moby, 0x8801, vu0_zero_r(), vars->damage * 0.5f);
                damage.kind = 9;
                damage.count = 1;
                damage.source = moby->kind;
                moby_damage_queue(vars->target, &damage);
            }
        }
        vars->f40 = 3;
        break;
    case 4:
        bubble_drift(moby);
        if (timer_tick_short(&vars->f44)) {
            bubble_shot_start_fade(moby);
        }
        break;
    case 5: {
        Point from, to;
        s32 hit;

        from.q = vu0_add_xyz(moby->position, bit_of_up(moby->basis));
        to.q = vu0_sub_xyz(moby->position, bit_of_up(moby->basis));
        hit = coll_test_line(&from.q, &to.q, 1, moby, 0);
        if ((!hit && vars->target != 0)
            || (hit && vars->target != 0
                && (coll_hit_moby[0] == 0 || coll_hit_moby[0]->state == 0xFE || coll_hit_moby[0]->state == 0xFD))
            || timer_tick_short(&vars->f44)) {
            bubble_shot_start_fade(moby);
        }
        break;
    }
    case 6:
        if (enter_state(moby)) {
            BubbleShotVars *own = moby->vars;

            own->f48 = rand_range_pal(1.0025f, 1.0032f);
            own->f50 = rand_range_pal(0.00001f, 0.000025f);
            vars->f54 = moby->size;
        }
        if (moby->size / moby->class->scale < 0.85f) {
            func_00474368(moby, 5, -1);
        } else {
            bubble_grow_and_split(moby);
        }
        if (timer_tick_short(&vars->f44)) {
            bubble_shot_start_fade(moby);
        }
        break;
    case 7:
        if (enter_state(moby)) {
            vars->fade_step = rand_int_pal(1, 3);
            if (vars->target != 0) {
                tracked_moby_remove(vars->tracked_handle);
            }
        }
        if (vars->target != 0) {
            moby_timed_attachment_update(moby, vars, -1, 7, 0);
            if (moby_is_dead_or_excluded_pal(vars->target)) {
                vars->fade_step *= 2.0f;
            }
        }
        moby->alpha -= vars->fade_step;
        moby->size *= 0.997f;
        step(moby);
        if (moby->alpha == 0 || moby->alpha > 0x7F) {
            moby->alpha = 0;
            func_00474368(moby, 8, -1);
        }
        break;
    case 8:
        bubble_remove(moby);
        break;
    }
}
