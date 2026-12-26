#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005BC9B8(void *);
extern void func_L00_00607960(void *);
extern u8 *particle_fade_frame_textures[];

/* Fades a particle's alpha with the timer at +0xA (27 steps) and picks its frame from the table
   every 3 steps; frees it when the timer runs out. */
void particle_fade_frames_update(u8 *particle) {
    *(s32 *)(particle + 4) = (*(s32 *)(particle + 4) & 0xFFFFFF) | (((*(s16 *)(particle + 0xA) * *(s32 *)(particle + 0x20)) / 27) << 24);
    if (func_L00_005BC9B8(particle + 0xA) != 0) {
        func_L00_00607960(particle);
        return;
    }
    particle[2] = particle_fade_frame_textures[0][(27 - *(s16 *)(particle + 0xA)) / 3];
}
