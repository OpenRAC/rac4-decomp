/* cflags: @divpad -G16 -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

/* Number, spread and speed, colours and times (shortest, longest) of the smoke, then the same of the dust. */
s32 D_00222378 = 6;
f32 D_0022237C = 0.1f;
f32 D_L10_00222380 = 0.060000002f;
f32 D_00222384 = 0.10000001f;
f32 D_00222388 = 0.24000001f;
f32 D_0022238C = 0.6f;
f32 D_00222390 = 2.0f;
f32 D_00222394 = 1.0f;
f32 D_00222398 = 0.3f;
s32 D_0022239C = 0x8060FFFF;
s32 D_002223A0 = 0x806080FF;
s32 D_002223A4 = 0x606060;
s32 D_002223A8[3] = { 1, 2, 1 };
s32 D_002223B8[3] = { 1, 8, 15 };
s32 D_002223C4 = 0x17;
s32 D_002223C8 = 6;
s32 D_002223CC = 8;
f32 D_002223D0 = 50.0f;
f32 D_002223D8 = 0.060000002f;
f32 D_002223DC = 0.24000001f;
f32 D_002223E0 = 1.0f;
f32 D_002223E4 = 0.00040000002f;
f32 D_002223E8 = 2.0f;
f32 D_002223EC = 3.0f;
f32 D_002223F0 = 0.1f;
s32 D_002223F4 = 0x80505860;
s32 D_002223F8 = 0xA0C0C0;
s32 D_00222400[3] = { 5, 60, 10 };
s32 D_00222410[3] = { 10, 60, 15 };
s32 D_0022241C = 0x17;

extern f32 func_00472F70(void);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern s32 func_00454480(s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern s32 func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ f32 frames_50(f32 n) {
    return (n * 5.0f + 2.0f) / 6.0f;
}

static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 heading[2];
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(heading[1] * length, heading[0] * length), vu0_pair_const_q(0, 0)));
}

static __inline__ void turn(vu0_q *v, const vu0_q *basis) {
    *v = vu0_turn_xyz(*v, basis);
}

static __inline__ void set_height(vu0_q *v, f32 height) {
    *v = vu0_set_z(*v, vu0_float_x(height));
}

static __inline__ void set_time(vu0_q *v, f32 time) {
    *v = vu0_set_w(*v, vu0_w_float(time));
}

static __inline__ void scale(vu0_q *out, const vu0_q *v, vu0_q by) {
    *out = vu0_scale_xyz(*v, by);
}

/* Smoke below a hovering moby, spread over a disc in its own frame, and dust on the ground under it, which gets thicker and
 * faster the closer the moby is to it. height is that of the ground. */
void func_L10_004DE118(Moby *moby, f32 height) {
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
    for (j = 0; j < D_00222378; j++) {
        s32 rise = (func_00472E70(D_002223A8[0], D_002223B8[0]) * 5 + 2) / 6;
        s32 stay = (func_00472E70(D_002223A8[1], D_002223B8[1]) * 5 + 2) / 6;
        s32 fall = (func_00472E70(D_002223A8[2], D_002223B8[2]) * 5 + 2) / 6;
        s32 color;
        f32 angle;

        rise += 5;
        stay += 20;
        fall += 40;
        angle = func_00472F70();
        flat_direction(&position, angle, func_00472EB8(0.0f, D_0022237C));
        position = vu0_add_xyz(position, smoke_origin);
        angle = func_00472F70();
        flat_direction(&velocity, angle, func_00472EB8(0.0f, D_L10_00222380));
        set_height(&velocity, -func_00472EB8(D_00222384, D_00222388));
        set_time(&velocity, D_00222390 + func_00472EB8(0.0f, D_00222398));
        scale(&drag, &velocity, vu0_load_x(D_0022238C));
        set_time(&drag, D_00222394 + func_00472EB8(0.0f, D_00222398));
        color = func_00454480(D_0022239C, D_002223A0, func_00472EB8(0.0f, 1.0f));
        func_L00_0060C1A0(&position, &velocity, &drag, color, D_002223A4, rise, stay, fall,
                          func_00472E40(D_002223C8) == 0 ? D_002223C4 | 0x10000 : D_002223C4);
    }
    strength = (D_002223D0 - fabs_asm(vu0_lane_z(smoke_origin) - vu0_lane_z(ground))) / D_002223D0;
    count = lerp_int(0, D_002223CC, strength);
    if (strength > 0.0f && strength < 1.0f) {
        for (i = 0; i < count; i++) {
            vu0_q *at, *way, *slow;
            f32 angle, speed, size;
            s32 rise, stay, fall;

            rise = (func_00472E70(D_00222400[0], D_00222410[0]) * 5 + 2) / 6;
            stay = (s32)(frames_50(func_00472EB8(D_00222400[1], D_00222410[1])) * strength) + 1;
            fall = (func_00472E70(D_00222400[2], D_00222410[2]) * 5 + 2) / 6;
            at = &place;
            way = &drift;
            place = ground;
            angle = func_00472F70();
            speed = func_00475FB0(D_002223D8, D_002223DC, strength + func_00472EB8(-0.1f, 0.1f));
            flat_direction(&drift, angle, speed);
            turn(&drift, moby->basis);
            size = func_00475FB0(0.0f, D_002223E8, strength);
            size += func_00472EB8(0.0f, D_002223F0);
            set_time(&drift, size);
            slow = &slowing;
            scale(slow, &drift, vu0_load_x(D_002223E0));
            slowing = vu0_add_z(slowing, vu0_float_x(D_002223E4 * (rise + stay + fall)));
            turn(&slowing, moby->basis);
            size = func_00475FB0(0.0f, D_002223EC, strength);
            size += func_00472EB8(0.0f, D_002223F0);
            set_time(&slowing, size);
            func_L00_0060C1A0(at, way, slow, D_002223F4, D_002223F8, rise, stay, fall, D_0022241C);
        }
    }
}
