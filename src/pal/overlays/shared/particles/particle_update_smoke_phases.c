/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 @divpad */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 color;
    s32 state;
    u8 fade;
    u8 pad9[0x1];
    u8 alpha;
    u8 time;
    f32 scale;
    vu0_q rise;
} Sub;

typedef struct {
    u8 pad0[0x4];
    s32 color;
    u8 fade;
    u8 pad9[0x1];
    s16 timer;
    f32 scale;
    vu0_q pos;
    Sub sub;
} Obj;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* Particle update: adds the fade and the step, grows, then runs the alpha through its states and frees the object. */
void particle_update_smoke_phases(Obj *o)
{
    Sub *s = &o->sub;
    f32 w;

    o->fade += s->fade;
    o->pos = vu0_add_xyz(o->pos, s->rise);
    w = vec_w(o->pos);
    if (w != 0.0f) {
        if (w == 2.0f) {
            platform_carry_point(&o->pos, &o->pos, 0);
        }
        o->pos = vu0_set_w(o->pos, vu0_w_const(0x4000));
    }
    o->scale *= (s->scale - 1.0f) * 1.2f + 1.0f;
    if (s->state == 0) {
        if (timer_tick_short(&o->timer) != 0) {
            s->state = 1;
            o->timer = 17;
            o->color = s->color | 0x7F000000;
        } else {
            o->color = (((s32)((8 - o->timer) * 12.0f) + 0x20) << 24) | s->color;
        }
    } else if (s->state == 2) {
        f32 part;

        if (timer_tick_short(&o->timer) != 0) {
            particle_free(o);
            return;
        }
        part = (f32)o->timer / s->time;
        o->color = ((s32)(s->alpha * part + 0.0f) << 24) | (s->color & 0xFFFFFF);
    } else if (s->state == 3) {
        f32 part;

        timer_tick_short(&o->timer);
        part = (s->time - o->timer) / vu0_lane_w(s->rise);
        part = fmin_asm(part, 1.0f);
        o->color = ((s32)(s->alpha * part + 0.0f) << 24) | (s->color & 0xFFFFFF);
        if (s->time - o->timer >= (s32)vu0_lane_w(s->rise)) {
            s->time = s->time - (s32)vu0_lane_w(s->rise);
            s->state = 2;
        }
    } else {
        if (timer_tick_short(&o->timer) != 0) {
            particle_free(o);
            return;
        }
        o->color = ((s32)(o->timer * 7.4705882f) << 24) | s->color;
    }
}
