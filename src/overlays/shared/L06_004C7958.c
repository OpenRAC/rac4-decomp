/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q axes[3];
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
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern s32 D_0021DDB8;
extern Cuboid *D_002226A0;
extern f32 func_00453B10(f32, f32);
extern f32 func_00473C78(f32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern f32 func_L06_0053F778(f32 *, f32);
extern void func_L06_004C7F78(Moby *);

/* Moves the object along its route: straight between two places, or round a circle in the plane of a cuboid. */
void func_L06_004C7958(Moby *moby) {
    Vars *vars = moby->vars;
    Route *route = &vars->route;

    switch (vars->mode) {
    case 1: {
        f32 t = func_00473C78(func_L06_0053F778(&vars->done, vars->rate));
        Cuboid *from = (Cuboid *)((u32)D_002226A0 + (vars->route.from << 7));
        Cuboid *to = (Cuboid *)((u32)D_002226A0 + (route->to << 7));

        moby->position = func_004756E0(from->position, to->position, t);
        break;
    }
    case 2: {
        f32 pair[2];
        s32 vf15;
        f32 turns = vars->rate * D_0021DDB8;
        Cuboid *cuboid;
        vu0_q offset, low, high;
        f32 angle;

        turns -= (s32)turns;
        angle = func_00453B10(turns * 2.0f * 3.14159274f - 3.14159274f, vars->done);
        cuboid = (Cuboid *)((u32)D_002226A0 + (route->path << 7));
        vu0_sin_cos(angle, pair, vf15);
        low = vu0_zero_and_y(pair[1]);
        high = vu0_z_and_zero(pair[0]);
        offset = vu0_join(low, high);
        offset = vu0_turn_xyz(offset, cuboid->axes);
        moby->position = vu0_add_xyz(cuboid->position, offset);
        break;
    }
    }
    func_L06_004C7F78(moby);
}
