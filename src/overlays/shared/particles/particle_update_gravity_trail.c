/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 type, flags, texture, blend_mode;
    u32 color;
    u8 fade_frames, b9;
    s16 life;
    u32 tail_color;
    vu0_q pos;
    vu0_q tail_pos;
    vu0_q velocity;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 rand_below(s32);
extern u8 *gravity_trail_particle_textures[];

/* Moves a trail particle by its velocity, keeps its tail a fixed length behind, applies gravity and fades it out at
 * the end of its life. */
void particle_update_gravity_trail(Particle *p) {
    vu0_q *velocity = &p->velocity;
    vu0_q old, pos, trail;
    s32 alpha;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    p->texture = gravity_trail_particle_textures[0][rand_below(2)];
    old = p->pos;
    p->pos = vu0_add_xyz(old, *velocity);
    trail = vu0_sub_xyz(p->pos, old);
    trail = vu0_resize_at(&trail, 0.9f);
    pos = vu0_sub_xyz(p->pos, trail);
    p->tail_pos = pos;
    pos = vu0_set_w(pos, vu0_w_const(0x4000));
    p->tail_pos = pos;
    *velocity = vu0_sub_z(*velocity, vu0_float_x(vec_w(*velocity)));
    if (p->life < p->fade_frames) {
        alpha = (s32)((f32)p->life / (f32)p->fade_frames * 127.0f);
        p->color = (alpha << 24) | (p->color & 0xFFFFFF);
        p->tail_color = (alpha << 24) | (p->tail_color & 0xFFFFFF);
    }
}
