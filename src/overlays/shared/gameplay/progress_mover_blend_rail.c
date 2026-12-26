/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct {
    u8 pad0[0x10];
    Path *path;
    u8 pad14[0xC];
} Ribbon;

typedef struct {
    s32 ribbons[4];
    s32 from[4];
    s32 to[4];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q here;
} Point;

extern Ribbon *D_00222BF4;
extern Path *level_splines[];

/* Distance of two points; acc is the accumulator that the step in front has left. */
static __inline__ f32 distance(vu0_q a, vu0_q b, s32 acc)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_after(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Puts a number in w. */
static __inline__ void set_w(vu0_q *v, f32 w)
{
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Bends one of the four ribbons of an object to a mix of two paths, with the length of every piece in w. */
void progress_mover_blend_rail(Moby *moby, u32 index, f32 mix)
{
    Vars *vars = moby->vars;
    Ribbon *ribbon;
    Path *from, *to;
    s32 count;
    s32 i;
    s32 acc;

    if (index >= 4 || vars->ribbons[index] == -1 || vars->from[index] == -1 || vars->to[index] == -1) {
        return;
    }
    ribbon = &D_00222BF4[vars->ribbons[index]];
    from = level_splines[vars->from[index]];
    to = level_splines[vars->to[index]];
    if (ribbon == 0 || from == 0 || to == 0) {
        return;
    }
    count = to->count < from->count ? to->count : from->count;
    count = ribbon->path->count < count ? ribbon->path->count : count;
    mix = mix > 1.0f ? 1.0f : mix;
    mix = mix < 0.0f ? 0.0f : mix;
    for (i = 0; i < count; i++) {
        vu0_q target = to->points[i];

        ((Point *)(i * 0x10 + (u32)ribbon->path))->here = vu0_lerp_acc(from->points[i], target, vu0_float_x(mix), acc);
        if (i != count - 1) {
            vu0_q next = *(i + 1 + ribbon->path->points);
            f32 length = distance(*(i + ribbon->path->points), next, acc);

            set_w(&ribbon->path->points[i], length);
        }
    }
}
