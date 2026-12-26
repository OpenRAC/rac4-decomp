/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 stick_x;
    f32 f104;
    f32 move_x;
    f32 move_y;
} Pad;

typedef struct {
    u8 pad0[0x3BA];
    s16 f3BA;
    u8 pad3BC[0x2B44];
    Pad *pad;
    u8 pad2F04[0xC];
    s32 index;
} Hero;

typedef struct {
    u8 pad0[0x2B8];
    Hero *hero;
} Status;

typedef struct {
    u8 pad0[0x170];
    Status *status;
    f32 heading;
    u8 pad178[0x88];
    f32 f200;
    f32 f204;
    f32 right_flap_angle;
    f32 f20C;
    f32 left_flap_angle;
    f32 f214;
    f32 f218;
    f32 f21C;
    u8 pad220[0x80];
    vu0_q velocity;
    u8 pad2B0[4];
    f32 f2B4;
    u8 pad2B8[0xC];
    f32 f2C4;
    u8 pad2C8[8];
    f32 angle[4];
    u8 pad2E0[0x10];
    vu0_q turn_2F0;
    u8 pad300[0x30];
    vu0_q turn_330;
    u8 pad340[0x30];
    vu0_q turn_370;
    u8 pad380[0x30];
    vu0_q turn_3B0;
    u8 pad3C0[0x30];
    vu0_q turn_3F0;
    u8 pad400[0x30];
    vu0_q turn_430;
} HoverShipVars;

typedef struct {
    u8 pad0[0xAC];
    HoverShipVars *vars;
    u8 padB0[0x10];
    vu0_q front;
} Moby;

typedef struct {
    u8 pad0[0xA8];
    u8 control_layouts[8];
} Settings;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern Settings game_settings;
extern s32 camera_invert_yaw[][10];
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_add_pal(f32 angle, f32 change);
extern f32 angle_spring_step(f32 *position, f32 *velocity, f32 target, f32 acceleration, f32 damping, f32 limit, s32 mode);

/* A vector of four floats. */
static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* The quaternion of three turns, about x, y and z. */
static __inline__ vu0_q euler_quat(const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    vu0_sin_cos(angle[0] * 0.5f, sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1] * 0.5f, sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2] * 0.5f, sc, vf15);
    sz = sc[0];
    cz = sc[1];
    cxsz = cx * sz;
    sxcz = sx * cz;
    cxcz = cx * cz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

/* The quaternion of a turn about one axis; vf15 is the one of the caller. */
static __inline__ vu0_q axis_turn(s32 axis, f32 angle, s32 *vf15) {
    return vu0_turn_axis(axis, angle, *vf15);
}

/* Sets the turns of a vehicle's parts. The driver's sticks tilt the left and the right part and lean the body; the body and the
 * last part also follow the difference of the two headings, less so the faster the vehicle goes forward. */
void hover_ship_animate_parts(Moby *moby) {
    HoverShipVars *vars = moby->vars;
    Hero *hero = vars->status->hero;
    Pad *pad = NULL;
    f32 left = 0.0f;
    f32 right = 0.0f;
    f32 lean = 0.0f;
    f32 speed;
    f32 turn;
    s32 vf15;

    if (hero && hero->f3BA == 0) {
        pad = hero->pad;
    }
    speed = vu0_stored_x(vu0_dot_xyz(vars->velocity, moby->front));
    if (speed > 0.0f) {
        f32 top = 0.6f;

        speed /= top;
    } else {
        speed = 0.0f;
    }
    if (hero) {
        f32 stick, size, sign;
        s32 index, set;

        stick = pad ? pad->move_x : 0.0f;
        size = fabs_asm(stick);
        if (stick > 0.0f) {
            left = size * -0.4f;
        } else if (stick < 0.0f) {
            right = size * -0.4f;
        }
        lean = stick * 0.2f;
        stick = pad ? pad->move_y : 0.0f;
        if (stick > 0.0f || stick < 0.0f) {
            left += vars->f2B4 * -18.0f;
            right += vars->f2B4 * -18.0f;
        }
        index = vars->status->hero->index;
        set = game_settings.control_layouts[index];
        sign = 1.0f;
        if (camera_invert_yaw[set][index] != 0) {
            sign = -1.0f;
        }
        if (set == 0) {
            sign = 1.0f;
        }
        if (pad) {
            stick = pad->stick_x * sign;
            size = fabs_asm(stick);
        } else {
            stick = 0.0f;
            size = 0.0f;
        }
        if (stick > 0.0f) {
            left += size * -0.4f;
            right += size * 0.3f;
        } else if (stick < 0.0f) {
            left += size * 0.3f;
            right += size * -0.4f;
        }
        left = MAX(MIN(left, 0.3f), -0.4f);
        right = MAX(MIN(right, 0.3f), -0.4f);
        lean = MAX(MIN(lean - stick * 0.2f, 0.2f), -0.2f);
    }
    math_approach(&vars->right_flap_angle, left, 0.03490659f);
    math_approach(&vars->left_flap_angle, right, 0.03490659f);
    vars->turn_2F0 = axis_turn(1, vars->right_flap_angle, &vf15);
    vars->turn_330 = axis_turn(1, vars->left_flap_angle, &vf15);
    if (pad) {
        turn = angle_add_pal(vars->f2C4, vars->heading) * -0.5f;
        if (speed > 0.0f) {
            turn *= 1.0f - speed;
        }
    } else {
        turn = 0.0f;
    }
    angle_spring_step(&vars->angle[1], &vars->f218, turn, 0.028800001f, 0.21600002f, 0.03490659f, 0);
    angle_spring_step(&vars->angle[2], &vars->f21C, -lean, 0.011520001f, 0.28800002f, 0.03490659f, 0);
    vars->turn_3B0 = vars->turn_370 = euler_quat(vars->angle);
    if (pad) {
        turn = angle_add_pal(vars->f2C4, vars->heading) * -0.75f;
        if (speed > 0.0f) {
            turn *= 1.0f - speed;
        }
    } else {
        turn = 0.0f;
    }
    angle_spring_step(&vars->f200, &vars->f204, turn, 0.0216f, 0.14400001f, 0.02792527f, 0);
    vars->turn_430 = vars->turn_3F0 = axis_turn(1, vars->f200, &vf15);
}
