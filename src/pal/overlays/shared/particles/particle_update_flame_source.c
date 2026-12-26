/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0_fixed.h"
#include "ee_color.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
typedef struct { vu0_q v; } Vec;
typedef struct { Vec vel; s16 b; u8 pad12, count, phase, life, alpha, offset; s32 arg; f32 scale; } State;
typedef struct { u8 pad[2], frame, id; u32 color; u8 angle, tag; s16 time; f32 size; Vec pos; State state; } Particle;
typedef struct { vu0_q v; s32 owner; s32 flags; u8 kind, count; s16 f1A; f32 damage; s32 f20; } Hit;
extern u8 *particle_type_51_spawn(u8 *, u8, u8, s16, u8, u8, s32, f32, f32);
extern vu0_q vector_random_in_box(f32);
extern u32 color_mix_pal(u32, u32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 random_next_int(void);
extern s32 coll_test_sphere(vu0_q *, s32, void *, Hit *, f32);
extern u8 *D_00276900[];
extern Particle *particle_pool_l00;
extern s32 game_frame_count;
extern u8 *local_hero;

/* An emitter that spawns count particles a frame and hits what is near every tenth frame, then a particle that moves,
 * changes colour and size and turns; frees itself at the end of its life. */
void particle_update_flame_source(Particle *p) {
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
            q->v = vector_random_in_box(0.05f);
            fade = 1.0f;
            if (p->time < 8) fade = p->time * 0.125f;
            particle_type_51_spawn((u8 *)q, 0, 1, s->b, s->count, s->life, s->arg, s->scale, fade);
        }
        if (timer_tick_short(&p->time)) particle_free(p);
        qzero_r(&hit.v);
        hit.owner = *(s32 *)(local_hero + 0x2EF0);
        hit.flags = 0x800;
        hit.kind = 2;
        hit.f1A = 0x820;
        hit.count = 1;
        hit.damage = 1.0f;
        hit.f20 = 0;
        if ((game_frame_count + s->offset) % 10 == 0) coll_test_sphere(&p->pos.v, 0x1000, 0, &hit, 0.2f);
        break;
    }
    case 1:
        p->pos.v = vu0_add_xyz(p->pos.v, p->state.vel.v);
        t = p->time;
        t = s->life - t; t /= s->life;
        p->color = color_mix_pal(((u32)s->alpha << 24) | 0x4060, ee_rgb(255, 175, 143), t);
        if (t < 0.6f) p->size += 10836.001f;
        else p->size -= 20160.0f;
        p->frame = D_00276900[0][random_next_int() & 7];
        p->angle = ((p - particle_pool_l00) & 1) ? p->angle + 1 : p->angle - 1;
        if (timer_tick_short(&p->time)) particle_free(p);
        break;
    }
}
