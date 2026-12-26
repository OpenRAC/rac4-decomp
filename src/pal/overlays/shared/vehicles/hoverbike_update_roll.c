/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
} Car;

typedef struct {
    u8 pad0[0xF0];
    f32 lean;
} Body;

typedef struct {
    u8 pad0[0x170];
    Car *car;
    u8 pad174[0x3C];
    f32 turn_speed;
    f32 turn;
    f32 sway_speed;
    f32 sway;
    f32 lean_speed;
} Vars;

typedef struct {
    vu0_q axes[4];
    f32 steer;
    f32 strafe;
} Frame;

extern Frame hoverbike_work_l02;
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 share(f32 a, f32 most) {
    f32 part = fabs_asm(ratio(a, most));

    part = MIN(part, 1.0f);
    return MAX(part, 0.0f);
}

#define FOLLOW(value, speed, target, rate)                                                                       \
    if ((speed) * ((target) - (value)) < 0.0f || (value) * (target) < 0.0f) {                                     \
        func_004763B0(&(value), &(speed), target, (rate) * 0.0075398227f, (rate) * 0.0061435592f, (rate) * 0.37699115f); \
    } else {                                                                                                     \
        func_004763B0(&(value), &(speed), target, (rate) * 0.0061435592f, (rate) * 0.0034906587f, (rate) * 0.37699115f); \
    }

/* Leans a body into the turn: two parts follow the steering, faster while the car slides, and the body follows their sum. */
void hoverbike_update_roll(Body *body, Vars *vars) {
    Car *car = vars->car;
    f32 slide;
    f32 side;
    f32 quick;
    f32 slow;
    f32 most;
    f32 target;

    slide = share(dot(hoverbike_work_l02.axes[0], car->velocity), 0.48000002f);
    most = -(slide * 0.139626324f + 0.261799395f);
    quick = MAX(slide, 0.25f);
    side = dot(hoverbike_work_l02.axes[1], car->velocity);
    body->lean -= vars->turn + vars->sway;
    slide = share(side, 0.20000002f);
    slow = MAX(slide, 0.25f);
    target = most * hoverbike_work_l02.steer;
    FOLLOW(vars->turn, vars->turn_speed, target, quick);
    target = hoverbike_work_l02.strafe * 0.296705961f;
    FOLLOW(vars->sway, vars->sway_speed, target, slow);
    body->lean += vars->turn + vars->sway;
    target = vars->turn + vars->sway * 0.5f;
    target += side * 0.150000006f;
    target = MIN(target, 0.785398185f);
    target = MAX(target, -0.785398185f);
    math_approach_accel(&body->lean, &vars->lean_speed, target, quick * 0.0030717796f, quick * 0.0023736479f, quick * 0.18849558f);
    body->lean = MIN(body->lean, 0.785398185f);
    body->lean = MAX(body->lean, -0.785398185f);
}
