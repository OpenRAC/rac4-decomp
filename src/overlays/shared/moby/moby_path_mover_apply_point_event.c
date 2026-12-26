#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q points[1]; /* w is the event value */
} Path;

typedef struct {
    s32 path;
    u8 pad4[0x10];
    f32 speed;
    u8 pad18[4];
    f32 previous_speed;
    s32 point;
    s32 f24;
    u8 pad28[2];
    s16 stop_frames;
} Vars;

extern Path *level_splines[];
extern void moby_set_state(void *, s32, s32);

static __inline__ f32 value_of(const vu0_q *point) {
    return vu0_lane_w(*point);
}

/* Acts on the event value of the path point the vars stand at: sets a speed, a flag or a timed stop. */
void moby_path_mover_apply_point_event(void *moby, Vars *vars) {
    f32 value = value_of(&level_splines[vars->path]->points[vars->point]);

    if (value != -1.0f) {
        if (0.0f < value && value <= 1.0f) {
            f32 old = vars->speed;
            vars->speed = value;
            vars->previous_speed = old;
        } else if (value == 2.0f) {
            vars->f24 = 0x40;
        } else if (value == 3.0f) {
            vars->f24 = 1;
        } else if (value == 4.0f) {
            vars->f24 = 2;
        } else if (value < 0.0f) {
            vars->previous_speed = vars->speed;
            vars->speed = 0.0f;
            vars->stop_frames = -value * 60.0f;
            moby_set_state(moby, 6, -1);
        }
    }
}
