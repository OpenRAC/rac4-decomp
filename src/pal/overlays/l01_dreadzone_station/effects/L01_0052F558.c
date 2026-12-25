/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 count;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
} Params;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xC0];
    vu0_q fE0;
} Hero;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
} Particle;

extern s32 D_00223AD0[2];
extern Hero *D_0023F910[];
extern u8 *D_00298A58[];
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern f32 func_004543B8(f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Particle *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* The point at an angle on a circle, z zero. */
static __inline__ vu0_q on_circle(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;
    f32 x, y;

    vu0_q lanes = vu0_call_c60(angle, vf15); pair[0] = vec_x(lanes); pair[1] = vec_x(__builtin_prot3w(lanes));
    y = pair[0] * radius;
    x = pair[1] * radius;
    return vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0));
}

/* v made length long; zero stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* The direction at a right angle to v and to the vertical. */
static __inline__ void sideways(vu0_q *to, vu0_q v) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    *to = vu0_cross_xyz(up[0], v, up[0]);
}

/* The cross product of a and v. */
static __inline__ void cross_to(vu0_q *to, vu0_q v, vu0_q a) {
    s32 acc;

    *to = v;
    *to = vu0_cross_acc(*to, a, *to, acc);
}

/* A random step per frame between two speeds per second. */
static __inline__ f32 random_step(f32 low, f32 high) {
    return func_00472EB8(low * 0.020000001f, high * 0.020000001f);
}

/* Emits a jet of sparks: from the hero's hand while he is there, else from its fixed place, each a random bit off
 * the middle. side is read before it is set, as on the disc: only its w is left. */
void func_L01_0052F558(Params params, void *hero) {
    vu0_q side;
    vu0_q at;
    vu0_q place;
    s32 i;

    if (hero) {
        at = D_0023F910[0]->f10;
        at = vu0_add_xyz(at, vu0_scale_xyz(D_0023F910[0]->fE0, vu0_const_x(0x3ECCCCCD)));
    } else {
        at = vu0_pack(vu0_xy_const_pair(0x439DCB85, 0x43D4D852), vu0_zw_const(0x42FD23D7));
        at = vu0_add_xyz(at, vu0_pack(vu0_xy_const_pair(0xBDF5C28F, 0), vu0_zw_const(0xBEDC28F6)));
    }
    for (i = 0; i < params.count; i++) {
        vu0_q pos = at;
        vu0_q dir, way;
        f32 speed, pitch, yaw, size;
        s32 life;
        Particle *spark;

        /* FAKEMATCH: place is set again before it is read. Flow deletes the load, but the empty branch stays until
         * jump2 and ends the block, so neither scheduler moves the loads of params in front of the store of pos. */
        if (hero) {
            place = D_0023F910[0]->f10;
        }
        speed = random_step(params.f14, params.f18);
        pitch = func_004543B8(func_00472EB8(params.f4 * 0.017453292f, params.f4 * 0.017453292f));
        yaw = func_004543B8(func_00472EB8(params.fC * 0.017453292f, params.fC * 0.017453292f));
        way = func_004FF8C0(D_00223AD0, speed, yaw, pitch);
        dir = way;
        if (hero) {
            f32 radius = func_00472EB8(-0.15f, 0.15f);

            side = vu0_set_xyz(side, on_circle(func_00472F70(), radius));
            pos = vu0_add_xyz(pos, side);
        } else {
            vu0_q across, over;

            sideways(&across, way);
            cross_to(&over, across, way);
            {
                vu0_q first, second;

                /* FAKEMATCH: place holds the first offset and then the sum. With a variable for each, gcse reads the
                 * offset from the result of resized() and the copy that the disc keeps on the stack is gone. */
                place = resized(across, func_00472EB8(-0.2f, 0.2f));
                first = place;
                second = vu0_resize_copy(over, func_00472EB8(-0.05f, 0.05f));
                place = pos;
                place = vu0_add_xyz(place, first);
                pos = vu0_add_xyz(place, second);
            }
        }
        life = func_00472E70(17, 33);
        size = func_00472EB8(0.05f, 0.1f);
        spark = func_00495C00(&pos, &dir, life, 2, 0x80041028, 0x41028, size * 210000.0f, size * 0.5f * 210000.0f, 35.0f, 0);
        if (spark) {
            spark->f3 = 0x44;
            spark->f2 = *D_00298A58[35];
        }
    }
}
