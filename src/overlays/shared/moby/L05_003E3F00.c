/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"

typedef struct {
    u8 pad0[0x30];
    f32 f30[4];
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0xA4];
    s32 fA4;
    s32 fA8[2];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
    u8 padB0[0x40];
    f32 fF0;
    u8 padF4[0xC];
} Moby;

extern Cuboid *level_cuboids;
extern Moby *D_00222B14;
extern f32 func_00453BA0(f32);
extern void moby_update_bounds(Moby *);

/* Puts the two linked objects at the height of this one and gives them its angle. */
void func_L05_003E3F00(Moby *moby) {
    Vars *vars = moby->fAC;
    Cuboid *low = &level_cuboids[vars->fA4];
    f32 angle = func_00453BA0(vu0_lane_z(moby->f10) - low->f30[2]);
    s32 i;

    for (i = 0; i < 2; i++) {
        s32 index = vars->fA8[i];

        if (index != -1) {
            f32 height = vu0_lane_z(moby->f10);
            Moby *other = &D_00222B14[index];

            other->f10 = vu0_set_z(other->f10, vu0_float_x(height));
            other->fF0 = angle;
            moby_update_bounds(other);
        }
    }
}
