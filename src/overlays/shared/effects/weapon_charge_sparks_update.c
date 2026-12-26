#include "common.h"
#include "names/game.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));
typedef struct O { char _pad0[0xA4]; s32 variant; s32 frames_left; } O;
typedef struct P { char _pad0[0xAC]; O *pvars; } P;
extern s32 D_00222B50;
extern void moby_joint_world_position(void *, s32, void *);
extern s32 timer_tick(void *);
extern s32 color_cycle_get(s32);
extern void particle_spawn_sparks(f32, void *, void *, s32);
extern void particle_spawn_converging_spark(void *, u128);
/* While the weapon variant at vars+0xA4 is nonzero, counts down the timer at vars+0xA8 and emits
   sparks at a joint: larger ones in the first 15 frames, converging ones up to frame 59. */
void weapon_charge_sparks_update(P *moby) {
    u128 joint;
    O *vars = moby->pvars;
    if (vars->variant != 0) {
        s32 color;
        moby_joint_world_position(moby, 1, &joint);
        timer_tick(&vars->frames_left);
        if (vars->frames_left < 15) {
            if (vars->variant == 2) {
                color = color_cycle_get(0x80);
            } else {
                color = 0x803040;
            }
            particle_spawn_sparks(0.35f, &joint, &D_00222B50, color);
        }
        if ((u32)(vars->frames_left - 1) < 0x3B) {
            particle_spawn_converging_spark(moby, joint);
        }
    }
}
