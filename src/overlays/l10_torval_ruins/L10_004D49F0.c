/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 count;
    u8 pad04[0xC];
} Path;

#define POINT(path, i) (*(vu0_q *)((u8 *)(path) + 0x10 + (i) * 16))

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    u8 pad000[0x3FC];
    s32 path;
    u8 pad400[0x30];
    union {
        vu0_q q;
        struct {
            f32 x, y, z, w;
        } f;
    } target;
    u8 pad440[4];
    s32 f444;
} Vars;

extern Path *D_002943C0[];
extern f32 func_L10_004D4678(vu0_q, vu0_q, vu0_q, f32);
extern Moby *func_L10_004D43D0(Moby *);
extern f32 func_L10_004D46D8(Path *, vu0_q);
extern s32 func_L10_004D4850(Moby *, f32);

static __inline__ f32 length_sq(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The number of the point after i on a closed path. */
static __inline__ s32 next_of(const Path *path, s32 i) {
    return i == path->count - 1 ? 0 : i + 1;
}

/* The number of the point before i. */
static __inline__ s32 previous_of(const Path *path, s32 i) {
    return i == 0 ? path->count - 1 : i - 1;
}

/* Keeps the point the moby heads for on its path: moves on to the next point when near, or back a point. */
void func_L10_004D49F0(Moby *moby) {
    Vars *vars = moby->vars;
    Path *path = D_002943C0[vars->path];
    vu0_q point;
    f32 along;

    if (path == 0) {
        return;
    }
    {
        s32 i = (s32)vu0_lane_w(vars->target.q);
        s32 next = next_of(path, i);

        along = func_L10_004D4678(POINT(path, i), vu0_sub_xyz(POINT(path, next), POINT(path, i)), moby->position,
                                  vec_w(POINT(path, i)));
        vars->target.q = vu0_set_w(vars->target.q, vu0_w_float((f32)i + along));
    }
    if (func_L10_004D43D0(moby)) {
        vars->f444 = func_L10_004D4850(moby, func_L10_004D46D8(path, func_L10_004D43D0(moby)->position));
    }
    if (vars->f444 > 0) {
        s32 i;

        along = vu0_load_f(&vars->target.f.w);
        i = next_of(path, (s32)along);
        point = POINT(path, i);
        if (length_sq(vu0_sub_xyz(moby->position, point)) <= 9.0f) {
            along = i;
            point = POINT(path, next_of(path, i));
        }
        vars->target.q = point;
        vars->target.q = vu0_set_w(vars->target.q, vu0_w_float(along));
    } else {
        s32 i;

        along = vu0_load_f(&vars->target.f.w);
        i = (s32)along;
        if (i >= path->count) {
            i = path->count - 1;
        }
        point = POINT(path, i);
        if (length_sq(vu0_sub_xyz(moby->position, point)) <= 9.0f) {
            i = previous_of(path, i);
            along = i;
            point = POINT(path, i);
        }
        vars->target.q = point;
        vars->target.q = vu0_set_w(vars->target.q, vu0_w_float(along));
    }
    {
        vu0_q way = vu0_sub_xyz(vars->target.q, moby->position);
        vu0_q step;

        vu0_resize_into(step, way, 100.0f);
        vars->target.q = vu0_set_xy(vars->target.q, vu0_add_xyz(moby->position, step));
    }
    along = func_L10_004D46D8(path, moby->position);
    vars->target.q = vu0_set_w(vars->target.q, vu0_w_float(along));
}
