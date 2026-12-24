/* Not matching yet: SIZE ours 364 / disc 356 (tools/try_func.py func_00491FC8 --diff). Not part of the build. */
/* cflags: -fno-opt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 f0, f1, f2, f3;
    s32 color;
    u8 spin, f9;
    s16 timer;
    f32 size;
    vu0_q pos;
    u8 data[1];
} Particle491FC8;

typedef struct {
    u8 pad0[0x10];
    s32 color_start, color_end;
    s16 max_timer, has_trail;
    f32 base_size;
} Spark491FC8;

extern Particle491FC8 *func_00490968(s32);
extern s32 func_001633D0(void);
extern u8 *D_00270954[];

/* Spawns a falling spark particle at pos moving with vel. */
void *func_00491FC8(vu0_q *pos, vu0_q *vel, s32 color_start, s32 color_end, s32 life, s32 has_trail, s32 texture,
                    s32 blend, f32 size, s32 range) {
    Particle491FC8 *part;
    Spark491FC8 *data;
    vu0_q v;
    if (life == 0) {
        return 0;
    }
    part = func_00490968(0xF);
    if (part != 0) {
        v = *pos;
        part->color = color_start;
        *(vu0_q *)((u8 *)part + 0x10) = v;
        v = vu0_set_w(v, vu0_upper((u64)vu0_word((f32)range) << 32));
        part->f9 = 0xA4;
        *(vu0_q *)((u8 *)part + 0x10) = v;
        if (blend != -1) {
            part->f3 = blend;
        } else {
            part->f3 = 0x48;
        }
        part->f1 = 0;
        part->size = size;
        part->spin = func_001633D0();
        if (texture != -1) {
            part->f2 = texture;
        } else {
            part->f2 = *D_00270954[0];
        }
        data = (Spark491FC8 *)((u8 *)part + 0x20);
        part->timer = life;
        data->has_trail = has_trail;
        data->max_timer = life;
        data->base_size = size;
        data->color_start = color_start;
        data->color_end = color_end;
        v = vu0_upper((u64)0x3B84E478 << 32);
        {
            vu0_q speed = *vel;
            *(vu0_q *)data = speed;
            *(vu0_q *)data = vu0_set_w(speed, v);
        }
    }
    return part;
}
