/* cflags: @stackargs -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q speed;
    s32 color_start, color_end;
    s16 max_timer, has_trail;
    f32 base_size;
} Spark;

typedef struct {
    u8 type, flags, texture, blend_mode;
    s32 color;
    u8 spin, f9;
    s16 timer;
    f32 size;
    vu0_q pos;
    Spark f20;
} Particle;


extern Particle *particle_alloc(s32);
extern s32 random_next_int(void);
extern u8 *falling_spark_particle_textures[];

void *particle_spawn_falling_spark(vu0_q *pos, vu0_q *vel, s32 color_start, s32 color_end, s32 life, s32 has_trail, s32 texture, s32 blend, f32 size, s32 range) STACK_ARGS;

/* Spawns a falling spark particle at pos moving with vel. */
void *particle_spawn_falling_spark(vu0_q *pos, vu0_q *vel, s32 color_start, s32 color_end, s32 life, s32 has_trail, s32 texture,
                    s32 blend, f32 size, s32 range) {
    Particle *part;
    Spark *data;
    vu0_q v, speed;
    if (life == 0) {
        return 0;
    }
    part = particle_alloc(0xF);
    if (part != 0) {
        v = *pos;
        part->color = color_start;
        part->pos = v;
        v = vu0_set_w(v, vu0_w_float((f32)range));
        part->f9 = 0xA4;
        part->pos = v;
        if (blend != -1) {
            part->blend_mode = blend;
        } else {
            part->blend_mode = 0x48;
        }
        part->flags = 0;
        part->size = size;
        part->spin = random_next_int();
        if (texture == -1) {
            part->texture = *falling_spark_particle_textures[0];
        } else {
            part->texture = texture;
        }
        data = &part->f20;
        part->timer = life;
        data->max_timer = life;
        data->base_size = size;
        data->color_start = color_start;
        data->color_end = color_end;
        data->has_trail = has_trail;
        speed = *vel;
        data->speed = speed;
        data->speed = vu0_set_w(speed, vu0_w_bits(0x3BBF5D79));
    }
    return part;
}
