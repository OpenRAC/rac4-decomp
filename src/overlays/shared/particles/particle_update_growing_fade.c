#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005BC9B8(void *);
extern void func_L00_00607960(void *);
extern s32 func_L00_005BD140(s32, s32, f32);
extern f32 particle_min_size;

/* Frees a particle whose timer ends or whose size is under a minimum; otherwise blends its color
   by its remaining life and adds a growth step to its size. */
void particle_update_growing_fade(char *particle) {
    char *vars;
    if (func_L00_005BC9B8(particle + 0xA) != 0 || *(f32 *)(particle + 0xC) < particle_min_size * 210000.0f) {
        func_L00_00607960(particle);
    } else {
        vars = particle + 0x20;
        *(s32 *)(particle + 0x4) = func_L00_005BD140(*(s32 *)(vars + 0x8), *(s32 *)(vars + 0x4), (f32)*(s16 *)(particle + 0xA) * *(f32 *)(vars + 0xC));
        *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) + *(f32 *)(particle + 0x20);
    }
}
