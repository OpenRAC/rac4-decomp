#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { u8 pad[0x14]; s32 duration; f32 full_scale; s16 frames_left; s16 opacity; } SpinEffectVars;

extern f32 angle_add(f32, f32);
extern s32 timer_tick_short(void *);
extern void moby_delete(void *);

/* Updates a spinning effect moby: it grows to full size while its timer runs down, fades out
   during the second half and is removed when the timer ends. */
void spinning_effect_update(void *moby) {
    SpinEffectVars *vars = *(SpinEffectVars **)(moby + 0xAC);
    s32 half_duration;
    *(f32 *)(moby + 0x70) = (f32)(vars->duration - vars->frames_left) * vars->full_scale / (f32)vars->duration;
    *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.052359883f);
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 0.052359883f);
    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.052359883f);
    if (timer_tick_short(&vars->frames_left) != 0) {
        moby_delete(moby);
        return;
    }
    half_duration = vars->duration / 2;
    if (vars->frames_left < half_duration) {
        *(s8 *)(moby + 0x23) = vars->frames_left * vars->opacity / half_duration;
    }
}
