/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q fC0;
} Moby;

typedef struct {
    vu0_q *basis;
    f32 alpha;
    f32 turn;
    f32 rate;
    f32 radius;
    f32 angle;
    Moby *moby;
    f32 pull;
} Vars;

typedef struct {
    u8 type, flags, texture, blend_mode;
    u32 color;
    u8 angle, f9;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 angle_add_pal(f32, f32);
extern f32 point_axis_in_frame(vu0_q, vu0_q *, vu0_q, s32);

static __inline__ vu0_q axis_w(void) {
    vu0_q v;
    __asm__("vmove.xyzw %0, $vf0" : "=j"(v));
    return v;
}

static __inline__ void turn_to(vu0_q *dst, vu0_q v, const vu0_q *m) {
    *dst = vu0_turn4(v, m);
}

static __inline__ void add_to(vu0_q *v, const vu0_q *b) {
    *v = vu0_add_xyz(*v, *b);
}

static __inline__ void sub_from(vu0_q *v, const vu0_q *b) {
    *v = vu0_sub_xyz(*v, *b);
}

/* Circles a joint of a moby in a shrinking orbit while pulled to it, fades in and out, and frees itself behind it. */
void particle_update_orbit_joint(Particle *p) {
    Vars *vars = &p->vars;

    if (vars->radius != 0.0f) {
        vu0_q m[4];
        union {
            f32 lanes[4];
            vu0_q v;
        } work[2];
        vu0_q joint;
        vu0_q offset, side, up;
        s32 vf15;
        vu0_q *basis = vars->basis;

        m[0] = basis[0];
        m[1] = basis[1];
        m[2] = basis[2];
        m[3] = axis_w();
        vu0_sin_cos(vars->angle, work[0].lanes, vf15);
        side = vu0_pair_mixed(0.0f, work[0].lanes[0] * vars->radius);
        offset = vu0_join(side, vu0_z_and_zero(work[0].lanes[1] * vars->radius));
        turn_to(&work[1].v, offset, m);
        sub_from(&p->position, &work[1].v);
        vars->pull += 0.07201201f;
        moby_joint_world_position_pal(vars->moby, 0, &joint);
        offset = vu0_sub_xyz(joint, p->position);
        offset = vu0_resize_at(&offset, vars->pull);
        p->position = vu0_add_xyz(p->position, offset);
        vars->angle = angle_add_pal(vars->angle, 0.62831855f);
        vars->radius *= 0.88f;
        vu0_sin_cos(vars->angle, work[0].lanes, vf15);
        up = vu0_pair_mixed(0.0f, work[0].lanes[0] * vars->radius);
        offset = vu0_join(up, vu0_z_and_zero(work[0].lanes[1] * vars->radius));
        turn_to(&work[0].v, offset, m);
        add_to(&p->position, &work[0].v);
        if (point_axis_in_frame(joint, &vars->moby->fC0, p->position, 1) > 0.0f) {
            particle_free(p);
            return;
        }
    }
    vars->alpha += vars->rate * 0.013200001f;
    if (vars->alpha <= 0.0f || timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    if (vars->alpha >= 1.0f) {
        vars->rate = -vars->rate;
        vars->alpha += vars->rate * 0.013200001f;
    }
    p->size += -3528.0002f;
    p->color = (p->color & 0xFFFFFF) | ((s32)(vars->alpha * 255.0f) << 24);
    vars->turn += 0.0072000003f;
    if (vars->turn > 1.0f) {
        vars->turn -= 1.0f;
    }
    p->angle = (s32)(vars->turn * 255.0f);
}
