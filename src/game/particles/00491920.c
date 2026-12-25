/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"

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
    u8 f1;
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

extern u8 *D_00270918[];
extern u8 *D_00270974[];
extern f32 rand_range(f32, f32);
extern void vector_pack_bytes(vu0_q, s32 *);
extern vu0_q func_00478F50(s32 *);

void func_00491920(Particle *particle, vu0_q *position, vu0_q *start, vu0_q *end, s32 start_color, s32 end_color, s32 fade_in, s32 blend, s32 fade_out, s32 texture) STACK_ARGS;

/* Sets up a particle that fades in at its first velocity and size, blends velocity, size and colour to the second ones,
   then fades out. Texture -1 is the default one; bit 16 selects additive drawing. */
void func_00491920(Particle *particle, vu0_q *position, vu0_q *start, vu0_q *end, s32 start_color, s32 end_color,
                   s32 fade_in, s32 blend, s32 fade_out, s32 texture)
{
    Vars *vars;

    particle->position = *position;
    particle->size = 0.0f;
    particle->color = start_color;
    particle->f1 = 0;
    particle->kind = 0x44;
    particle->render = 0x44;
    particle->angle = (s32)rand_range(particle->size, 255.0f);
    if (texture == -1) {
        particle->texture = D_00270974[0][0];
    } else {
        particle->texture = D_00270918[texture & 0xFFFF][0];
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
    func_00478F50(&vars->start);
    func_00478F50(&vars->end);
    vars->start_color = start_color;
    vars->end_color = end_color;
    vars->fade_in = fade_in;
    vars->blend = blend;
    vars->fade_out = fade_out;
}
