/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xF0];
    s32 fF0;
} FallingExplosiveVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    FallingExplosiveVars *vars;
} Moby;

extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void falling_explosive_set_state(Moby *, s32);

/* Sets the object on the ground when that is at most 3 units away, or lets it fall. */
void falling_explosive_settle(Moby *moby) {
    f32 ground;

    if (moby != 0 && moby->vars != 0) {
        moby->vars->fF0 = 0;
        ground = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
        if (fabs_asm(vec_z(moby->position) - ground) < 3.0f) {
            moby->position = vu0_set_z(moby->position, vu0_float_x(ground));
            falling_explosive_set_state(moby, 1);
        } else {
            falling_explosive_set_state(moby, 5);
        }
    }
}
