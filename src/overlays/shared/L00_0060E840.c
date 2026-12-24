/* cflags: -O2 -G8 -fopt-stack -ffast-math @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 vx;
    f32 vy;
    f32 vz;
    f32 maxSize;
    f32 floor;
    f32 angle;
    f32 turn;
    f32 sway;
} State;
typedef union {
    vu0_q q;
    f32 f[4];
} Vec;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    Vec position;
    State state;
} Particle;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern s32 func_00472560(s32);
extern void func_004757A0(f32 *, f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453940(f32);
extern f32 D_0022C9D8[];

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}
static __inline__ vu0_q circle(f32 angle, f32 radius) {
    struct {
        f32 x, y;
    } pair;
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    pair.x = vec_x(lanes);
    pair.y = vec_x(__builtin_prot3w(lanes));
    return vu0_pack(vu0_pair_floats(pair.y * radius, pair.x * radius), vu0_pair_const(0, 0));
}

/* Falls, drifts and swirls a particle, fading it out near the end; frees itself when its timer ends. */
void func_L00_0060E840(Particle *p)
{
    State *s = &p->state;

    if (func_00453508(&p->life) != 0) {
        func_00490AC8(p);
    } else {
        vu0_q step, xy;
        f32 sway, turn;

        if (below(s->floor, vu0_lane_z(p->position.q))) {
            s->vz = 0.0f;
            p->life = p->life > 12 ? 12 : p->life;
        }
        if (below(s->floor, vu0_lane_z(p->position.q) + 0.8666667f)) {
            if (func_00472560(20) == 0) {
                p->life = p->life > 12 ? 12 : p->life;
            }
        }
        if (p->life < 14) {
            u32 c = p->color;

            p->color = (((s32)(c >> 24) * p->life / 14) << 24) | (c & 0xFFFFFF);
        }
        p->size += 840.000061f;
        p->size = p->size > s->maxSize ? s->maxSize : p->size;
        xy = vu0_load_xy(s->vx, s->vy);
        step = vu0_join(xy, vu0_load_z(s->vz));
        step = vu0_resize_xy(&step, length_xy(step) * 0.97f);
        p->position.q = vu0_add_xyz(p->position.q, step);
        {
            f32 speed;

            func_004757A0(&speed, 0.021666666f, 0.0013888889f);
            s->vz = speed;
            step = vu0_set_z(step, vu0_float_x(speed));
        }
        s->vx = vec_x(step);
        s->vy = vec_y(step);
        s->angle = func_00453B10(s->angle, s->turn);
        turn = func_00453B10(D_0022C9D8[0], 1.5707964f);
        sway = func_00453940(s->angle) * s->sway;
        step = vu0_set_xyz(step, circle(turn, sway));
        p->position.q = vu0_add_xyz(p->position.q, step);
    }
}
