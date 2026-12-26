/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 turn_axis;
    u8 pad104[4];
    f32 strafe_axis;
    f32 thrust_axis;
} Pad;

typedef struct {
    u8 pad0[0x3BA];
    s16 input_lock_timer;
    u8 pad3BC[0x2B44];
    Pad *pad;
    u8 pad2F04[0xC];
    s32 player_index;
} Player;

typedef struct {
    u8 pad0[0x2B8];
    Player *driver;
} Seat;

typedef struct {
    u8 pad0[0x170];
    Seat *vehicle;
    f32 pitch;
    u8 pad178[0x88];
    f32 f200;
    f32 f204;
    f32 right_flap_angle;
    u8 pad20C[4];
    f32 left_flap_angle;
    u8 pad214[4];
    f32 f218;
    f32 f21C;
    u8 pad220[0x80];
    vu0_q velocity;
    u8 pad2B0[4];
    f32 f2B4;
    u8 pad2B8[0xC];
    f32 f2C4;
    u8 pad2C8[8];
    f32 f2D0[4];
    u8 pad2E0[0x10];
    vu0_q right_flap_rotation;
    u8 pad300[0x30];
    vu0_q left_flap_rotation;
    u8 pad340[0x30];
    vu0_q f370;
    u8 pad380[0x30];
    vu0_q f3B0;
    u8 pad3C0[0x30];
    vu0_q f3F0;
    u8 pad400[0x30];
    vu0_q f430;
} HoverShipVars;

typedef struct {
    u8 pad0[0xAC];
    HoverShipVars *vars;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0xA8];
    u8 control_layouts[8];
} Settings;

extern Settings game_settings;
extern s32 camera_invert_yaw[][10];
extern f32 angle_add(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);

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
void hover_ship_animate_parts(Moby *moby) {
    HoverShipVars *vars = moby->vars;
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

    player = vars->vehicle->driver;
    if (player != NULL && player->input_lock_timer == 0) {
        pad = player->pad;
    }
    ahead = dot(&vars->velocity, &moby->fC0);
    speed = ahead > 0.0f ? ahead + ahead : 0.0f;
    if (player != NULL) {
        f32 sign;
        Player *driver;
        s32 mode;

        f = 0.0f;
        if (pad != NULL) {
            f = pad->strafe_axis;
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
            f = pad->thrust_axis;
        }
        if (f > 0.0f || f < 0.0f) {
            f32 d = vars->f2B4 * -18.0f;

            right += d;
            left += d;
        }
        driver = vars->vehicle->driver;
        mode = game_settings.control_layouts[driver->player_index];
        sign = 1.0f;
        if (camera_invert_yaw[mode][driver->player_index] != 0) {
            sign = -1.0f;
        }
        if (mode == 0) {
            sign = 1.0f;
        }
        if (pad != NULL) {
            f = pad->turn_axis * sign;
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
    math_approach(&vars->right_flap_angle, right, 0.029088823f);
    math_approach(&vars->left_flap_angle, left, 0.029088823f);
    vars->right_flap_rotation = vu0_turn_axis(1, vars->right_flap_angle, vf15);
    vars->left_flap_rotation = vu0_turn_axis(1, vars->left_flap_angle, vf15);
    if (pad != NULL) {
        turn = angle_add(vars->f2C4, vars->pitch) * -0.5f;
        if (speed > 0.0f) {
            turn *= 1.0f - speed;
        }
    } else {
        turn = 0.0f;
    }
    angle_spring_step(&vars->f2D0[1], &vars->f218, turn, 0.02f, 0.15f, 0.029088823f, 0);
    angle_spring_step(&vars->f2D0[2], &vars->f21C, -roll, 0.008f, 0.2f, 0.029088823f, 0);
    vars->f3B0 = vars->f370 = quat_of(vars->f2D0);
    if (pad != NULL) {
        turn = angle_add(vars->f2C4, vars->pitch) * -0.75f;
        if (speed > 0.0f) {
            turn *= 1.0f - speed;
        }
    } else {
        turn = 0.0f;
    }
    angle_spring_step(&vars->f200, &vars->f204, turn, 0.015f, 0.1f, 0.023271058f, 0);
    vars->f430 = vars->f3F0 = vu0_turn_axis_from(clear, 1, vars->f200, vf15);
}
