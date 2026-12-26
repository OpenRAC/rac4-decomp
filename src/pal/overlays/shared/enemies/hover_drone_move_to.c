/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xB0];
    f32 accel;
    f32 decel;
    u8 padB8[4];
    f32 speed;
    f32 turn_accel;
    f32 turn_decel;
    f32 max_turn_speed;
    u8 padCC[4];
    f32 heading;
    f32 fD4;
    u8 padD8[4];
    f32 turn_speed;
    u8 padE0[0x24];
    f32 turn_scale;
} DroneMotionVars;

typedef struct {
    u8 pad0[0x50];
    DroneMotionVars f50;
    u8 pad158[0x4A4];
    f32 size;
    f32 bob_phase;
    f32 bob_offset;
} DroneMoveVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    DroneMoveVars *vars;
} Moby;

extern vu0_q hover_drone_get_point_behind(Moby *moby);
extern f32 math_approach_accel(f32 *pos, f32 target, f32 *vel, f32 step, f32 accel, f32 max_speed);
extern vu0_q vector_limit_length_xy(vu0_q v, f32 length);
extern f32 angle_approach_accel_pal(f32 *pos, f32 target, f32 *vel, s32 mode, f32 step, f32 accel, f32 max_speed);
extern f32 angle_add_pal(f32 angle, f32 step);
extern f32 math_sin(f32 angle);

/* dst = from moved along the angle by a length that grows with size. */
static __inline__ void offset(vu0_q *dst, vu0_q from, f32 angle, const f32 *size) {
    f32 pair[2];
    s32 vf15;
    f32 length, x, y;

    vu0_sin_cos(angle, pair, vf15);
    length = *size * 2.1f;
    y = length * pair[1];
    x = length * pair[0];
    *dst = vu0_add_xyz(from, vu0_pack(vu0_pair_floats(y, x), vu0_pair_const(0, 0)));
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ void add_to(vu0_q *to, vu0_q a, vu0_q b) {
    *to = vu0_add_xy(a, b);
}

static __inline__ f32 field(const f32 *p) {
    return *p;
}

/* Move the object toward a point: the distance in the plane is closed by a sprung step, its heading turns toward
 * the given angle and it bobs on a sine wave; returns 1 once it has arrived and the turn has settled. */
s32 hover_drone_move_to(Moby *moby, vu0_q target, f32 angle) {
    DroneMoveVars *vars = moby->vars;
    DroneMotionVars *body = &vars->f50;
    s32 arrived = 0;
    s32 settled = 0;
    f32 step;
    vu0_q point;
    vu0_q next;
    f32 distance;
    f32 turn;

    moby->position = vu0_sub_z(moby->position, vu0_load_x(vars->bob_offset));
    point = hover_drone_get_point_behind(moby);
    target = vu0_sub_xyz(target, point);
    distance = length_xy(target);
    step = 0.0f;
    math_approach_accel(&step, distance, &body->speed, field(&body->accel), field(&body->decel), 0.060000002f);
    if (distance <= step) {
        arrived = 1;
    }
    add_to(&next, point, vector_limit_length_xy(target, step));
    turn = angle_approach_accel_pal(&body->fD4, angle, &body->turn_speed, 0, body->turn_accel, body->turn_decel, body->max_turn_speed * body->turn_scale);
    body->heading = body->fD4;
    if (fabs_asm(turn) < 0.017453292f && body->turn_speed < body->turn_decel) {
        body->fD4 = angle;
        body->turn_speed = 0.0f;
        settled = 1;
    }
    offset(&moby->position, next, body->fD4, &vars->size);
    vars->bob_phase = angle_add_pal(vars->bob_phase, 0.06981318f);
    vars->bob_offset = math_sin(vars->bob_phase) * 0.35f * vars->size;
    moby->position = vu0_add_z(moby->position, vu0_float_x(vars->bob_offset));
    return arrived && settled;
}
