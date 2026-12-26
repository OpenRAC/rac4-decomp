/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q surface_normal;
    u8 pad10[0x28];
    f32 size;
    f32 f3C;
    u8 generation;
} ShotSplitVars;

typedef struct {
    u8 pad00[0xAC];
    ShotSplitVars *vars;
    u8 padB0[8];
    s32 parent;
} Moby;

extern u8 D_002239D0[4];
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void combat_bot_shot_spawn(s32, vu0_q, vu0_q, u8, f32, f32, f32);

/* Returns the length of a vector in the ground plane. */
static __inline__ f32 length_xy(vu0_q v)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Returns the length of a vector. */
static __inline__ f32 length_of(vu0_q v)
{
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Angle of a vector in the ground plane. */
static __inline__ f32 yaw_of(vu0_q v)
{
    return math_atan2(vec_x(v), vec_y(v));
}

/* Angle of a vector above the ground plane. */
static __inline__ f32 pitch_of(vu0_q v)
{
    return math_atan2(length_xy(v), vec_z(v));
}

/* A vector of the same direction with the length given. */
static __inline__ vu0_q resized(vu0_q v, f32 length)
{
    return vu0_resize_at(&v, length);
}

/* Splits a shot into two or three smaller ones that leave a point in random directions around the given one. */
void shot_split(Moby *moby, vu0_q position, vu0_q direction)
{
    ShotSplitVars *vars = moby->vars;
    f32 yaw, pitch, length;
    vu0_q bounce;
    s32 count, i;

    bounce = vu0_scale_xyz(vector_reflect_off_plane(vars->surface_normal, direction), vu0_const_x(0x3F4CCCCD));
    yaw = yaw_of(bounce);
    pitch = pitch_of(bounce);
    length = length_of(bounce);
    count = rand_int(2, 3);
    for (i = 0; i < count; i++) {
        f32 part_yaw = angle_add(yaw, rand_range(-0.43633232f, 0.43633232f));
        f32 part_pitch = angle_add(pitch, rand_range(-0.17453292f, 0.17453292f));
        vu0_q part_velocity = vector_from_angles(D_002239D0, length, part_yaw, part_pitch);
        f32 size = vars->size * rand_range(0.25f, 0.5f);

        combat_bot_shot_spawn(moby->parent, vu0_add_xyz(position, resized(part_velocity, size * 0.25f)), part_velocity, vars->generation + 1, size,
                          size, vars->f3C);
    }
}
