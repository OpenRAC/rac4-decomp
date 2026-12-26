/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 alpha;
    f32 fade_step;
    f32 f8;
    f32 fC;
    u16 frames_left;
    u8 pad12[2];
    f32 scale_rate;
} RingEffectVars;

extern u8 *moby_spawn_pal(s32, s32);
extern void func_00477558(u8 *);
extern void moby_set_rgb_pal(u8 *, s32, s32, s32);
extern void ring_effect_set_scale(u8 *, f32, f32);
extern void moby_update_bounds(u8 *);
extern void func_00474368(u8 *, s32, s32);

/* The matrix of the quaternion q by the VU0 program at 0xD28, stored to rows. No operand for ACC: the call stands between a div and its mflo. */
#define quat_rows(rows, q)                                                             \
    {                                                                                  \
        s32 in_, out_;                                                                 \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                 \
        __asm__("vcallms 0xD28\n\tvnop" : "=h"(out_) : "0"(in_) : "vf27", "vf28", "vf29"); \
        __asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(out_));                      \
        __asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(out_));                      \
        __asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(out_));                      \
    }

/* Spawns a tinted ring effect at pos, facing dir, that lasts `frames` frames. */
u8 *ring_effect_spawn(vu0_q pos, vu0_q dir, s32 frames, s32 color, f32 scale, f32 b, f32 c, f32 scale_rate, f32 e, f32 f) {
    u8 *moby = moby_spawn_pal(0x20E2, 0x20);
    RingEffectVars *vars;
    vu0_q *mtx;
    f32 fade_step;
    s32 blue;


    if (moby == NULL)
        return NULL;
    vars = *(RingEffectVars **)(moby + 0xAC);
    func_00477558(moby);

    blue = (color >> 16) & 0xFF;
    moby_set_rgb_pal(moby, color & 0xFF, (color >> 8) & 0xFF, blue);
    frames = (frames * 5 + 2) / 6;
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
    quat_rows(mtx, dir); ring_effect_set_scale(moby, b, c);
    moby_update_bounds(moby);
    func_00474368(moby, 0, -1);
    return moby;
}
