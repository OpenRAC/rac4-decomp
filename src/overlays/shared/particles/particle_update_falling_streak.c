/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    f32 tail_length;
    f32 drag;
    s32 fC;
} StreakKind;

typedef struct {
    s32 f0;
    s32 color;
    u8 kind;
    u8 f9;
    union {
        s16 both;
        u8 part[2];
    } life;
    s32 tail_color;
    vu0_q pos;
    vu0_q tail_pos;
    vu0_q vel;
} StreakParticle;

extern StreakKind streak_kinds[];
extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);

/* v with its x (y) lane times k. */
static __inline__ vu0_q times_x(vu0_q v, vu0_q k) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

static __inline__ vu0_q times_y(vu0_q v, vu0_q k) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* Moves a falling particle on, slows it, and fades its two colors near the end of its life. */
void particle_update_falling_streak(StreakParticle *p) {
    s32 fade_frames = (u16)p->life.both >> 8;
    u32 life;

    p->life.both &= 0xFF;
    if (timer_tick_short(&p->life.both) != 0) {
        particle_free(p);
        return;
    }
    p->pos = vu0_add_xyz(p->pos, p->vel);
    life = p->life.part[0];
    p->life.both |= fade_frames << 8;
    {
        f32 drag = streak_kinds[p->kind].drag;
        f32 tail_length = streak_kinds[p->kind].tail_length;
        p->vel = times_x(p->vel, vu0_float_here(drag));
        p->vel = times_y(p->vel, vu0_float_here(drag));
        p->vel = vu0_sub_z(p->vel, vu0_float_here(vec_w(p->vel)));
        p->tail_pos = vu0_sub_xyz(p->pos, vu0_scale_xyz(p->vel, vu0_float_here(tail_length)));
        p->tail_pos = vu0_set_w(p->tail_pos, vu0_unit_r());
    }
    if (life < fade_frames) {
        f32 r = (f32)(s32)life / (f32)fade_frames;
        s32 alpha = (s32)(r * 128.0f) << 24;
        s32 head_rgb = p->color & 0xFFFFFF;
        s32 tail_rgb;

        p->color = alpha | head_rgb;
        alpha = (s32)(r * 96.0f) << 24;
        tail_rgb = p->tail_color & 0xFFFFFF;
        p->tail_color = alpha | tail_rgb;
    }
}
