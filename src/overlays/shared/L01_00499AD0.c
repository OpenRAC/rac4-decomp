/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "vu0.h"

typedef struct {
    vu0_q turn;
    u8 pad10[0x28];
    f32 f38;
    f32 f3C;
    u8 f40;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[8];
    s32 fB8;
} Moby;

extern u8 D_002239D0[4];
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void func_L01_004999B0(s32, vu0_q, vu0_q, u8, f32, f32, f32);

static __inline__ f32 length_xy(vu0_q v)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 length_of(vu0_q v)
{
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Angle of a vector in the ground plane. */
static __inline__ f32 yaw_of(vu0_q v)
{
    return func_004539F0(vec_x(v), vec_y(v));
}

/* Angle of a vector above the ground plane. */
static __inline__ f32 pitch_of(vu0_q v)
{
    return func_004539F0(length_xy(v), vec_z(v));
}

/* A vector of the same direction with the length given. */
static __inline__ vu0_q resized(vu0_q v, f32 length)
{
    return vu0_resize_at(&v, length);
}

/* Splits a shot into two or three smaller ones that leave a point in random directions around the given one. */
void func_L01_00499AD0(Moby *moby, vu0_q position, vu0_q direction)
{
    Vars *vars = moby->vars;
    f32 yaw, pitch, length;
    vu0_q way;
    s32 count, i;

    way = vu0_scale_xyz(func_004FE0E0(vars->turn, direction), vu0_const_x(0x3F4CCCCD));
    yaw = yaw_of(way);
    pitch = pitch_of(way);
    length = length_of(way);
    count = func_00472590(2, 3);
    for (i = 0; i < count; i++) {
        f32 a = func_00453B10(yaw, func_004725D8(-0.43633232f, 0.43633232f));
        f32 b = func_00453B10(pitch, func_004725D8(-0.17453292f, 0.17453292f));
        vu0_q part = func_004FE850(D_002239D0, length, a, b);
        f32 size = vars->f38 * func_004725D8(0.25f, 0.5f);

        func_L01_004999B0(moby->fB8, vu0_add_xyz(position, resized(part, size * 0.25f)), part, vars->f40 + 1, size,
                          size, vars->f3C);
    }
}
