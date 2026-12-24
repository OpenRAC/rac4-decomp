/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    s32 from;
    s32 to;
    s32 path;
    f32 speed;
} Route;

typedef struct {
    u8 pad00[0xEF];
    u8 mode;
    f32 done;
    f32 rate;
    u8 padF8[8];
    Route route;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern Cuboid *D_002226A0;
extern void func_L06_004C76A0(Moby *);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(b, a)), vu0_ones(), acc), saved));
}

/* Picks how the object moves: along a path, straight between two places at a steady rate, or not at all. */
void func_L06_004C75C0(Moby *moby) {
    Vars *vars = moby->vars;
    Route *route = &vars->route;

    if (route->path != -1) {
        vars->mode = 2;
        func_L06_004C76A0(moby);
        return;
    }
    if (route->from != -1 && route->to != -1) {
        Cuboid *to, *from;

        vars->mode = 1;
        from = (Cuboid *)((u32)D_002226A0 + (route->from << 7));
        to = (Cuboid *)((u32)D_002226A0 + (route->to << 7));
        vars->rate = route->speed * 0.016666668f / distance(to->position, from->position);
        vars->done = 0.0f;
    } else {
        vars->mode = 0;
    }
}
