/* Not matching yet: BYTES 55/964 (26 words differ) (tools/try_func.py func_L02_004C70A8 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q point;
    u8 padB0[9];
    u8 hit;
    u8 padBA;
    u8 steep;
    u8 padBC[4];
} Probe;

typedef struct {
    u8 pad0[0x50];
    u8 f50;
} Mode;

typedef struct {
    u8 pad0[0xC0];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad0[0x170];
    Vars *vars;
} Rider;

extern Probe D_0039AC30[];
extern Mode D_0039AE70;
extern f32 func_004539F0(f32, f32);
extern f32 func_L02_004C5878(Moby *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ vu0_q blend(vu0_q a, vu0_q b, f32 t) {
    return vu0_lerp_xyz(a, b, vu0_float_x(t));
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* The slope of the ground under a vehicle from its three probes, in *slope; 0 when none of them touches it. */
s32 func_L02_004C70A8(Moby *moby, Rider *rider, f32 *slope) {
    Vars *vars = rider->vars;

    if (!D_0039AC30[0].hit && !D_0039AC30[1].hit && !D_0039AC30[2].hit) {
        *slope = -0.34906584f;
        return 0;
    }
    if (D_0039AC30[0].steep && D_0039AC30[2].steep) {
        *slope = 0.0f;
    } else {
        vu0_q front, back, step, way;
        s32 single;

        single = 0;
        if (D_0039AC30[0].steep) {
            front = D_0039AC30[1].point;
            single = 1;
        } else {
            front = D_0039AC30[0].point;
        }
        if (D_0039AC30[2].steep) {
            back = D_0039AC30[1].point;
            single = 1;
        } else {
            back = D_0039AC30[2].point;
        }
        step = vu0_sub_xyz(front, back);
        way = step;
        if (!single && (D_0039AC30[0].hit || D_0039AC30[2].hit)) {
            f32 rate = 0.75f;
            vu0_q ahead;
            f32 speed;

            if (D_0039AE70.f50) {
                rate = 0.5f;
            }
            if (!D_0039AC30[1].hit) {
                if (!D_0039AC30[0].hit || !D_0039AC30[2].hit) {
                    vu0_normalize(&step);
                    way = blend(step, moby->axes[0], func_L02_004C5878(moby) * rate);
                }
            } else if (!D_0039AC30[0].hit || !D_0039AC30[2].hit) {
                vu0_q part;
                f32 t;

                vu0_normalize(&step);
                t = func_L02_004C5878(moby);
                if (!D_0039AC30[0].hit) {
                    part = vu0_sub_xyz(D_0039AC30[1].point, back);
                } else {
                    part = vu0_sub_xyz(front, D_0039AC30[1].point);
                }
                way = blend(step, part, t * rate);
            }
            ahead = moby->axes[0];
            speed = dot(vars->velocity, ahead);
            if (speed * (vec_z(way) - vec_z(ahead)) < 0.0f) {
                f32 t = fabs_asm(ratio(speed, 0.40000004f));

                t = t < 1.0f ? t : 1.0f;
                t = t < 0.0f ? 0.0f : t;
                rate = 0.75f;
                if (D_0039AE70.f50) {
                    rate = 0.25f;
                }
                way = blend(way, ahead, t * rate);
            }
        }
        *slope = -func_004539F0(length_xy(way), vec_z(way));
    }
    return 1;
}
