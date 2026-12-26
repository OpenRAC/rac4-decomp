/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* What the object keeps for itself. */
typedef struct {
    vu0_q way;    /* its speed, then the place it comes to rest at */
    vu0_q normal; /* of the ground it lies on */
    f32 stretch[3];
    f32 widest[3];
    f32 size;
    f32 damage;
    u8 f40;
} SplashVars;

/* The class of an object. */
typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

/* An object. */
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *class;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 timer;
    u8 pad6C[0x70 - 0x6C];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    SplashVars *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *owner;
    u8 padBC[0xBE - 0xBC];
    u8 fBE;
    u8 padBF;
    vu0_q basis[4];
} Moby;

/* What the last test of the world has hit. */
typedef struct {
    u8 pad00[0x18];
    Moby *moby;
    s32 surface;
    vu0_q point;
    u8 pad30[0x40 - 0x30];
    vu0_q normal;
} Hit;

extern s32 game_frame_count[1];
extern Moby *D_002214F4[1];
extern Hit trace_result;

extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);
extern s32 timer_tick_halfword(u16 *);
extern f32 fast_asin(f32);
extern void moby_delete_pal(Moby *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern f32 lerp_float_pal(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern void shot_split(Moby *, vu0_q, vu0_q);
extern void splash_scale_axes(Moby *);
extern void splash_apply_blast(void *);
extern void splash_spawn_spark(Moby *);
extern void splash_emit_trail(Moby *, s32, s32);

/* Says once for each state that it is new. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Which of four frames this object has its turn in. */
static __inline__ s32 turn_of(Moby *moby) {
    return (game_frame_count[0] + (moby - D_002214F4[0])) & 3;
}

/* Moves a point. */
static __inline__ void add_to(vu0_q *v, vu0_q way) {
    *v = vu0_add_xyz(*v, way);
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

/* Hands a splash on at a place. */
static __inline__ void spread(Moby *moby, const vu0_q *point, const vu0_q *normal) {
    shot_split(moby, *point, *normal);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Turns a matrix by a quaternion. */
static __inline__ void turn_by(vu0_q *m, vu0_q quat) {
    vu0_q rows[3];
    vu0_q x = m[0], y, z;
    s32 state, acc;

    vu0_quat_rows(rows, quat, state, acc);
    y = m[1];
    z = m[2];
    m[0] = vu0_quat_row_by(27, x, y, z, state, acc);
    m[1] = vu0_quat_row_by(28, x, y, z, state, acc);
    m[2] = vu0_quat_row_by(29, x, y, z, state, acc);
}

/* A splash that flies, comes to rest flat on the ground, spreads there and fades; it hurts what it hits on the way. The address
 * of the basis is a number for a moment: the disc loads two of its rows again behind the stores to the stack. */
void splash_update(Moby *moby) {
    SplashVars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        if (first(moby)) {
            moby->timer = 0;
        }
        moby->timer++;
        vars->way = vu0_sub_z(vars->way, vu0_const_x(0x3C03126F));
        add_to(&moby->position, vars->way);
        vars->size = lerp_float_pal(vars->widest[0], vars->size, 0.94f);
        moby->scale = moby->class->scale * vars->size;
        splash_emit_trail(moby, 1, turn_of(moby));
        if (vars->f40 == 0 || moby->timer > 17) {
            f32 radius = vars->size * 0.25f;
            Moby *owner = moby->owner;
            s32 touched;

            player_mobys_restore_collision_except(-1);
            touched = coll_sphere_push(&moby->position, 0, owner, radius);
            player_mobys_clear_collision();
            if (touched) {
                Hit *hit = &trace_result;

                if (hit->moby != NULL) {
                    moby_damage_queue_hit_pal(hit->moby, moby->owner, vars->damage, 1, hit->point, 0);
                }
                if (hit->surface > 0 && vec_z(hit->normal) / length_of(hit->normal) > 0.5f) {
                    copy(&vars->normal, &trace_result.normal);
                    vu0_normalize(&vars->normal);
                    copy(&vars->way, &trace_result.point);
                    func_00474368(moby, 1, -1);
                    break;
                }
                if (vars->size > 0.5f) {
                    spread(moby, &trace_result.point, &trace_result.normal);
                }
                moby_delete_pal(moby);
                break;
            }
        }
        if (moby->timer > 180) {
            moby_delete_pal(moby);
        }
        break;
    case 1: {
        vu0_q *m;
        u32 where;
        f32 rate;
        f32 angle;

        if (first(moby)) {
            s32 frames;

            moby->flags |= 0x100;
            frames = vars->size * 0.25f / vu0_lane_z(vars->way);
            frames = frames < 13 ? frames : 12;
            frames = frames > 2 ? frames : 3;
            moby->timer = frames;
        }
        where = (u32)moby->basis;
        m = (vu0_q *)where;
        rate = 1.0f / moby->timer;
        moby->position = vector_lerp(moby->position, vars->way, rate);
        angle = 1.5707964f - fast_asin(dot(m[2], vars->normal));
        turn_by(m, vu0_axis_quat(vu0_cross_xyz(vars->normal, m[2], vars->normal), angle * rate * 0.5f));
        if (timer_tick_halfword(&moby->timer)) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2:
        if (first(moby)) {
            moby->timer = rand_int_pal(0x32, 0x64);
            vars->widest[0] = rand_range_pal(1.5f, 3.0f);
            vars->widest[1] = rand_range_pal(1.5f, 3.0f);
            vars->widest[2] = rand_range_pal(0.25f, 0.5f);
        }
        if (vars->size < 0.5f) {
            if (rand_below_pal(6) == 0) {
                splash_spawn_spark(moby);
                splash_emit_trail(moby, 0, turn_of(moby));
            }
        } else {
            if (rand_below_pal(3) == 0) {
                splash_spawn_spark(moby);
                splash_emit_trail(moby, 0, turn_of(moby));
            }
            vars->stretch[0] = lerp_float_pal(vars->widest[0], vars->stretch[0], 0.94f);
            vars->stretch[1] = lerp_float_pal(vars->widest[1], vars->stretch[1], 0.94f);
            vars->stretch[2] = lerp_float_pal(vars->widest[2], vars->stretch[2], 0.94f);
            splash_scale_axes(moby);
        }
        if (moby->timer < 25) {
            f32 part = moby->timer;

            part = part / 25.0f;
            moby->alpha = (s32)(part * 64.0f);
        }
        if (vars->size > 0.4f && turn_of(moby) == 0 && moby->timer > 12) {
            splash_apply_blast(moby);
        }
        if (timer_tick_halfword(&moby->timer)) {
            moby_delete_pal(moby);
        }
        break;
    }
}
