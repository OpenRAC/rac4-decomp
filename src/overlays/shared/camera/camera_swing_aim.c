/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x40];
    vu0_q position;
    u8 pad50[0x100 - 0x50];
    s32 state;
    u8 pad104[0xC];
} Hero;

typedef struct {
    u8 pad0[0x80];
    vu0_q up;
    u8 pad90[0x150 - 0x90];
    Hero hero;
    u8 pad260[0x470 - 0x260];
} View;

typedef struct {
    u8 pad0[0x30];
    f32 blend[2];
    u8 pad38[0x8C - 0x38];
    f32 height;
} Vars;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    vu0_q target;
    u8 pad50[0x70 - 0x50];
    Vars *vars;
    u8 pad74[0x94 - 0x74];
    s32 view;
} Camera;

extern View cameras[];
extern f32 func_00453958(f32);
extern f32 camera_spring_angle(f32 *, f32, f32, f32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The same for a vector in memory. */
static __inline__ vu0_q unit_at(const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    return r;
}

/* The dot product in x, saved on the stack. */
static __inline__ vu0_q dot_x(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return sum;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return vu0_read_x(dot_x(a, b));
}

/* Replaces v by its cross product with b. */
static __inline__ void cross_by(vu0_q *v, vu0_q b) {
    *v = vu0_cross_xyz(b, *v, b);
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ vu0_q turn_about(vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    return vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* Turns the swing camera's axes so that it pitches towards a point above the hero, eased in while he is in state 0x24, then squares them against the view's up axis. */
void camera_swing_aim(Camera *camera) {
    View *view = &cameras[camera->view];
    Vars *vars = camera->vars;
    f32 *blend = vars->blend;
    Hero *hero = &view->hero;
    vu0_q target = view->hero.position;
    vu0_q unit, axis, front, side;
    f32 angle, turn;

    target = vu0_add_z(target, vu0_load_x(vars->height));
    unit = unit_of(vu0_sub_xyz(target, camera->position));
    angle = 1.5707964f - func_00453958(dot(unit, camera->axes[0]));
    if (hero->state == 0x24) {
        f32 sum = blend[0] + 0.017f;
        blend[0] = sum > 1.0f ? 1.0f : sum;
        turn = angle * blend[0];
    } else {
        turn = camera_spring_angle(blend, 0.0f, angle, 0.02f, 0.175f, 0.0f);
    }
    axis = camera->target;
    cross_by(&axis, unit);
    camera->axes[0] = turn_about(camera->target, axis, turn);
    front = unit_of(camera->axes[0]);
    camera->target = front;
    side = unit_of(vu0_cross_xyz(front, unit_at(&cameras[camera->view].up), front));
    camera->axes[0] = front;
    camera->axes[1] = side;
    camera->axes[2] = vu0_cross_xyz(side, front, side);
}
