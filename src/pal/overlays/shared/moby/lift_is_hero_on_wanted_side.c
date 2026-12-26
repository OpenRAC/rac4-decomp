#include "common.h"
#include "vu0.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q rows[4];
    vu0_q inverse[4];
} Node;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x2EF4 - 0xB0];
    void *vehicle;
} Target;

typedef struct {
    u8 pad00[0xA0];
    s32 from;
    s32 to;
    u8 padA8[0xBC - 0xA8];
    u8 idle;
    u8 above;
} Vars;

typedef struct {
    u8 pad00[0x10];
    u8 position[0xAC - 0x10];
    Vars *vars;
} Moby;

extern Node *level_cuboids;
extern f32 hero_nearest_distance_xy(void *, Target **);

/* Whether a height is above the middle of the two nodes. */
static __inline__ s32 is_above(f32 height, Vars *vars) {
    s32 r = 1;
    Node *from = &level_cuboids[vars->from];
    Node *to = &level_cuboids[vars->to];

    if (!((vu0_lane_z(from->rows[3]) + vu0_lane_z(to->rows[3])) * 0.5f < height)) {
        r = 0;
    }
    return r;
}

/* Tell whether the nearest target is on the wanted side of the midpoint of the two nodes. */
s32 lift_is_hero_on_wanted_side(Moby *moby) {
    Vars *vars = moby->vars;
    Target *target;
    s32 over;

    hero_nearest_distance_xy(moby->position, &target);
    if (target == 0 || target->vehicle != 0) {
        return vars->idle;
    }
    over = (u8)is_above(vu0_lane_z(target->position), vars);
    if (over) {
        return vars->above != 0;
    }
    return vars->above == 0;
}
