/* cflags: @stackargs -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"

typedef struct {
    vu0_q speed;
    s32 color_start, color_end;
    s16 max_timer, has_trail;
    f32 base_size;
} Spark;

typedef struct {
    u8 f0, f1, f2, f3;
    s32 color;
    u8 spin, f9;
    s16 timer;
    f32 size;
    vu0_q pos;
    Spark f20;
} Particle;


extern Particle *func_00490968(s32);
extern s32 func_001633D0(void);
extern u8 *D_00270954[];

void *func_00491FC8(vu0_q *pos, vu0_q *vel, s32 color_start, s32 color_end, s32 life, s32 has_trail, s32 texture, s32 blend, f32 size, s32 range) STACK_ARGS;

/* Spawns a falling spark particle at pos moving with vel. */
void *func_00491FC8(vu0_q *pos, vu0_q *vel, s32 color_start, s32 color_end, s32 life, s32 has_trail, s32 texture,
                    s32 blend, f32 size, s32 range) {
    Particle *part;
    Spark *data;
    vu0_q v, speed;
    if (life == 0) {
        return 0;
    }
    part = func_00490968(0xF);
    if (part != 0) {
        v = *pos;
        part->color = color_start;
        part->pos = v;
        v = vu0_set_w(v, vu0_w_float((f32)range));
        part->f9 = 0xA4;
        part->pos = v;
        if (blend != -1) {
            part->f3 = blend;
        } else {
            part->f3 = 0x48;
        }
        part->f1 = 0;
        part->size = size;
        part->spin = func_001633D0();
        if (texture == -1) {
            part->f2 = *D_00270954[0];
        } else {
            part->f2 = texture;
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
        data->speed = vu0_set_w(speed, vu0_w_bits(0x3B84E478));
    }
    return part;
}
