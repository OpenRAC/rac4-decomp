/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 start;
    s32 end;
    s32 start_color;
    s32 end_color;
    s16 fade_in;
    s16 blend;
    s16 fade_out;
    s16 start_size;
    s16 end_size;
} Vars;

typedef struct {
    u8 type;
    u8 flags;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern u8 *particle_texture_lists[];
extern u8 *particle_smoke_texture_frames[];
extern f32 rand_range(f32, f32);
extern void vector_pack_bytes(vu0_q, s32 *);
extern vu0_q vector_unpack_scaled_bytes(s32 *);

void particle_init_blended(Particle *particle, vu0_q *position, vu0_q *start, vu0_q *end, s32 start_color, s32 end_color, s32 fade_in, s32 blend, s32 fade_out, s32 texture) STACK_ARGS;

/* Sets up a particle that fades in at its first velocity and size, blends velocity, size and colour to the second ones,
   then fades out. Texture -1 is the default one; bit 16 selects additive drawing. */
void particle_init_blended(Particle *particle, vu0_q *position, vu0_q *start, vu0_q *end, s32 start_color, s32 end_color,
                   s32 fade_in, s32 blend, s32 fade_out, s32 texture)
{
    Vars *vars;

    particle->position = *position;
    particle->size = 0.0f;
    particle->color = start_color;
    particle->flags = 0;
    particle->kind = 0x44;
    particle->render = 0x44;
    particle->angle = (s32)rand_range(particle->size, 255.0f);
    if (texture == -1) {
        particle->texture = particle_smoke_texture_frames[0][0];
    } else {
        particle->texture = particle_texture_lists[texture & 0xFFFF][0];
        if (texture & 0x10000) {
            particle->render = 0x48;
        }
    }
    particle->life = fade_in;
    vars = &particle->vars;
    vars->start_size = vu0_lane_w(*start) * 210000.0f / 1000.0f;
    vars->end_size = vu0_lane_w(*end) * 210000.0f / 1000.0f;
    vector_pack_bytes(*start, &vars->start);
    vector_pack_bytes(*end, &vars->end);
    vector_unpack_scaled_bytes(&vars->start);
    vector_unpack_scaled_bytes(&vars->end);
    vars->start_color = start_color;
    vars->end_color = end_color;
    vars->fade_in = fade_in;
    vars->blend = blend;
    vars->fade_out = fade_out;
}
