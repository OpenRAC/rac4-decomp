/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct {
    f32 end_size;
    f32 start_size;
    s16 total_life;
    u8 spin;
    u8 start_alpha;
    f32 velocity[3];
    f32 gravity;
} PData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q pos;
    PData sub;
} Part;
extern void particle_free(Part *);
extern s32 timer_tick_short(s16 *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}
/* Whether a point is outside the 2 to 1021 range on any axis. */
static __inline__ s32 outside(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f || vec_z(p) > 1021.0f) r = 1;
    return r;
}

/* Updates a bouncing spark particle and frees it when it leaves the world or dies. */
void particle_update_world_spark(Part *particle) {
    PData *data = &particle->sub;
    s32 age;
    s32 alpha;
    f32 blend;
    s32 full;
    s32 half;

    particle->roll += data->spin;
    age = data->total_life - particle->life;
    if (age < 6) {
        blend = (f32)age / 5.0f;
        particle->size = data->start_size + ((data->end_size + data->start_size) * 0.5f - data->start_size) * blend;
        half = data->start_alpha >> 1;
        full = data->start_alpha;
        alpha = (s32)((f32)full + (f32)(half - full) * blend);
    } else {
        blend = (f32)particle->life / (f32)(data->total_life - 6);
        particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * blend;
        alpha = (s32)((f32)(data->start_alpha >> 1) * blend + 0.0f);
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    {
        f32 *velocity = data->velocity;
        vu0_q step = join(vu0_load_pair(velocity[0], velocity[1]), vu0_load_pair(velocity[2], 0));

        particle->pos = vu0_add_xyz(particle->pos, step);
    }
    data->velocity[2] -= data->gravity;
    if (((f32 *)&particle->pos)[3] != 0.0f) {
        if (((f32 *)&particle->pos)[3] == 2.0f) {
            platform_carry_point(&particle->pos, &particle->pos, 0);
        }
        particle->pos = vu0_set_w(particle->pos, vu0_w_const(0x4000));
    }
    if ((outside(particle->pos) & 0xFF)) {
        particle_free(particle);
    } else if (timer_tick_short(&particle->life) != 0) {
        particle_free(particle);
    }
}
