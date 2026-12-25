/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. BYTES 50/1132 (46 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0044A4D0 nonmatching/pal/shared/func_L01_0044A4D0.c --diff */
#include "common.h"
#include "vu0.h"

/* An object: where it is and the axes it is turned by. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q axes[3];
} Moby;

/* What a puff of smoke keeps for itself. */
typedef struct {
    u8 pad00[4];
    s32 kind;
    u8 pad08[2];
    u8 alpha;
    u8 time;
} SmokeData;

/* A puff of smoke. */
typedef struct {
    u8 pad00[2];
    u8 texture;
    u8 blend;
    s32 color;
    u8 pad08;
    u8 kind;
    s16 life;
    u8 pad0C[0x14];
    SmokeData data;
    u8 pad2C[4];
    vu0_q speed;
} Smoke;

/* The camera; D_L00_0022CAC0[0] is where it stands. */
extern vu0_q D_L00_0022CAC0[];

/* The state that the random directions are made from. */
extern s32 D_00223220[2];

/* The textures of the effects, one entry a kind. */
extern u8 *D_00298A58[];

extern f32 func_00454208(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_00472E70(s32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Smoke *func_00492E68(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

/* The angle on the ground from one point to another. */
static __inline__ f32 yaw_to(const vu0_q *from, vu0_q to) {
    return func_00454208(vec_x(to) - vec_x(*from), vec_y(to) - vec_y(*from));
}

/* The z axis, the one that the four puffs are spread around. */
static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_xy_const(0, 0);
    vu0_q zw = vu0_z_const(0x3F800000);

    return vu0_join(xy, zw);
}

/* A slow drift upwards. */
static __inline__ vu0_q drift(void) {
    vu0_q xy = vu0_xy_const(0, 0);
    vu0_q zw = vu0_z_const(0x3D4CCCCD);

    return vu0_join(xy, zw);
}

/*
 * A point by the axes of an object, and then around another axis. The first
 * turn is stored in *out before the second one starts; both of them and the
 * length of the axis share one accumulator.
 *
 * vu0_clear_here, not vu0_clear: the spill slots follow the hash of the shared
 * values (GCSE). The disc's order is &quat, clear, 1.2f, &speed, -0.7f, ones;
 * the .gcse dump has 109 entries here, and &quat is 9, &speed 41, ones 46.
 * vu0_clear is always 47, behind them all. The macro and the two constants of
 * side_point take the lines of their use: clear at 98 to 128, 1.2f at 82 to
 * 112, -0.7f at 106 to 109. Check the slots again when a line above moves.
 */
static __inline__ void turn_both(vu0_q *out, const vu0_q *m, vu0_q axis, f32 angle) {
    vu0_q quat, unit, turned, in, lanes;
    vu0_q *to = &quat;
    s32 acc, vf15;

    turned = vu0_turn_acc(*out, m, acc);
    *out = turned;
    in = vu0_copy(turned);
    unit = axis;
    vu0_normalize_sum(&unit, vu0_sum_acc(vu0_mul(unit, unit), vu0_ones(), acc));
    lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *to = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear_here(), lanes);
    *out = vu0_spin_back(in, vu0_scale_root2(quat));
}

/* A point on the side of an object of a size, with the w that it has. */
static __inline__ void side_point(vu0_q *out, f32 size) {
    f32 side;

    *out = vu0_set_x(*out, vu0_const_x(0x3F99999A));
    side = func_00472F10(size * -0.8f, size * 0.8f);
    *out = vu0_set_y(*out, vu0_float_x(side));
    *out = vu0_set_z(*out, vu0_const_x(0xBF333333));
}

/* FAKEMATCH: the disc saves $fp, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_0044A4D0(Moby *moby, f32 size) __attribute__((register_precision(fp, 128)));

/*
 * Throws four puffs of smoke from the sides of an object towards the camera.
 * place is read before it is set, as on the disc (lqc2 of its slot in front of
 * the first vaddx): each lane is put in by itself, and its w is what was there.
 */
void func_L01_0044A4D0(Moby *moby, f32 size) {
    vu0_q center;
    vu0_q place, speed, away;
    s32 i;

    center = moby->position;
    for (i = 0; i < 4; i++) {
        s32 turn = 1;
        f32 yaw = yaw_to(&center, D_L00_0022CAC0[0]);
        f32 force, pitch;
        s32 time;
        Smoke *smoke;

        side_point(&place, size);
        turn_both(&place, moby->axes, up_axis(), (f32)i * 1.5707964f);
        place = vu0_add(place, center);

        /* Away from the camera, and a little up. */
        force = func_00472EB8(size * 0.5f * 0.020000001f, size * 0.020000001f);
        pitch = func_00472F10(0.0f, 1.3962634f);
        yaw = func_00454328(yaw, func_00472F10(0.0f, 1.5707964f));
        away = func_004FF8C0(D_00223220, force, yaw, pitch);
        speed = away;
        speed = vu0_add_xyz(speed, drift());
        turn = -turn;
        smoke = func_00492E68(&place, 0.0f, 1.0f, 1.01f, size * 0.5f * 210000.0f, turn, &speed, 0x307F7F7F, 0);
        if (smoke != 0) {
            SmokeData *data;

            smoke->color = 0x40404040;
            smoke->blend = 0x48;
            smoke->kind = 0x34;
            smoke->life = (func_00472E70(0x14, 0x28) * 5 + 2) / 6;
            data = &smoke->data;
            time = (func_00472E70(1, 10) * 5 + 2) / 6;
            smoke->speed = vu0_set_w(smoke->speed, vu0_w_float((f32)time));
            data->kind = 3;
            data->alpha = 0x7F;
            data->time = smoke->life;
            smoke->texture = *D_00298A58[0x5B];
        }
    }
}
