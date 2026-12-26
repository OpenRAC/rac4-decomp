#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern u8 *particle_fade_frame_textures[];

// PAL version of func_L00_006091A8: the 27-frame timer at +0xA runs for 22 frames
// on PAL (50 Hz), so the 9-step table index is (22 - t) * 9 / 22 instead of (27 - t) / 3.
void particle_fade_frames_update(u8 *particle) {
    *(s32 *)(particle + 4) = (*(s32 *)(particle + 4) & 0xFFFFFF) | (((*(s16 *)(particle + 0xA) * *(s32 *)(particle + 0x20)) / 22) << 24);
    if (timer_tick_short(particle + 0xA) != 0) {
        particle_free(particle);
        return;
    }
    particle[2] = particle_fade_frame_textures[0][(22 - *(s16 *)(particle + 0xA)) * 9 / 22];
}
