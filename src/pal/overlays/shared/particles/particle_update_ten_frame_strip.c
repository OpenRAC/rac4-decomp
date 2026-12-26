/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "ee_color.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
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
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 color_mix_pal(s32, f32, s32);
extern u8 *ten_frame_particle_textures[];
void particle_update_ten_frame_strip(Particle *p) {
    State *s = (State *)(p + 1);
    p->pos = vu0_add_xyz(p->pos, s->velocity);
    if (timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    p->size += s->delta;
    p->color = color_mix_pal(s->end, (f32)p->life / s->duration, s->start);
    if (p->life < 5) {
        p->color = (p->color & ~ee_alpha(255)) | ee_alpha(p->life * (s32)(p->color >> 24) / 5);
    }
    p->frame = ten_frame_particle_textures[0][(s->duration - p->life) * 10 / s->duration];
}
