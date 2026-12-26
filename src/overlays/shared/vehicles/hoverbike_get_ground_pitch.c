/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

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
} HoverbikeWork;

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
    Vars *vehicle;
} Rider;

extern Probe hoverbike_ground_probes[];
extern HoverbikeWork hoverbike_work;
extern f32 math_atan2(f32, f32);
extern f32 hoverbike_ground_speed_fraction(Moby *, Rider *);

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
s32 hoverbike_get_ground_pitch(Moby *moby, Rider *bike_vars, f32 *slope) {
    Vars *vars = bike_vars->vehicle;

    if (!hoverbike_ground_probes[0].hit && !hoverbike_ground_probes[1].hit && !hoverbike_ground_probes[2].hit) {
        *slope = -0.34906584f;
        return 0;
    }
    if (hoverbike_ground_probes[0].steep && hoverbike_ground_probes[2].steep) {
        *slope = 0.0f;
    } else {
        vu0_q front, back, step, way;
        s32 used_middle;

        used_middle = 0;
        if (hoverbike_ground_probes[0].steep) {
            front = hoverbike_ground_probes[1].point;
            used_middle = 1;
        } else {
            front = hoverbike_ground_probes[0].point;
        }
        if (hoverbike_ground_probes[2].steep) {
            back = hoverbike_ground_probes[1].point;
            used_middle = 1;
        } else {
            back = hoverbike_ground_probes[2].point;
        }
        step = vu0_sub_xyz(front, back);
        way = step;
        if (!used_middle && (hoverbike_ground_probes[0].hit || hoverbike_ground_probes[2].hit)) {
            f32 rate = 0.75f;
            vu0_q ahead;
            f32 speed, rise, t;

            if (hoverbike_work.f50) {
                rate = 0.5f;
            }
            if (!hoverbike_ground_probes[1].hit) {
                if (!hoverbike_ground_probes[0].hit || !hoverbike_ground_probes[2].hit) {
                    vu0_normalize(&step);
                    way = blend(step, moby->axes[0], hoverbike_ground_speed_fraction(moby, bike_vars) * rate);
                }
            } else if (!hoverbike_ground_probes[0].hit || !hoverbike_ground_probes[2].hit) {
                vu0_q part;
                f32 t;

                vu0_normalize(&step);
                t = hoverbike_ground_speed_fraction(moby, bike_vars);
                if (!hoverbike_ground_probes[0].hit) {
                    part = vu0_sub_xyz(hoverbike_ground_probes[1].point, back);
                } else {
                    part = vu0_sub_xyz(front, hoverbike_ground_probes[1].point);
                }
                way = blend(step, part, t * rate);
            }
            speed = dot(vars->velocity, moby->axes[0]);
            ahead = moby->axes[0];
            rise = vec_z(way) - vec_z(ahead);
            if (speed * rise < 0.0f) {
                t = fabs_asm(ratio(speed, 0.40000004f));
                t = t < 1.0f ? t : 1.0f;
                t = t < 0.0f ? 0.0f : t;
                rate = 0.75f;
                if (hoverbike_work.f50) {
                    rate = 0.25f;
                }
                way = blend(way, ahead, t * rate);
            }
        }
        *slope = -math_atan2(length_xy(way), vec_z(way));
    }
    return 1;
}
