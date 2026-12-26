/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x4];
    s32 state;
    u8 fade;
    u8 pad9[0x1];
    s16 timer;
    f32 scale;
    f32 rise;
    s32 color;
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

// Particle update: adds the sub fade and rise (to pos.z), multiplies the scale, then runs a two-phase alpha timer and frees the object when it ends.
void particle_update_rising_fade_in_out(Obj *o)
{
    Sub *s = &o->sub;
    vu0_q pos;
    vu0_q rise;

    o->fade += s->fade;
    pos = o->pos;
    /* qmtc2 takes a 64-bit GPR: widen the bits of the rise to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, %0, %1x"
            : "+j"(pos), "=&j"(rise)
            : "r"((s64)*(s32 *)&s->rise));
    o->pos = pos;
    o->scale *= s->scale;
    if (s->state == 0) {
        if (timer_tick_short(&o->timer) != 0) {
            s->state = 1;
            o->timer = 25;
            o->color = s->color | 0x7F000000;
        } else {
            o->color = (((s32)((8 - o->timer) * 12.0f) + 0x20) << 24) | s->color;
        }
    } else {
        if (timer_tick_short(&o->timer) != 0) {
            particle_free(o);
            return;
        }
        o->color = ((s32)(o->timer * 5.08f) << 24) | s->color;
    }
}
