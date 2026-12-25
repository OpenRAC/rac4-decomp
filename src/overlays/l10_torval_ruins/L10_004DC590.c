/* cflags: @divpad -G16 -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

/* Number, spread and speed, colours and times (shortest, longest) of the smoke, then the same of the dust. */
s32 D_002222C8 = 6;
f32 D_002222CC = 0.1f;
f32 D_002222D0 = 0.050000004f;
f32 D_002222D4 = 0.083333336f;
f32 D_002222D8 = 0.20000002f;
f32 D_002222DC = 0.6f;
f32 D_002222E0 = 2.0f;
f32 D_002222E4 = 1.0f;
f32 D_002222E8 = 0.3f;
s32 D_002222EC = 0x8060FFFF;
s32 D_002222F0 = 0x806080FF;
s32 D_002222F4 = 0x606060;
s32 D_002222F8[3] = { 1, 2, 1 };
s32 D_00222308[3] = { 1, 8, 15 };
s32 D_00222314 = 0x17;
s32 D_00222318 = 6;
s32 D_0022231C = 8;
f32 D_00222320 = 50.0f;
f32 D_00222328 = 0.050000004f;
f32 D_0022232C = 0.20000002f;
f32 D_00222330 = 1.0f;
f32 D_00222334 = 0.00027777778f;
f32 D_00222338 = 2.0f;
f32 D_0022233C = 3.0f;
f32 D_00222340 = 0.1f;
s32 D_00222344 = 0x80505860;
s32 D_00222348 = 0xA0C0C0;
s32 D_00222350[3] = { 5, 60, 10 };
s32 D_00222360[3] = { 10, 60, 15 };
s32 D_0022236C = 0x17;

extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 color_mix(s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float(f32, f32, f32);
extern s32 func_L00_006093E8(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* Joins two vector halves into one quadword. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Sets the xyz of v to a horizontal vector of the given length at the given angle, with z 0. */
static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 heading[2];
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(heading[1] * length, heading[0] * length), vu0_pair_const_q(0, 0)));
}

/* Turns the xyz of v by a basis. */
static __inline__ void turn(vu0_q *v, const vu0_q *basis) {
    *v = vu0_turn_xyz(*v, basis);
}

/* Sets the z of a vector. */
static __inline__ void set_height(vu0_q *v, f32 height) {
    *v = vu0_set_z(*v, vu0_float_x(height));
}

/* Sets the w of a vector. */
static __inline__ void set_time(vu0_q *v, f32 time) {
    *v = vu0_set_w(*v, vu0_w_float(time));
}

/* Writes v scaled by the lanes of by. */
static __inline__ void scale(vu0_q *out, const vu0_q *v, vu0_q by) {
    *out = vu0_scale_xyz(*v, by);
}

/* Smoke below a hovering moby, spread over a disc in its own frame, and dust on the ground under it, which gets thicker and
 * faster the closer the moby is to it. height is that of the ground. */
void func_L10_004DC590(Moby *moby, f32 height) {
    vu0_q position;
    vu0_q velocity;
    vu0_q drag;
    vu0_q place;
    vu0_q drift;
    vu0_q slowing;
    vu0_q smoke_origin;
    vu0_q ground;
    f32 strength;
    s32 count;
    s32 i, j;

    smoke_origin = vu0_add_xyz(vu0_turn_xyz(pack(vu0_xy_const(0, 0), vu0_z_const(0xBF800000)), moby->basis), moby->position);
    ground = vu0_set_z(smoke_origin, vu0_float_x(height));
    for (j = 0; j < D_002222C8; j++) {
        s32 rise = rand_int(D_002222F8[0], D_00222308[0]);
        s32 stay = rand_int(D_002222F8[1], D_00222308[1]);
        s32 fall = rand_int(D_002222F8[2], D_00222308[2]);
        s32 color;
        f32 angle;

        rise += 5;
        stay += 20;
        fall += 40;
        angle = rand_angle();
        flat_direction(&position, angle, rand_range(0.0f, D_002222CC));
        position = vu0_add_xyz(position, smoke_origin);
        angle = rand_angle();
        flat_direction(&velocity, angle, rand_range(0.0f, D_002222D0));
        set_height(&velocity, -rand_range(D_002222D4, D_002222D8));
        set_time(&velocity, D_002222E0 + rand_range(0.0f, D_002222E8));
        scale(&drag, &velocity, vu0_load_x(D_002222DC));
        set_time(&drag, D_002222E4 + rand_range(0.0f, D_002222E8));
        color = color_mix(D_002222EC, D_002222F0, rand_range(0.0f, 1.0f));
        func_L00_006093E8(&position, &velocity, &drag, color, D_002222F4, rise, stay, fall,
                          rand_below(D_00222318) == 0 ? D_00222314 | 0x10000 : D_00222314);
    }
    strength = (D_00222320 - fabs_asm(vu0_lane_z(smoke_origin) - vu0_lane_z(ground))) / D_00222320;
    count = lerp_int(0, D_0022231C, strength);
    if (strength > 0.0f && strength < 1.0f) {
        for (i = 0; i < count; i++) {
            vu0_q *at = &place;
            vu0_q *way = &drift;
            vu0_q *slow;
            f32 angle, speed, size;
            s32 rise, stay, fall;

            rise = rand_int(D_00222350[0], D_00222360[0]);
            stay = (s32)(rand_range(D_00222350[1], D_00222360[1]) * strength) + 1;
            fall = rand_int(D_00222350[2], D_00222360[2]);
            place = ground;
            angle = rand_angle();
            speed = lerp_float(D_00222328, D_0022232C, strength + rand_range(-0.1f, 0.1f));
            flat_direction(&drift, angle, speed);
            turn(&drift, moby->basis);
            size = lerp_float(0.0f, D_00222338, strength);
            size += rand_range(0.0f, D_00222340);
            set_time(&drift, size);
            slow = &slowing;
            scale(slow, &drift, vu0_load_x(D_00222330));
            slowing = vu0_add_z(slowing, vu0_float_x(D_00222334 * (rise + stay + fall)));
            turn(&slowing, moby->basis);
            size = lerp_float(0.0f, D_0022233C, strength);
            size += rand_range(0.0f, D_00222340);
            set_time(&slowing, size);
            func_L00_006093E8(at, way, slow, D_00222344, D_00222348, rise, stay, fall, D_0022236C);
        }
    }
}
