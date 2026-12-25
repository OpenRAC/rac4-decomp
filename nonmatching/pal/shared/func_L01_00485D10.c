/* cflags: @divpad -G16 -mvu0-use-vf0-vf5 */
/* PAL near miss. BYTES 41/1564 (39 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00485D10 nonmatching/pal/shared/func_L01_00485D10.c --diff */
#include "common.h"
#include "vu0.h"

/* What the object keeps for itself: the way it struck. */
typedef struct {
    vu0_q direction;
} Vars;

/* An object; age counts its frames. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x6A - 0x20];
    u16 age;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
} Moby;

/* Shortest and longest times of the two kinds of dust: how long they come up, stay and fade. */
s32 D_L01_00221B88[3] = { 1, 2, 1 };
s32 D_L01_00221B98[3] = { 1, 8, 15 };
s32 D_L01_00221BA8[3] = { 5, 30, 10 };
s32 D_L01_00221BB8[3] = { 10, 30, 20 };

/* A vector that is always in memory. */
typedef struct {
    vu0_q q;
} Vector;

/* The state that the random directions are made from. */
extern s32 D_00223220[2];

/* A colour between two others. */
extern s32 func_00454480(s32, s32, f32);

/* Random numbers: below a limit, between two whole numbers, between two floats, and an angle. */
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);

/* A value between two others by a fraction. */
extern s32 func_00475F88(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);

/* A vector of a length and two angles. */
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* Makes one particle: its place, speed and drag, two colours, its three times and its kind. */
extern void func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* Sets the w lane of a vector in place. */
static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* The unit vector square to the upright axis and a direction. */
static __inline__ void side_of(vu0_q *side, const vu0_q *direction) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    *side = vu0_cross_xyz(*direction, up[0], *direction);
    vu0_normalize(side);
}

/* The unit vector square to two others. */
static __inline__ void square_to(vu0_q *out, vu0_q a, const vu0_q *b) {
    *out = vu0_cross_xyz(*b, a, *b);
    vu0_normalize(out);
}

/* The dust of a landing blow: eight sparks behind the object, and a ring of dust round its direction that thins out over the
 * first eight frames. */
void func_L01_00485D10(Moby *moby) {
    Vars *vars = moby->vars;
    Vector velocity;
    Vector drag;
    vu0_q position;
    vu0_q across;
    vu0_q along;
    vu0_q spread;
    vu0_q slowing;
    f32 strength;
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 rise = (func_00472E70(D_L01_00221B88[0], D_L01_00221B98[0]) * 5 + 2) / 6;
        s32 stay = (func_00472E70(D_L01_00221B88[1], D_L01_00221B98[1]) * 5 + 2) / 6;
        s32 fall = (func_00472E70(D_L01_00221B88[2], D_L01_00221B98[2]) * 5 + 2) / 6;
        s32 color;
        f32 part = func_00472EB8(0.0f, 1.0f);
        f32 speed;
        f32 turn;

        position = vu0_add_apart_xyz(moby->position, vu0_scale_apart_xyz(vars->direction, vu0_float_x(part)));
        speed = func_00472EB8(0.0f, 2.0f) * 0.020000001f;
        turn = func_00472F70();
        velocity.q = func_004FF8C0(D_00223220, speed, turn, func_00472F70());
        velocity.q = vu0_add_apart_xyz(velocity.q, vu0_scale_apart_xyz(vars->direction, vu0_lit_x(-0.5f)));
        part = func_00472EB8(0.25f, 0.5f);
        set_w(&velocity.q, part);
        drag.q = vu0_add_apart_xyz(velocity.q, vu0_scale_apart_xyz(vars->direction, vu0_lit_x(0.5f)));
        set_w(&drag.q, vec_w(velocity.q) * 1.25f);
        color = func_00454480(0x8060FFFF, 0x806080FF, func_00472EB8(0.0f, 1.0f));
        func_L00_0060C1A0(&position, &velocity.q, &drag.q, color, 0x60606060, rise, stay, fall, func_00472E40(2) == 0 ? 0x10017 : 0x17);
    }
    strength = 1.0f - moby->age / 7.0f;
    strength = fmin_asm(strength, 1.0f);
    strength = fmax_asm(strength, 0.0f);
    if (strength > 0.0f) {
        vu0_q x, y;
        s32 count;
        s32 n;

        side_of(&across, &vars->direction);
        x = across;
        square_to(&along, x, &vars->direction);
        y = along;
        count = func_00475F88(0, 0x10, strength);
        for (n = 0; n < count; n++) {
            f32 pair[2];
            s32 rise = (func_00472E70(D_L01_00221BA8[0], D_L01_00221BB8[0]) * 5 + 2) / 6;
            s32 stay = (s32)((func_00472EB8(D_L01_00221BA8[1], D_L01_00221BB8[1]) * 5.0f + 2.0f) / 6.0f * strength) + 1;
            s32 fall = (func_00472E70(D_L01_00221BA8[2], D_L01_00221BB8[2]) * 5 + 2) / 6;
            f32 speed;
            vu0_q *out = &spread;
            vu0_q lanes;
            s32 vf15;

            lanes = vu0_call_c60(func_00472F70(), vf15);
            pair[0] = vec_x(lanes);
            pair[1] = vec_x(__builtin_prot3w(lanes));
            spread = vu0_add_apart_xyz(vu0_scale_apart_xyz(x, vu0_float_x(pair[0])), vu0_scale_apart_xyz(y, vu0_float_x(pair[1])));
            speed = func_00475FB0(0.0f, 2.0f, strength + func_00472EB8(-0.1f, 0.1f)) * 0.020000001f;
            spread = vu0_scale_apart_xyz(spread, vu0_float_x(speed));
            speed = func_00472EB8(0.25f, 0.5f);
            spread = vu0_set_w(spread, vu0_w_float(speed));
            slowing = vu0_scale_apart_xyz(spread, vu0_lit_x(0.3f));
            slowing = vu0_add_z(slowing, vu0_float_x((rise + stay + fall) * 0.0f));
            slowing = vu0_set_w(slowing, vu0_w_float(vec_w(spread) * 1.25f));
            func_L00_0060C1A0(&moby->position, out, &slowing, 0x80505860, 0x40A0C0C0, rise, stay, fall, 0x17);
        }
    }
}
