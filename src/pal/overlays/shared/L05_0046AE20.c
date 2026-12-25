/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x67];
    u8 kind;
} Ground;

typedef struct {
    u8 pad000[0x2B0];
    Ground *ground;
    u8 pad2B4[0x34];
    f32 speed;
} Body;

typedef struct {
    u8 pad000[0x170];
    Body *body;
    u8 pad174[0xB8];
    f32 groundZ;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x3140];
} Player;

s32 D_L05_00221880 = 5;
extern s32 D_L05_00221884[2];
extern s32 D_L05_00221888[2];
s32 D_L05_00221890 = 10;
extern s32 D_L05_00221894[2];
extern s32 D_L05_00221898[2];
extern Player D_00339500[];
extern s32 *D_0021DE2C;

extern s32 func_00475F88(s32, s32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ f32 frames_50(f32 n) {
    f32 full;

    return (n * 5.0f + 2.0f) / (full = 6.0f);
}

/* The vector of two pairs of lanes. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* x, or 0 if it is negative. */
static __inline__ f32 at_least_0(f32 x) {
    return x > 0.0f ? x : 0.0f;
}

/* How far x is on the way from low to high. */
static __inline__ f32 fraction(f32 x, f32 low, f32 high) {
    return (x - low) / (high - low);
}

/* How near a height is to the ground: 1 on it, 0 at the range. */
static __inline__ f32 lowness(f32 height, f32 range) {
    return (range - at_least_0(height)) / range;
}

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

/* The square of the distance from a point to the nearest player. */
static __inline__ f32 nearest_player(vu0_q point) {
    f32 best = 10000.0f;
    Player *player;
    s32 i;

    for (i = 0, player = &D_00339500[0]; i < *D_0021DE2C; player = &D_00339500[++i]) {
        f32 distance = distance2(player->position, point);

        if (distance < best) {
            best = distance;
        }
    }
    return best;
}

/* Dust on the ground under a hovering vehicle, except on four kinds of ground; the lower it hovers and the nearer a player
 * is, the more and the faster. velocity is read before it is set, as on the disc: only its w is left, and that is set next. */
void func_L05_0046AE20(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->body;
    vu0_q ground;
    f32 distance;
    f32 fade;
    f32 low;
    f32 strength;
    s32 count;
    s32 i;

    if (body->speed <= 0.0f) {
        return;
    }
    if (body->ground->kind == 7 || body->ground->kind == 8 || body->ground->kind == 10 || body->ground->kind == 11) {
        return;
    }
    ground = vu0_add_xyz(vu0_set_z(moby->position, vu0_load_x(vars->groundZ)), pack(vu0_xy_const(0, 0), vu0_z_const(0x3E800000)));
    distance = nearest_player(ground);
    if (distance > 4096.0f) {
        return;
    }
    distance = sqrt_asm(distance);
    if (distance < 40.0f) {
        fade = 1.0f;
    } else {
        fade = 1.0f - fraction(distance, 40.0f, 64.0f);
    }
    low = lowness(vu0_lane_z(moby->position) - vars->groundZ - 2.0f, 6.0f) * 0.5f;
    strength = low * fade;
    if (strength < 0.0f) {
        return;
    }
    strength = strength < 1.0f ? strength : 1.0f;
    count = func_00475F88(0, 10, strength);
    for (i = 0; i < count; i++) {
        f32 heading[2];
        vu0_q velocity;
        vu0_q drag;
        s32 rise = (func_00472E70(D_L05_00221880, D_L05_00221890) * 5 + 2) / 6;
        s32 stay = (s32)(frames_50(func_00472EB8(D_L05_00221884[0], D_L05_00221894[0])) * strength) + 1;
        s32 fall = (func_00472E70(D_L05_00221888[0], D_L05_00221898[0]) * 5 + 2) / 6;
        vu0_q *way = &velocity;
        vu0_q *slowing = &drag;
        vu0_q lanes;
        f32 angle;
        f32 speed;
        f32 size;
        s32 vf15;

        angle = func_00472F70();
        speed = func_00475FB0(0.060000002f, 0.15f, strength + func_00472EB8(-0.1f, 0.1f));
        lanes = vu0_call_c60(angle, vf15);
        heading[0] = vec_x(lanes);
        heading[1] = vec_x(__builtin_prot3w(lanes));
        velocity = vu0_set_xyz(velocity, vu0_join(vu0_quad_floats(heading[1] * speed, heading[0] * speed), vu0_pair_const_q(0, 0)));
        size = func_00475FB0(0.0f, 1.0f, strength);
        size += func_00472EB8(0.0f, 0.5f);
        velocity = vu0_set_w(velocity, vu0_w_float(size));
        drag = vu0_scale_xyz(velocity, vu0_lit_x(0.5f));
        drag = vu0_add_z(drag, vu0_float_x((rise + stay + fall) * 0.0006f));
        size = func_00475FB0(0.0f, 1.5f, strength);
        size += func_00472EB8(0.0f, 0.5f);
        drag = vu0_set_w(drag, vu0_w_float(size));
        func_L00_0060C1A0(&ground, way, slowing, 0x50606870, 0x30A0C0C0, rise, stay, fall, 0x17);
    }
}
