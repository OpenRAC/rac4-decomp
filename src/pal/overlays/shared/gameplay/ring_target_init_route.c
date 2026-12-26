/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_06.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Node;

typedef struct {
    s32 from;
    s32 to;
    s32 path;
    f32 speed;
} Route;

typedef struct {
    u8 pad00[0xEF];
    u8 mode;
    s32 step;
    f32 rate;
    u8 padF8[8];
    Route route;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern Node *level_cuboids;
extern void moby_group_spread_on_circle(Moby *);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(product, vu0_ones()), saved));
}

/* Chooses how the object travels: along a path, straight between two nodes, or not at all. */
void ring_target_init_route(Moby *moby) {
    Vars *vars = moby->vars;
    Route *route = &vars->route;

    if (route->path != -1) {
        vars->mode = 2;
        moby_group_spread_on_circle(moby);
    } else if (route->from != -1 && route->to != -1) {
        f32 length, speed;
        Node *from, *to;
        vu0_q end;

        vars->mode = 1;
        from = &level_cuboids[route->from];
        to = &level_cuboids[route->to];
        end = to->position;
        length = length_of(vu0_sub_xyz(from->position, end));
        speed = route->speed;
        vars->step = 0;
        vars->rate = speed * 0.020000001f / length;
    } else {
        vars->mode = 0;
    }
}
