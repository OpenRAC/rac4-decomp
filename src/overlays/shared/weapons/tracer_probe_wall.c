/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x50]; u8 hit_wall; u8 pad51[0x1F]; vu0_q origin; vu0_q pad80; vu0_q direction; u8 padA0[0xC]; f32 wall_distance; } Vars;
typedef struct { u8 pad0[0xAC]; Vars *vars; } Moby;

extern vu0_q collision_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);

/* Returns the distance between two points in the xy plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Looks 27 units ahead for a wall and keeps the distance to it. */
void tracer_probe_wall(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q end;

    vars->wall_distance = 27.0f;
    end = vu0_add_xyz(vars->origin, vu0_scale_xyz(vars->direction, vu0_const_x(0x41D80000)));
    if (coll_test_line(&vars->origin, &end, 2, NULL, NULL) != 0) {
        vars->wall_distance = distance_xy(collision_hit_point[0], vars->origin);
        if (vars->wall_distance > 27.0f) {
            vars->wall_distance = 27.0f;
        }
        vars->hit_wall = 1;
    }
}
