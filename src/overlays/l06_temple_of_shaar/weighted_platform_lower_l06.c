/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    f32 height;
    u8 pad4[0xC];
    s32 kind;
    Moby *rider;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
};

extern u8 *moby_array;
extern void moby_update_bounds(Moby *);

/* Lowers the platform with the time passed, and puts what stands on it on its top. */
void weighted_platform_lower_l06(Moby *moby, f32 time) {
    Vars *vars = moby->vars;
    u8 *other = moby_array + (vars->kind << 8);

    moby->position = vu0_set_z(moby->position, vu0_float_x(vars->height + time * -11.0f));
    if (vars->rider != 0) {
        f32 top = *(f32 *)(other + 0x18);
        f32 own = ((f32 *)&moby->position)[2];

        vars->rider->position = vu0_set_z(vars->rider->position, vu0_float_x((top < own ? top : own) - -5.5f));
        moby_update_bounds(vars->rider);
    }
}
