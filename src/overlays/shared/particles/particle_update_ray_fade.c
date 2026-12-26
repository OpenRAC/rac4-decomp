/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3;
    u32 color;
    u8 spin;
    u8 pad9;
    s16 life;
    u32 endColor;
    vu0_q head;
    vu0_q end;
    vu0_q velocity;
} Ray;

extern u8 *ray_fade_particle_textures[];
extern s32 timer_tick_short(s16 *);
extern void particle_free(Ray *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* Moves a ray particle by its velocity with its other end a fixed length behind, fading both ends in the last
 * frames; frees it when the timer ends. */
void particle_update_ray_fade(Ray *p) {
    vu0_q old, head, trail, velocity;
    s32 alpha;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        p->texture = *ray_fade_particle_textures[0];
        velocity = p->velocity;
        old = p->head;
        head = vu0_add_xyz(old, velocity);
        p->head = head;
        trail = vu0_sub_xyz(head, old);
        trail = vu0_resize_at(&trail, vec_w(velocity) * 1.35f);
        p->end = vu0_sub_xyz(p->head, trail);
        platform_carry_point(&p->head, &p->head, 0);
        platform_carry_point(&p->end, &p->end, 0);
        if (p->life < p->spin) {
            alpha = (f32)p->life / (f32)p->spin * 127.0f;
            p->color = (alpha << 24) | (p->color & 0xFFFFFF);
            p->endColor = (alpha << 24) | (p->endColor & 0xFFFFFF);
        }
    }
}
