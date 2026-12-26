/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_zero.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    struct ChainBoltVars *pvars;
    u8 padB0[0x30];
    vu0_q up_direction;
    f32 fF0;
    f32 pitch;
    f32 yaw;
} Moby;

typedef struct ChainBoltVars {
    Moby *target;
    s32 trail_head;
    s32 trail_count;
    s32 fC;
    vu0_q velocity;
    Vector trail[30];
} ChainBoltVars;

extern s32 D_00222B9C__pal[2];
extern s32 D_00223AD0[2];

extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern f32 rand_angle_pal(void);
extern f32 math_approach(f32 *, f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern Moby *chain_bolt_find_target(Moby *);
extern void chain_bolt_strike(Moby *, Moby *);
extern void chain_bolt_draw(Moby *);

/* Distance between two points on the ground. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    way = vu0_mul(way, way);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(way), saved));
}

/* Length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(squares, vu0_ones(), acc), saved));
}

/* Whether the way to a target is shorter than the step just made. */
static __inline__ s32 is_past(f32 before, f32 now) {
    return before < now;
}

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* A vector at another length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_apart_in(v, length, saved);
}

/* A bolt that hops from target to target: flies to the current one, hits it, picks the next and keeps a fading trail. */
void chain_bolt_update(Moby *moby) {
    ChainBoltVars *vars = moby->pvars;
    s32 i;

    if (vars->target == NULL) {
        moby->state = 1;
    }
    if (moby->state == 0) {
        vu0_q tail;
        vu0_q place;
        vu0_q still;
        vu0_q to_target;
        vu0_q spark;
        vu0_q zero;
        f32 distance;
        u8 past;
        s32 count;
        s32 next_count;

        spark = vector_level_from_angle(D_00223AD0, 1.0f, rand_angle_pal());
        place = vu0_add_xyz(moby->position, spark);
        zero = vu0_zero_kept();
        still = zero;
        still = vu0_set_w(zero, vu0_w_bits(0x3DCCCCCD));
        tail = resize(moby->up_direction, 0.10000001f);
        set_w(&tail, vu0_w_bits(0x3DCCCCCD));
        particle_spawn_type2(&place, &still, &tail, 0xFF2040FF, 0xFF2040FF, 17, 17, 17, -1);
        to_target = vu0_scale_xyz(vars->target->bounding_sphere, vu0_const_x(0x3A800000));
        to_target = vu0_sub_xyz(to_target, moby->position);
        distance = length_of(to_target);
        vars->velocity = vu0_scale_xyz(to_target, vu0_float_x(0.6f / distance));
        moby->position = vu0_add_xyz(moby->position, vars->velocity);
        moby->yaw = angle_add_pal(moby->yaw, 0.24434610f);
        past = is_past(distance, distance_xy(moby->position, vars->target->position));
        if (past) {
            chain_bolt_strike(moby, vars->target);
            vars->target = chain_bolt_find_target(moby);
        }
        vars->trail_head = (vars->trail_head + 1) % 30;
        next_count = vars->trail_count + 1;
        count = next_count <= 30 ? next_count : 30;
        vars->trail_count = count > 0 ? count : 1;
        *(vu0_q *)((u8 *)vars + vars->trail_head * 16 + 0x20) = moby->position;
        set_w(&vars->trail[vars->trail_head].q, vu0_w_bits(0));
    } else {
        moby_delete_pal(moby);
        return;
    }
    for (i = 0; i < 30; i++) {
        f32 fade;

        if (vars->trail[i].f[3] > 0.0f) {
            fade = vars->trail[i].f[3];
            math_approach(&fade, 0.0f, 0.05882353f);
            set_w(&vars->trail[i].q, vu0_load_w(fade));
        }
    }
    callback_list_append_pal(D_00222B9C__pal, chain_bolt_draw, moby);
}
