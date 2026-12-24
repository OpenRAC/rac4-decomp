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

extern s32 D_002239D0;
extern void func_0046C880(Moby *, s32, vu0_q *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_L01_0064EF90(s32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void func_L01_004BA3D0(Moby *, vu0_q, vu0_q, f32);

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
void func_L01_004B6D28(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, step, turn;
    f32 yaw, pitch, yaw2, pitch2;

    func_0046C880(moby, 0, frame);
    dir = vu0_neg_xyz(frame[0]);
    step = vars->f310;
    step = vu0_sub_xyz(step, frame[3]);
    yaw = func_004539F0(vec_x(dir), vec_y(dir));
    pitch = func_004539F0(length_xy(dir), vec_z(dir));
    yaw2 = func_004539F0(vu0_lane_x(step), vu0_lane_y(step));
    pitch2 = func_004539F0(length_xy(step), vu0_lane_z(step));
    yaw = func_00453B58(yaw2, yaw);
    pitch = func_00453B58(pitch2, pitch);
    turn = func_004FE850(&D_002239D0, func_L01_0064EF90(3, 0.6666667f), yaw2, pitch2);
    func_L01_004BA3D0(moby, frame[3], turn, vars->f288);
}
