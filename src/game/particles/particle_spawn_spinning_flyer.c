/* cflags: @stackargs -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q velocity;
    s32 color;
    s32 f14;
    s16 size;
    s16 f1A;
    f32 life;
} Motion;

typedef struct {
    u8 type;
    u8 flags;
    u8 texture;
    u8 blend_mode;
    s32 color;
    u8 angle;
    u8 f9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion f20;
} Particle;

extern Particle *particle_alloc(s32);
extern s32 random_next_int(void);
extern u8 *spinning_flyer_particle_textures[];

Particle *particle_spawn_spinning_flyer(vu0_q *position, vu0_q *velocity, s32 color, s32 value, f32 life, f32 rotation, s32 size,
                        s32 extra, s32 texture, s32 mode, s32 range) STACK_ARGS;

/* Spawns a particle that spins as it flies: its place (range in the w lane), way, colours, size and life. Mode and texture -1 are
 * the default ones. Returns it, or 0 when size is 0 or none is free. */
Particle *particle_spawn_spinning_flyer(vu0_q *position, vu0_q *velocity, s32 color, s32 value, f32 life, f32 rotation, s32 size,
                        s32 extra, s32 texture, s32 mode, s32 range) {
    Particle *particle;

    if (size == 0) {
        return 0;
    }
    particle = particle_alloc(0x5B);
    if (particle != 0) {
        Motion *motion;

        particle->position = *position;
        particle->position = vu0_set_w(particle->position, vu0_w_float((f32)range));
        particle->color = color;
        particle->f9 = 0xA4;
        if (mode != -1) {
            particle->blend_mode = mode;
        } else {
            particle->blend_mode = 0x48;
        }
        particle->flags = 0;
        particle->size = life;
        particle->angle = random_next_int();
        if (texture == -1) {
            particle->texture = spinning_flyer_particle_textures[0][0];
        } else {
            particle->texture = spinning_flyer_particle_textures[0][texture];
        }
        motion = &particle->f20;
        particle->life = size;
        motion->size = size;
        motion->life = life;
        motion->color = color;
        motion->f14 = value;
        motion->f1A = extra;
        motion->velocity = *velocity;
        motion->velocity = vu0_set_w(motion->velocity, vu0_w_float(rotation * 0.00027777778f));
    }
    return particle;
}
