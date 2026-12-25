/* cflags: @stackargs -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    s32 f10;
    s32 f14;
    s16 f18;
    s16 f1A;
    f32 f1C;
} Motion;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    vu0_q f10;
    Motion f20;
} Particle;

extern Particle *func_00491450(s32);
extern s32 func_001633D8(void);
extern u8 *D_L01_00298BC4[];

Particle *func_00494C08(vu0_q *position, vu0_q *velocity, s32 color, s32 value, f32 life, f32 rotation, s32 size,
                        s32 extra, s32 texture, s32 mode, s32 range) STACK_ARGS;

/* Spawns a particle that spins as it flies: its place (range in the w lane), way, colours, size and life. Mode and texture -1 are
 * the default ones. Returns it, or 0 when size is 0 or none is free. */
Particle *func_00494C08(vu0_q *position, vu0_q *velocity, s32 color, s32 value, f32 life, f32 rotation, s32 size,
                        s32 extra, s32 texture, s32 mode, s32 range) {
    Particle *particle;

    if (size == 0) {
        return 0;
    }
    particle = func_00491450(0x5B);
    if (particle != 0) {
        Motion *motion;

        particle->f10 = *position;
        particle->f10 = vu0_set_w(particle->f10, vu0_w_float((f32)range));
        particle->color = color;
        particle->f9 = 0xA4;
        if (mode != -1) {
            particle->f3 = mode;
        } else {
            particle->f3 = 0x48;
        }
        particle->f1 = 0;
        particle->fC = life;
        particle->f8 = func_001633D8();
        if (texture == -1) {
            particle->f2 = D_L01_00298BC4[0][0];
        } else {
            particle->f2 = D_L01_00298BC4[0][texture];
        }
        motion = &particle->f20;
        particle->fA = size;
        motion->f18 = size;
        motion->f1C = life;
        motion->f10 = color;
        motion->f14 = value;
        motion->f1A = extra;
        motion->f0 = *velocity;
        motion->f0 = vu0_set_w(motion->f0, vu0_w_float(rotation * 0.00040000002f));
    }
    return particle;
}
