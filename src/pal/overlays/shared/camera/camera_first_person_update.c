/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x12];
    u8 f12;
} RideVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    RideVars *vars;
} Moby;

typedef struct {
    u8 pad0000[0x22F0];
    Moby *f22F0;
    u8 pad22F4[0x2318 - 0x22F4];
    s32 f2318;
    u8 pad231C[0x25CC - 0x231C];
    s32 f25CC;
    u8 pad25D0[0x2ECE - 0x25D0];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
} Hero;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    f32 yaw;
    f32 yaw_speed;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 pitch;
    f32 pitch_speed;
    f32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    u8 pad7C[4];
    s32 f80;
    s16 f84;
    s16 f86;
    f32 f88;
    Moby *target;
    u8 pad90[0x10];
    vu0_q fA0;
    f32 fB0;
    f32 pitch_max;
    f32 pitch_min;
    u8 padBC[4];
    vu0_q velocity;
    u8 padD0[0x10];
    u16 flags;
    u8 padE2[6];
    vu0_q *frame;
    vu0_q *last_frame;
    vu0_q view;
    u8 pad100[0x30];
    Hero *hero;
    f32 f134;
    s32 player;
} FirstPersonCamera;

typedef struct {
    u8 pad00[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
} Pad;

extern s32 timer_tick_short(s16 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern void func_00458708(FirstPersonCamera *, vu0_q, vu0_q);
extern f32 func_00475FB0(f32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern f32 func_L00_005C2FE0(FirstPersonCamera *);
extern s32 camera_turn_is_toward_target(FirstPersonCamera *, f32);
extern void func_L00_005C4A30(FirstPersonCamera *, s32);
typedef struct {
    f32 value;
} FloatSetting;

f32 D_L00_0021E650 = 12.0f;
f32 D_L00_0021E654 = 4.0f;
f32 D_0021ED7C = 0.4f;
FloatSetting D_L00_0021E660 = {0.0f};
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern s32 camera_turn_speed_setting[][10];
typedef struct {
    s32 value;
} Setting;
extern Setting is_multiplayer;
extern s32 D_00223220;

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ s32 longer(vu0_q v, f32 limit) {
    s32 result = limit < length_xyz(v);

    return (u8)result;
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ s32 is_slowed(Hero *hero) {
    s32 slowed = 0;

    if (hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f2ECE != 0 || hero->f2ED0 != 0) {
        slowed = 1;
    }
    return (u8)slowed;
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Three angles to a basis that is a matrix on the stack. Rows go through make_row (three floats in, one quadword out).
 * Written straight into vu0_join as in euler.h, the zero lanes are shared wrongly: func_L05_004A0440 is 4 bytes short.
 * For a matrix behind a pointer or in an object keep euler.h / euler_part.h: there make_row is 3 words worse (func_L01_0048AA08).
 * Exact: func_L05_004A0440, func_L01_004DD4D8. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Updates the first-person camera from the right stick using the player's speed and inversion
   settings, adds turn assist and a pull toward the locked target, then builds its basis at the
   eye position. */
void camera_first_person_update(FirstPersonCamera *camera, Pad *pad, vu0_q *eye, vu0_q *velocity, vu0_q *up, s32 profile_override, s32 input_locked, f32 zoom_rate) {
    s32 profile;
    f32 speed_scale;
    f32 stick_x, stick_y;
    f32 raw_stick_x;
    f32 yaw_goal, pitch_goal;
    f32 yaw_step, pitch_step;
    Moby *target;

    func_00476080(&camera->f134, zoom_rate * D_0021ED7C, 0.040000003f);
    if (profile_override == -1) {
        if (length_xyz(camera->velocity) != 0.0f) {
            profile = 1;
        } else {
            profile = 2;
        }
    } else {
        profile = profile_override;
    }
    speed_scale = ratio(func_L00_005C2FE0(camera), 1.1100293f);
    speed_scale *= func_00475FB0(0.25f, 1.25f, (f32)camera_turn_speed_setting[profile][camera->player] * 0.015625f);
    if (camera->hero != 0) {
        if (camera->hero->f2318 == 5 && is_slowed(camera->hero)) {
            speed_scale *= 0.4f;
        }
    }
    func_L00_005C4A30(camera, length_xyz(camera->velocity) == 0.0f);
    timer_tick_short(&camera->f86);
    if (camera->frame != 0 && !(camera->flags & 2)) {
        camera->view = vu0_turn(camera->view, camera->last_frame);
        camera->yaw = func_00454208(vec_x(camera->view), vec_y(camera->view));
        camera->pitch = -func_00454208(length_xy(camera->view), vu0_lane_z(camera->view));
    }
    if (input_locked) {
        stick_x = stick_y = 0.0f;
    } else {
        stick_x = -pad->f100;
        stick_y = pad->f104;
        if (camera->flags & 1) {
            if (fabs_asm(stick_y) < fabs_asm(pad->f10C)) {
                stick_y = pad->f10C;
            }
            if (fabs_asm(stick_x) < fabs_asm(pad->f108)) {
                stick_x = -pad->f108;
            }
        }
        if (camera_invert_pitch[profile][camera->player] != 0) {
            stick_y = -stick_y;
        }
        if (!(camera->flags & 8) && camera_invert_yaw[profile][camera->player] != 0) {
            stick_x = -stick_x;
        }
    }
    raw_stick_x = stick_x;
    if (camera->f86 != 0 && fabs_asm(stick_x) < fabs_asm(camera->f88)) {
        if (camera_turn_is_toward_target(camera, camera->yaw_speed) != 0) {
            stick_x = camera->f88;
        } else {
            camera->f86 = 0;
        }
    }
    D_L00_0021E660.value = fabs_asm(stick_x);
    switch (camera->f80) {
    case 1:
        if (fabs_asm(stick_x) <= 0.99f) {
            camera->f80 = 0;
        }
        break;
    case 0:
        if (0.99f < fabs_asm(stick_x)) {
            if (camera->f84 > 0) {
                camera->f80 = 1;
            } else {
                camera->f84++;
            }
        } else {
            camera->f84 = 0;
        }
        break;
    }
    if (0.85f <= fabs_asm(raw_stick_x)) {
        if (camera_turn_is_toward_target(camera, stick_x) != 0) {
            camera->f88 = stick_x;
            camera->f86 = 6;
        }
    } else if (camera->f86 != 0) {
        if (camera_turn_is_toward_target(camera, camera->yaw_speed) == 0) {
            camera->f86 = 0;
        }
    }
    switch (camera->f80) {
    case 1: {
        f32 sign = -1.0f;

        if (0.0f < stick_x) {
            sign = 1.0f;
        }
        stick_x = sign;
        yaw_goal = camera->f48 * stick_x;
        target = camera->target;
        yaw_step = camera->f50;
        if (target != 0) {
            yaw_step *= 0.333f;
            if ((camera->yaw_speed < 0.0f && 0.0f < stick_x) || (0.0f < camera->yaw_speed && stick_x < 0.0f)) {
                yaw_goal = 0.0f;
            }
        }
        break;
    }
    case 0:
    default:
        yaw_goal = camera->f4C * stick_x;
        target = camera->target;
        yaw_step = camera->f54 * fabs_asm(stick_x);
        if (fabs_asm(raw_stick_x) < fabs_asm(stick_x)) {
            yaw_step += yaw_step;
        }
        break;
    }
    pitch_goal = camera->f68 * stick_y;
    pitch_step = camera->f6C * fabs_asm(stick_y);
    yaw_step *= speed_scale;
    pitch_goal *= speed_scale;
    yaw_goal *= speed_scale;
    pitch_step *= speed_scale;
    if (camera->fB0 != 0.0f) {
        f32 goal = camera->f80 == 0 ? camera->f5C : camera->f58;
        f32 limit;

        goal = yaw_goal * (1.0f - goal * camera->fB0);
        limit = fabs_asm(goal);
        yaw_goal = smaller(yaw_goal, limit);
        yaw_goal = larger(yaw_goal, -limit);
        goal = pitch_goal * (1.0f - camera->f70 * camera->fB0);
        limit = fabs_asm(goal);
        pitch_goal = smaller(pitch_goal, limit);
        pitch_goal = larger(pitch_goal, -limit);
    }
    if (fabs_asm(raw_stick_x) < 0.85f && camera->f86 != 0) {
        f32 angle;
        f32 next;

        if (target == 0) {
            goto apply;
        }
        angle = func_00454370(func_00454208(vec_x(target->position) - vec_x(*eye), vec_y(target->position) - vec_y(*eye)),
                              camera->yaw);
        next = camera->yaw_speed;
        func_00476080(&next, yaw_goal, yaw_step);
        next = smaller(next, yaw_goal);
        next = larger(next, -yaw_goal);
        if (fabs_asm(angle) < fabs_asm(next)) {
            camera->f86 = 0;
            yaw_goal = angle;
        }
    }
    if (camera->target != 0 && camera->f80 != 1) {
        s32 riding = 0;

        if (camera->hero != 0 && camera->hero->f2318 == 0xD) {
            riding = camera->hero->f22F0->vars->f12 ? 1 : riding;
        }

        if (riding || (!(camera->flags & 0x20)
            && !(pad->f100 == 0.0f && pad->f104 == 0.0f && pad->f108 == 0.0f && pad->f10C == 0.0f))) {
            vu0_q offset = vu0_sub_xyz(*velocity, camera->fA0);
            vu0_q drift = offset;
            f32 limit, strength, distance, pull, lift, climb;

            if (riding) {
                limit = 0.24000001f;
                strength = 1.53f;
            } else if (is_multiplayer.value == 1) {
                limit = 0.080000006f;
                strength = 0.5f;
            } else {
                limit = 0.16000001f;
                strength = 1.0f;
                if (camera->flags & 0x20) {
                    strength = 0.5f;
                }
            }
            if (longer(offset, limit)) {
                drift = vu0_resize_at(&offset, limit);
            }
            distance = length_xyz(vu0_sub_xyz(*eye, camera->target->position));
            pull = -(dot(drift, camera->basis[1]) / distance) * camera->f74 * camera->fB0 * strength;
            if (!riding) {
                if (is_multiplayer.value == 1) {
                    pull = smaller(pull, 0.015707964f);
                    pull = larger(pull, -0.015707964f);
                } else {
                    pull = smaller(pull, 0.03141593f);
                    pull = larger(pull, -0.03141593f);
                }
            }
            yaw_step += fabs_asm(pull);
            lift = camera->f78;
            yaw_goal += pull;
            if (distance < D_L00_0021E650 && !riding) {
                lift *= larger((distance - D_L00_0021E654) / (D_L00_0021E650 - D_L00_0021E654), 0.0f);
            }
            if (riding) {
                f32 divisor = 3.0f; strength = strength / divisor;
            }
            climb = dot(drift, camera->basis[2]) / distance * lift * camera->fB0 * strength;
            pitch_step += fabs_asm(climb);
            pitch_goal += climb;
        }
    }
apply:
    if (fabs_asm(pitch_goal) < fabs_asm(camera->pitch_speed)) {
        camera->pitch_speed = pitch_goal;
    } else {
        func_00476080(&camera->pitch_speed, pitch_goal, pitch_step);
    }
    if (fabs_asm(yaw_goal) < fabs_asm(camera->yaw_speed)) {
        camera->yaw_speed = yaw_goal;
    } else {
        func_00476080(&camera->yaw_speed, yaw_goal, yaw_step);
    }
    camera->pitch = func_00454328(camera->pitch, camera->pitch_speed);
    camera->yaw = func_00454328(camera->yaw, camera->yaw_speed);
    camera->pitch = larger(smaller(camera->pitch, camera->pitch_max), camera->pitch_min);
    camera->view = func_004FF8C0(&D_00223220, 1.0f, camera->yaw, -camera->pitch);
    if (camera->frame != 0 && !(camera->flags & 2)) {
        vu0_q side;
        vu0_q view = vu0_turn(camera->view, camera->frame);

        camera->view = view;
        side = cross(camera->frame[2], view);
        vu0_normalize(&side);
        camera->basis[0] = view;
        camera->basis[1] = side;
        camera->basis[2] = cross(view, side);
    } else {
        f32 angle[4];

        angle[0] = 0.0f;
        angle[1] = camera->pitch;
        angle[2] = camera->yaw;
        angle[3] = 0.0f;
        euler_basis(camera->basis, angle);
    }
    func_00458708(camera, *eye, *up);
}
