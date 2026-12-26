/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x450];
    u8 timer;
    u8 slot;
    u8 life[2];
    f32 pitch[2];
    f32 yaw[2];
} Vars;

typedef struct {
    u8 pad00[0xF8];
    f32 heading;
} Moby;

extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);

/* The length of v's x and y, through the stack. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Notes a hit from a direction in the other of two slots: its pitch, and its angle from the heading. */
void path_ship_note_hit_l10(Moby *moby, Vars *vars, vu0_q direction) {
    vars->timer = 50;
    vars->slot = (vars->slot + 1) & 1;
    vars->life[vars->slot] = 50;
    vars->pitch[vars->slot] = math_atan2_pal(length_xy(direction), vec_z(direction));
    vars->yaw[vars->slot] = angle_sub_pal(moby->heading, math_atan2_pal(vec_x(direction), vec_y(direction)));
}
