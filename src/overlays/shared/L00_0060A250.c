/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "ee_color.h"
typedef struct {
    u8 pad[2], frame, pad3;
    u32 color;
    s16 x, life;
    f32 size;
    vu0_q pos;
} Particle;
typedef struct {
    vu0_q velocity;
    s32 start, end, duration;
    f32 delta;
} State;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern s32 func_00453C68(s32, f32, s32);
extern u8 *D_L00_00276738[];
/* Moves a particle, grows it and blends its colour over its life; it fades out in its last six ticks and plays a strip of ten frames. */
void func_L00_0060A250(Particle *p) {
    State *s = (State *)(p + 1);
    p->pos = vu0_add_xyz(p->pos, s->velocity);
    if (func_00453508(&p->life)) {
        func_00490AC8(p);
        return;
    }
    p->size += s->delta;
    p->color = func_00453C68(s->end, (f32)p->life / s->duration, s->start);
    if (p->life < 6) {
        p->color = (p->color & ~ee_alpha(255)) | ee_alpha(p->life * (s32)(p->color >> 24) / 6);
    }
    p->frame = D_L00_00276738[0][(s->duration - p->life) * 10 / s->duration];
}
