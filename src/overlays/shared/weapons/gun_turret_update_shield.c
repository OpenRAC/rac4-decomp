#include "common.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, s32);
extern s32 gun_turret_is_shielded();
extern void gun_turret_draw_shield(void);
extern s32 D_222A98;

/* While the turret is shielded and its shield is lit, counts down the shield timer and both hit
   timers and queues the shield drawing. */
void gun_turret_update_shield(s32 moby, u8 *vars) {
    u8 time_left;
    u8 *hit_time;

    if (gun_turret_is_shielded(moby) != 0) {
        if (vars[0x26E] != 0) {
            vars[0x26E]--;
            hit_time = vars + 0x282;
            do {
                time_left = *hit_time;
                if (time_left != 0) {
                    *hit_time = time_left - 1;
                }
                hit_time++;
            } while ((s32)hit_time < (s32)(vars + 0x284));
        }
        func_L00_005B0038(&D_222A98, gun_turret_draw_shield, moby);
    }
}
