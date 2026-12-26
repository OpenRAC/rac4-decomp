/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 length;
    f32 start_width;
    f32 f8;
    u16 fC;
} TrailData;

typedef struct {
    u8 type;
    u8 flags;
    u8 texture;
    u8 blend_mode;
    s32 color;
    u8 angle;
    u8 f9;
    u16 life;
    s32 fC;
    vu0_q position;
    vu0_q f20;
    TrailData f30;
} Particle;

extern Particle *particle_alloc(s32);
extern u8 *D_00298B28[];

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);
    vu0_q sum = vu0_sum_xyz(product, vu0_ones());

    product = vu0_sqrt_into(sum, saved, product);
    return product;
}

/* Makes a trail of a length behind a point, against the way it moves, with a width at each end.
   The own fields of the trail are set in a do block: plain statements swap the registers of life and alpha. */
Particle *particle_spawn_trail(vu0_q *position, vu0_q *way, s32 life, s32 color, s32 end_color, s32 alpha, s32 texture,
                            f32 width, f32 end_width, f32 size, f32 rate) {
    Particle *particle = particle_alloc(0x74);
    TrailData *trail;
    vu0_q tail;

    if (particle != 0) {
        particle->color = color;
        particle->fC = end_color;
        particle->f9 = 0x22;
        particle->blend_mode = 0x48;
        particle->flags = 3;
        particle->texture = D_00298B28[0][texture];
        trail = &particle->f30;
        vu0_store_x(&trail->length, length(*way));
        particle->position = *position;
        tail = vu0_resize_at(way, size);
        particle->f20 = vu0_sub_xyz(*position, tail);
        particle->f20 = vu0_set_w(particle->f20, vu0_w_float(end_width));
        particle->position = vu0_set_w(particle->position, vu0_w_float(width));
        particle->life = life;
        particle->angle = alpha;
        do {
            trail->start_width = width;
            trail->f8 = rate;
            trail->fC = particle->life;
        } while (0);
    }
    return particle;
}
