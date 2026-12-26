/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct LockOnSlotVars {
    u8 pad0[0x230];
    s32 targets[12];
} LockOnSlotVars;

extern s32 is_multiplayer;
extern s32 D_002237D0;
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void moby_get_aim_point(s32, void *, s32);

/* Takes the first locked target out of the lock slots (6 or 12), writes its position to pos and
   returns it, or returns 0 when nothing is locked. Before that it offsets pos by a random
   direction. */
s32 lock_on_take_target(void *arg0, LockOnSlotVars *vars, vu0_q *pos)
{
    f32 angle_a = rand_angle();
    f32 angle_b = rand_angle();
    vu0_q offset = vector_from_angles(&D_002237D0, 0.5f, angle_a, angle_b);
    vu0_q p;
    s32 lock_slots;
    s32 i;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(p) : "0"(*pos), "j"(offset));
    *pos = p;
    lock_slots = 12;
    if (is_multiplayer == 1) {
        lock_slots = 6;
    }
    for (i = 0; i < lock_slots; i++) {
        s32 target = vars->targets[i];
        if (target != 0) {
            moby_get_aim_point(target, pos, 0);
            vars->targets[i] = 0;
            return target;
        }
    }
    return 0;
}
