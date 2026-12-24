/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x289];
    u8 f289;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_002239D0;
extern void func_0046C880(Moby *, s32, vu0_q *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_L01_0064EEA8(f32);
extern vu0_q func_L01_004B3898(Moby *);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void func_L01_004B95F8(Moby *, vu0_q, vu0_q, f32);

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root;
    vu0_q sum;

    sum = vu0_mul(v, v);
    sum = vu0_sum_xy(sum);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* Spawns a shot in front of the moby, turned towards its target by at most ten degrees. */
void func_L01_004B2E60(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, point, step;
    f32 yaw, pitch, aim_yaw, aim_pitch, turned, tilt, new_yaw, new_pitch;

    func_0046C880(moby, 6, frame);
    dir = frame[0];
    point = vu0_add_xyz(vu0_scale_lit(dir, 0.9f), frame[3]);
    step = vu0_sub_xyz(func_L01_004B3898(moby), point);
    yaw = func_004539F0(vec_x(dir), vec_y(dir));
    pitch = func_004539F0(length_xy(dir), vec_z(dir));
    aim_yaw = func_004539F0(vec_x(step), vec_y(step));
    aim_pitch = func_004539F0(length_xy(step), vec_z(step));
    turned = func_00453B58(aim_yaw, yaw);
    turned = turned > 0.17453292f ? 0.17453292f : turned;
    turned = turned < -0.17453292f ? -0.17453292f : turned;
    tilt = func_00453B58(aim_pitch, pitch);
    tilt = tilt > 0.17453292f ? 0.17453292f : tilt;
    tilt = tilt < -0.17453292f ? -0.17453292f : tilt;
    new_yaw = func_00453B10(yaw, turned);
    new_pitch = func_00453B10(pitch, tilt);
    func_L01_004B95F8(moby, point, func_004FE850(&D_002239D0, func_L01_0064EEA8(0.9166667f), new_yaw, new_pitch), vars->f289);
}
