/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q matrix[3];
} Target;

typedef struct {
    f32 x, y, z;
    Target *target;
    f32 angle;
    f32 wobble_angle;
    s16 scale;
    s16 fade_step;
    s16 mode;
} Vars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

typedef struct {
    vu0_q q;
} Vector;

extern s32 color_fade_alpha(u32 *, s32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern u8 *particle_spawn_trail_piece(Target *, vu0_q *, s32, f32, f32, s32, s32, vu0_q *);
extern f32 angle_add_pal(f32, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sine and cosine of the three angles. */
#define GET_PAIRS(angles, qx, qy, qz, vf15)    \
    qx = vu0_call_c60(angles[0], vf15);        \
    qy = vu0_call_c60(angles[1], vf15);        \
    qz = vu0_call_c60(angles[2], vf15)

/* Three angles to a matrix. */
static __inline__ void set_rows(vu0_q *rows, const f32 *rot, f32 *t) {
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q qa, qb, qc;

    GET_PAIRS(rot, qa, qb, qc, vf15);
    t[0] = vec_x(qa);
    t[1] = vec_x(__builtin_prot3w(qa));
    sa = t[0];
    ca = t[1];
    t[0] = vec_x(qb);
    t[1] = vec_x(__builtin_prot3w(qb));
    sb = t[0];
    cb = t[1];
    ss = sa * sb;
    cs = ca * sb;
    t[0] = vec_x(qc);
    t[1] = vec_x(__builtin_prot3w(qc));
    sc = t[0];
    cc = t[1];
    vu0_store_unit(&rows[3]);
    rows[0] = make_row(cb * cc, cb * sc, -sb);
    rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa);
    rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb);
}

/* A point on a circle about the x axis. */
static __inline__ vu0_q circle(vu0_q v, f32 sine, f32 cosine, f32 radius) {
    v = vu0_set_xyz(v, vu0_join(vu0_quad_floats(cosine * radius, sine * radius), vu0_pair_const(0, 0)));
    v = vu0_set_z(v, vu0_float_x(vec_x(v)));
    return vu0_set_x(v, vu0_const_x(0));
}

/* A trail piece (mode 0) fades out behind its target; the others leave a trail piece every tick, and in mode 1 circle
 * the target on two orbits. orbit and sway are read before they are set, as on the disc: only their w is left. */
void particle_update_orbiting_trail(Particle *p) {
    Vars *vars = &p->vars;
    f32 v[4];
    vu0_q m[4];
    f32 scratch[4];
    vu0_q offset_copy;
    Vector orbit, sway;

    if (vars->mode == 0) {
        if (color_fade_alpha(&p->color, vars->fade_step)) {
            particle_free(p);
        } else if (vars->target) {
            vu0_q offset = join(vu0_load_pair(p->vars.x, vars->y), vu0_load_pair(vars->z, 0));

            offset = vu0_scale_xyz(offset, vu0_float_x(vars->scale));
            p->position = vu0_add_xyz(vars->target->position, offset);
        }
        return;
    }
    if (timer_tick_short(&p->life) || (p->life < 8 && color_fade_alpha(&p->color, 0x10))) {
        particle_free(p);
        return;
    }
    if (vars->mode == 1) {
        particle_spawn_trail_piece(0, &p->position, 8, 0.0f, 0.0f, 0, *((s8 *)p + 7), 0);
    } else {
        u8 *trail;

        offset_copy = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));
        trail = particle_spawn_trail_piece(vars->target, &p->position, 8, 0.0f, 0.0f, 0, *((s8 *)p + 7), &offset_copy);

        if (trail) {
            *(s16 *)(trail + 0x38) = vars->scale;
        }
    }
    if (vars->mode == 1) {
        vu0_q offset, wobble, position;
        f32 s1, c1, s2, c2;
        s32 vf15;

        position = vars->target->position;
        p->position = position;
        vu0_sin_cos(vars->angle, v, vf15);
        s1 = v[0];
        c1 = v[1];
        vu0_sin_cos(vars->wobble_angle, v, vf15);
        s2 = v[0];
        c2 = v[1];
        offset = circle(orbit.q, s1, c1, 2.25f);
        wobble = circle(sway.q, s2, c2, 0.28f);
        v[0] = 0.0f;
        v[1] = vars->angle;
        v[2] = 0.0f;
        v[3] = 0.0f;
        set_rows(m, v, scratch);
        *(vu0_q *)scratch = vu0_turn4(wobble, m);
        offset = vu0_add_xyz(offset, *(vu0_q *)scratch);
        offset = vu0_turn(offset, vars->target->matrix);
        p->position = vu0_add_xyz(position, offset);
        vars->angle = angle_add_pal(vars->angle, 0.019198623f);
        vars->wobble_angle = angle_add_pal(vars->wobble_angle, 0.08726647f);
    }
}
