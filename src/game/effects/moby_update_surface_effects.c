/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
int moby_get_motion_vars(int);
int moby_flame_lights_and_sparks(int,int);
void func_004869D8(s64,s64);
int func_004869E0(int,int);
/* Spawns the effects a moby makes on its surface: by surface kind while it is in one, or landing
   particles once after an impact, which is then cleared. */
void moby_update_surface_effects(int moby) {
    int motion = moby_get_motion_vars(moby);
    if (!motion) return;
    if (*(u16 *)(moby + 0x34) & 1) return;
    if (!moby_get_motion_vars(moby)) return;
    if (*(u32 *)(moby_get_motion_vars(moby) + 4) & 0x100) return;
    if (*(float *)(motion + 0xF8) > 0.0f) {
        switch (*(int *)(motion + 0xFC)) {
        case 0:
        case 13:
        case 14:
            moby_flame_lights_and_sparks(moby,motion);
            break;
        case 1:
            func_004869D8(moby,motion);
            break;
        }
    } else if (*(float *)(motion + 0xCC) > 0.0f) {
        func_004869E0(moby,motion);
        *(float *)(motion + 0xCC) = 0.0f;
    }
}
