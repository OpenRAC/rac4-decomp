/* Not matching yet: BYTES 6/404 (2 words differ) (tools/try_func.py func_L01_004D96A0 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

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
    vu0_q next;
} Point;

extern Ribbon *D_00222BF4;
extern Path *D_00297680[];

/* Distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b)
{
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Puts a number in w. */
static __inline__ void set_w(vu0_q *v, f32 w)
{
    *v = vu0_set_w(*v, vu0_w_float(w));
}

static __inline__ void mix_to(vu0_q *out, vu0_q a, vu0_q b, f32 t) { *out = vu0_lerp_xyz(a, b, vu0_float_x(t)); }
static __inline__ void mix_back(vu0_q *out, vu0_q b, vu0_q a, f32 t) { *out = vu0_lerp_xyz(a, b, vu0_float_x(t)); }
static __inline__ f32 apart(vu0_q b, vu0_q a) { return distance(a, b); }
/* Bends one of the four ribbons of an object to a mix of two paths, with the length of every piece in w. */
void func_L01_004D96A0(Moby *moby, u32 index, f32 mix)
{
    Vars *vars = moby->vars;
    Ribbon *ribbon;
    Path *from, *to;
    s32 count;
    s32 i;

    if (index >= 4 || vars->ribbons[index] == -1 || vars->from[index] == -1 || vars->to[index] == -1) {
        return;
    }
    ribbon = &D_00222BF4[vars->ribbons[index]];
    from = D_00297680[vars->from[index]];
    to = D_00297680[vars->to[index]];
    if (ribbon == 0 || from == 0 || to == 0) {
        return;
    }
    count = to->count < from->count ? to->count : from->count;
    count = ribbon->path->count < count ? ribbon->path->count : count;
    mix = mix > 1.0f ? 1.0f : mix;
    mix = mix < 0.0f ? 0.0f : mix;
    for (i = 0; i < count; i++) {
        mix_back(&((Point *)(i * 0x10 + (u32)ribbon->path))->here, to->points[i], from->points[i], mix);
        if (i != count - 1) {
            f32 length = apart(*(i + 1 + ribbon->path->points), *(i + ribbon->path->points));

            set_w(&ribbon->path->points[i], length);
        }
    }
}
