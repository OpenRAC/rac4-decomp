/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0_fixed.h"
#include "ee_color.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
typedef struct { vu0_q v; } Vec;
typedef struct { Vec vel; s16 b; u8 pad12, count, phase, life, alpha, offset; s32 arg; f32 scale; } State;
typedef struct { u8 pad[2], frame, id; u32 color; u8 angle, tag; s16 time; f32 size; Vec pos; State state; } Particle;
typedef struct { vu0_q v; s32 owner; s32 flags; u8 f18, f19; s16 f1A; f32 f1C; s32 f20; } Hit;
extern u8 *particle_type_51_spawn(u8 *, u8, u8, s16, u8, u8, s32, f32, f32);
extern vu0_q func_004784B8(f32);
extern u32 func_00454480(u32, u32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 func_001633D8(void);
extern s32 coll_test_sphere(vu0_q *, s32, void *, Hit *, f32);
extern u8 *D_00276900[];
extern Particle *D_L00_00222658;
extern s32 game_frame_count;
extern u8 *D_0021EE38;

/* An emitter that spawns count particles a frame and hits what is near every tenth frame, then a particle that moves,
 * changes colour and size and turns; frees itself at the end of its life. */
void func_L00_006180C8(Particle *p) {
    State *s = &p->state;
    f32 t;
    s32 i;
    Vec v;

    switch (s->phase) {
    case 0: {
        Hit hit;
        for (i = 0; i < s->count; i++) {
            f32 fade;
            Vec *q = &v;
            v = p->pos;
            q->v = func_004784B8(0.05f);
            fade = 1.0f;
            if (p->time < 8) fade = p->time * 0.125f;
            particle_type_51_spawn((u8 *)q, 0, 1, s->b, s->count, s->life, s->arg, s->scale, fade);
        }
        if (timer_tick_short(&p->time)) particle_free(p);
        qzero_r(&hit.v);
        hit.owner = *(s32 *)(D_0021EE38 + 0x2EF0);
        hit.flags = 0x800;
        hit.f18 = 2;
        hit.f1A = 0x820;
        hit.f19 = 1;
        hit.f1C = 1.0f;
        hit.f20 = 0;
        if ((game_frame_count + s->offset) % 10 == 0) coll_test_sphere(&p->pos.v, 0x1000, 0, &hit, 0.2f);
        break;
    }
    case 1:
        p->pos.v = vu0_add_xyz(p->pos.v, p->state.vel.v);
        t = p->time;
        t = s->life - t; t /= s->life;
        p->color = func_00454480(((u32)s->alpha << 24) | 0x4060, ee_rgb(255, 175, 143), t);
        if (t < 0.6f) p->size += 10836.001f;
        else p->size -= 20160.0f;
        p->frame = D_00276900[0][func_001633D8() & 7];
        p->angle = ((p - D_L00_00222658) & 1) ? p->angle + 1 : p->angle - 1;
        if (timer_tick_short(&p->time)) particle_free(p);
        break;
    }
}
