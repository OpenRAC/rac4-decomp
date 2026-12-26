/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 alpha;
    f32 fade_step;
    f32 f8;
    f32 fC;
    u16 frames_left;
    u8 pad12[2];
    f32 scale_rate;
} RingEffectVars;

extern u8 *moby_spawn(s32, s32);
extern void func_00476C38(u8 *);
extern void moby_set_rgb(u8 *, s32, s32, s32);
extern void ring_effect_set_scale(u8 *, f32, f32);
extern void moby_update_bounds(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Spawns a tinted ring effect at pos, facing dir, that lasts `frames` frames. */
u8 *ring_effect_spawn(vu0_q pos, vu0_q dir, s32 frames, s32 color, f32 scale, f32 b, f32 c, f32 scale_rate, f32 e, f32 f) {
    u8 *moby = moby_spawn(0x20E2, 0x20);
    RingEffectVars *vars;
    vu0_q *mtx;
    f32 fade_step;
    s32 state, acc;
    s32 blue;

    if (moby == NULL)
        return NULL;
    vars = *(RingEffectVars **)(moby + 0xAC);
    func_00476C38(moby);
    blue = (color >> 16) & 0xFF;
    moby_set_rgb(moby, color & 0xFF, (color >> 8) & 0xFF, blue);
    fade_step = 127.0f / (f32)(s16)frames;
    *(f32 *)(moby + 0x70) *= scale;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0x40;
    mtx = (vu0_q *)(moby + 0xC0);
    *(vu0_q *)(moby + 0x10) = pos;
    vars->fade_step = fade_step;
    vars->alpha = 127.0f;
    vars->scale_rate = scale_rate;
    vars->f8 = e;
    vars->frames_left = frames;
    vars->fC = f;
    *(u16 *)(moby + 0x34) |= 0x104;
    vu0_quat_rows_apart(mtx, dir, state, acc); ring_effect_set_scale(moby, b, c);
    moby_update_bounds(moby);
    moby_set_state(moby, 0, -1);
    return moby;
}
