#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Vars {
    f32 f0;
    f32 ease_time;
    f32 base_height;
    u8 fC;
} Vars;

typedef struct Obj {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Obj;

extern void moby_set_state(Obj *, s32, s32);

/* Restarts the object's counter: records its height, flips the counter's sign (or sets it to -12 while
   it is negative) and plays animation 1. */
void toggle_object_reverse_motion(Obj *obj) {
    f32 height = vu0_lane_z(obj->position);
    Vars *vars = obj->vars;

    vars->ease_time = 0.0f;
    vars->base_height = height;
    vars->fC = 1;
    if (vars->f0 < vars->ease_time) {
        vars->f0 = -12.0f;
    } else {
        vars->f0 = -vars->f0;
    }
    moby_set_state(obj, 1, -1);
}
