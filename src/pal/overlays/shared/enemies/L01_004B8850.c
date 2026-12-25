/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x288];
    u8 f288;
    u8 pad289[0x310 - 0x289];
    vu0_q f310;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_00223220;
extern void func_0046D160(Moby *, s32, vu0_q *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_L01_006540C0(s32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern void func_L01_004BBFE0(Moby *, vu0_q, vu0_q, f32);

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

/* Spawns a shot at the position of the moby's matrix, turned towards the target point. */
void func_L01_004B8850(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, step, turn;
    f32 yaw, pitch, yaw2, pitch2;

    func_0046D160(moby, 0, frame);
    dir = vu0_neg_xyz(frame[0]);
    step = vars->f310;
    step = vu0_sub_xyz(step, frame[3]);
    yaw = func_00454208(vec_x(dir), vec_y(dir));
    pitch = func_00454208(length_xy(dir), vec_z(dir));
    yaw2 = func_00454208(vu0_lane_x(step), vu0_lane_y(step));
    pitch2 = func_00454208(length_xy(step), vu0_lane_z(step));
    yaw = func_00454370(yaw2, yaw);
    pitch = func_00454370(pitch2, pitch);
    turn = func_004FF8C0(&D_00223220, func_L01_006540C0(3, 0.8000001f), yaw2, pitch2);
    func_L01_004BBFE0(moby, frame[3], turn, vars->f288);
}
