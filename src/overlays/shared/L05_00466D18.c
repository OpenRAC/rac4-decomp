/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    u8 pad104[4];
    f32 f108;
    f32 f10C;
} Pad;

typedef struct {
    u8 pad0[0x3BA];
    s16 f3BA;
    u8 pad3BC[0x2B44];
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
} Player;

typedef struct {
    u8 pad0[0x2B8];
    Player *f2B8;
} Seat;

typedef struct {
    u8 pad0[0x170];
    Seat *f170;
    f32 f174;
    u8 pad178[0x88];
    f32 f200;
    f32 f204;
    f32 f208;
    u8 pad20C[4];
    f32 f210;
    u8 pad214[4];
    f32 f218;
    f32 f21C;
    u8 pad220[0x80];
    vu0_q f2A0;
    u8 pad2B0[4];
    f32 f2B4;
    u8 pad2B8[0xC];
    f32 f2C4;
    u8 pad2C8[8];
    f32 f2D0[4];
    u8 pad2E0[0x10];
    vu0_q f2F0;
    u8 pad300[0x30];
    vu0_q f330;
    u8 pad340[0x30];
    vu0_q f370;
    u8 pad380[0x30];
    vu0_q f3B0;
    u8 pad3C0[0x30];
    vu0_q f3F0;
    u8 pad400[0x30];
    vu0_q f430;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[8];
} Settings;

extern Settings D_00171D38;
extern s32 D_00171E78[][10];
extern f32 func_00453B10(f32, f32);
extern f32 func_004757A0(f32 *, f32, f32);
extern f32 func_00475D98(f32 *, f32 *, f32, f32, f32, f32, s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*a, *b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The quaternion of a turn about x, y and z. */
static __inline__ vu0_q quat_of(const f32 *rot) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;
    f32 a, b, c, d, x, y, z, w;

    vu0_sin_cos(rot[0] * 0.5f, sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(rot[1] * 0.5f, sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(rot[2] * 0.5f, sc, vf15);
    sz = sc[0];
    cz = sc[1];
    c = cx * sz;
    d = sx * cz;
    b = cx * cz;
    a = sx * sz;
    x = cy * d - sy * c;
    y = cy * a + sy * b;
    z = cy * c - sy * d;
    w = -(cy * b + sy * a);
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* Moves the vehicle's flaps, tail and nose towards the angles that the driver's sticks and the speed ask for. */
void func_L05_00466D18(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    Pad *pad = NULL;
    f32 left = 0.0f;
    f32 right = 0.0f;
    f32 roll = 0.0f;
    f32 speed;
    f32 ahead;
    f32 f;
    f32 m;
    f32 turn;
    s32 vf15;
    vu0_q clear;

    player = vars->f170->f2B8;
    if (player != NULL && player->f3BA == 0) {
        pad = player->f2F00;
    }
    ahead = dot(&vars->f2A0, &moby->fC0);
    speed = ahead > 0.0f ? ahead + ahead : 0.0f;
    if (player != NULL) {
        f32 sign;
        Player *driver;
        s32 mode;

        f = 0.0f;
        if (pad != NULL) {
            f = pad->f108;
        }
        m = fabs_asm(f);
        if (f > 0.0f) {
            right = m * -0.4f;
        } else if (f < 0.0f) {
            left = m * -0.4f;
        }
        roll = f * 0.2f;
        f = 0.0f;
        if (pad != NULL) {
            f = pad->f10C;
        }
        if (f > 0.0f || f < 0.0f) {
            f32 d = vars->f2B4 * -18.0f;

            right += d;
            left += d;
        }
        driver = vars->f170->f2B8;
        mode = D_00171D38.fA8[driver->f2F10];
        sign = 1.0f;
        if (D_00171E78[mode][driver->f2F10] != 0) {
            sign = -1.0f;
        }
        if (mode == 0) {
            sign = 1.0f;
        }
        if (pad != NULL) {
            f = pad->f100 * sign;
            m = fabs_asm(f);
        } else {
            f = 0.0f;
            m = f;
        }
        if (f > 0.0f) {
            right += m * -0.4f;
            left += m * 0.3f;
        } else if (f < 0.0f) {
            right += m * 0.3f;
            left += m * -0.4f;
        }
        right = right > 0.3f ? 0.3f : right;
        right = right < -0.4f ? -0.4f : right;
        left = left > 0.3f ? 0.3f : left;
        left = left < -0.4f ? -0.4f : left;
        roll -= f * 0.2f;
        roll = roll > 0.2f ? 0.2f : roll;
        roll = roll < -0.2f ? -0.2f : roll;
    }
    clear = vu0_clear();
    func_004757A0(&vars->f208, right, 0.029088823f);
    func_004757A0(&vars->f210, left, 0.029088823f);
    vars->f2F0 = vu0_turn_axis(1, vars->f208, vf15);
    vars->f330 = vu0_turn_axis(1, vars->f210, vf15);
    if (pad != NULL) {
        turn = func_00453B10(vars->f2C4, vars->f174) * -0.5f;
        if (speed > 0.0f) {
            turn *= 1.0f - speed;
        }
    } else {
        turn = 0.0f;
    }
    func_00475D98(&vars->f2D0[1], &vars->f218, turn, 0.02f, 0.15f, 0.029088823f, 0);
    func_00475D98(&vars->f2D0[2], &vars->f21C, -roll, 0.008f, 0.2f, 0.029088823f, 0);
    vars->f3B0 = vars->f370 = quat_of(vars->f2D0);
    if (pad != NULL) {
        turn = func_00453B10(vars->f2C4, vars->f174) * -0.75f;
        if (speed > 0.0f) {
            turn *= 1.0f - speed;
        }
    } else {
        turn = 0.0f;
    }
    func_00475D98(&vars->f200, &vars->f204, turn, 0.015f, 0.1f, 0.023271058f, 0);
    vars->f430 = vars->f3F0 = vu0_turn_axis_from(clear, 1, vars->f200, vf15);
}
