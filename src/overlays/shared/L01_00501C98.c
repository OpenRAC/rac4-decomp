/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef union {
    f32 f[4];
    vu0_q q;
} Angles;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
} Target;

typedef struct {
    u8 pad00[0x3C];
    vu0_q (*place)(s32);
} Driver;

typedef struct {
    u8 pad000[0x1D8];
    s32 f1D8;
    u8 pad1DC[0x20];
    Target *target;
    s32 f200;
    Driver *driver;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x48];
    u8 kind;
    u8 pad6A[0x42];
    Vars *vars;
} Moby;

extern vu0_q *func_0047BBD8(s32);
extern f32 func_004539F0(f32, f32);
extern Angles func_L01_00501B38(Moby *, f32 *);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The turn that points an object at its target or, without one, at the goal of its part; in every other state the turn it has. */
Angles func_L01_00501C98(Moby *moby, f32 *factor) {
    Vars *vars = moby->vars;
    vu0_q *part = func_0047BBD8(vars->f1D8);

    if (moby->kind == 3 && (moby->state == 8 || moby->state == 9)) {
        vu0_q goal, way;
        Angles turn;
        f32 pitch, yaw;

        goal = vars->target ? vars->target->pos : *part;
        way = vu0_sub_xyz(goal, vars->driver->place(vars->f1D8));
        pitch = -func_004539F0(length_xy(way), vec_z(way));
        yaw = func_004539F0(vec_x(way), vec_y(way));
        turn.f[1] = pitch;
        turn.f[2] = yaw;
        turn.f[0] = 0.0f;
        turn.f[3] = 0.0f;
        return turn;
    }
    return func_L01_00501B38(moby, factor);
}
