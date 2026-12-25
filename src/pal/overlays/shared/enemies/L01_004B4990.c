/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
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

extern s32 D_00223220[2];
extern void func_0046D160(Moby *, s32, vu0_q *);
extern vu0_q func_L01_004B53C8(Moby *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_L01_00653FD8(f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern void func_L01_004BB188(Moby *, vu0_q, vu0_q, f32);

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

/* Fires a shot from the end of the barrel towards the target point, at most 10 degrees off the barrel's own direction. */
void func_L01_004B4990(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, muzzle, way;
    f32 yaw, pitch, aim_yaw, aim_pitch, turn, tilt, most, least;

    func_0046D160(moby, 6, frame);
    dir = frame[0];
    muzzle = vu0_add_xyz(vu0_scale_xyz(dir, vu0_const_x(0x3F666666)), frame[3]);
    way = vu0_sub_xyz(func_L01_004B53C8(moby), muzzle);
    yaw = func_00454208(vec_x(dir), vec_y(dir));
    pitch = func_00454208(length_xy(dir), vec_z(dir));
    aim_yaw = func_00454208(vec_x(way), vec_y(way));
    aim_pitch = func_00454208(length_xy(way), vec_z(way));
    most = 0.17453292f;
    least = -0.17453292f;
    turn = func_00454370(aim_yaw, yaw);
    tilt = func_00454370(aim_pitch, pitch);
    turn = most < turn ? most : turn;
    turn = least > turn ? least : turn;
    tilt = most < tilt ? most : tilt;
    tilt = least > tilt ? least : tilt;
    aim_yaw = func_00454328(yaw, turn);
    aim_pitch = func_00454328(pitch, tilt);
    way = func_004FF8C0(D_00223220, func_L01_00653FD8(1.1f), aim_yaw, aim_pitch);
    func_L01_004BB188(moby, muzzle, way, vars->f289);
}
