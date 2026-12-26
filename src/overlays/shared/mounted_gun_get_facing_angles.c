/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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
    s32 mount;
    u8 pad1DC[0x20];
    Target *target;
    s32 f200;
    Driver *driver;
} MountedGunVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x48];
    u8 kind;
    u8 pad6A[0x42];
    MountedGunVars *vars;
} Moby;

extern vu0_q *moby_pvar_header_word0c(s32);
extern f32 math_atan2(f32, f32);
extern Angles mounted_gun_get_aim_angles(Moby *, f32 *);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The turn that points an object at its target or, without one, at the goal of its part; in every other state the turn it has. */
Angles mounted_gun_get_facing_angles(Moby *moby, f32 *factor) {
    MountedGunVars *vars = moby->vars;
    vu0_q *part = moby_pvar_header_word0c(vars->mount);

    if (moby->kind == 3 && (moby->state == 8 || moby->state == 9)) {
        vu0_q goal, to_goal;
        Angles turn;
        f32 pitch, yaw;

        goal = vars->target ? vars->target->pos : *part;
        to_goal = vu0_sub_xyz(goal, vars->driver->place(vars->mount));
        pitch = -math_atan2(length_xy(to_goal), vec_z(to_goal));
        yaw = math_atan2(vec_x(to_goal), vec_y(to_goal));
        turn.f[1] = pitch;
        turn.f[2] = yaw;
        turn.f[0] = 0.0f;
        turn.f[3] = 0.0f;
        return turn;
    }
    return mounted_gun_get_aim_angles(moby, factor);
}
