/* Not matching yet: BYTES 17/788 (5 words differ) (tools/try_func.py func_L01_005AF4E0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Class;
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class *cls;
} Moby;

extern Moby *D_00247800[];
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, s32, f32);
extern s32 func_004776D8(Moby *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453BF8(f32, f32);

/* Adds x to the x, y and z lanes of v. */
static __inline__ vu0_q add_to_all(vu0_q v, vu0_q x) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* The length of v on the ground plane. */
static __inline__ f32 flat_length(const vu0_q *v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(*v, *v)), saved));
}

/* The sine and cosine of an angle times a length, as the x and y of a new vector. */
static __inline__ vu0_q scaled_direction(f32 angle, f32 length) {
    vu0_q vf15;
    f32 pair[2];
    vu0_lanes_xy(vu0_call_c60_vf(angle, vf15), pair);
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0));
}

/* Bends a knock-back direction towards a nearby target: looks for mobys around a point distance ahead,
   keeps those of certain kinds within max_angle of the heading, and turns direction_out to the median of
   their bearings. Returns 1 if the search found any moby. */
s32 func_L01_005AF4E0(Moby *obj, vu0_q *direction_out, vu0_q direction, f32 distance, f32 max_angle) {
    vu0_q ahead;
    f32 heading, bearing;
    s32 hits, i, cnt;

    *direction_out = direction;
    ahead = vu0_resize_copy_xy(vu0_from_quad(direction), distance);
    {
    f32 headings[16];
    vu0_q probe;
    ahead = vu0_set_z(ahead, vu0_const_x(0));
    probe = add_to_all(obj->pos, vu0_float_x(distance));
    heading = func_004539F0(vec_x(ahead), vec_y(ahead));
    hits = func_L00_005A7230(&probe, 0, obj, 0, distance);
    if (hits > 0) {
        cnt = 0;
        for (i = 0; i < hits && i < 16; i++) {
            Moby *moby = D_00247800[i];
            if (func_004776D8(moby) != 0 || (moby->cls != 0 && moby->cls->f46 == 0x16)) {
                vu0_q there = moby->pos;
                vu0_q here = obj->pos;
                bearing = func_004539F0(vec_x(there) - vec_x(here), vec_y(there) - vec_y(here));
                if (func_00453BF8(heading, bearing) < max_angle) {
                    headings[cnt++] = bearing;
                }
            }
        }
        if (cnt > 0) {
            s32 j, k;
            f32 length;
            f32 angle;
            for (j = 0; j < cnt - 1; j++) {
                s32 jj = j + 1;
                for (k = 0; k < cnt - jj; k++) {
                    if (headings[k + 1] < headings[k]) {
                        f32 tmp = headings[k];
                        headings[k] = headings[k + 1];
                        headings[k + 1] = tmp;
                    }
                }
            }
            angle = headings[cnt >> 1];
            length = flat_length(direction_out);
            *direction_out = vu0_set_xy(*direction_out, scaled_direction(angle, length));
        }
        return 1;
    }
    }
    return 0;
}
