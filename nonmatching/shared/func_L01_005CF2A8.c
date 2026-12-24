/* Not matching yet: BYTES 108/352 (tools/try_func.py func_L01_005CF2A8 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0;
    u8 type;
    u8 sprite;
    u8 flags;
    u32 color;
    u8 angle;
    u8 mode;
    s16 life;
    u32 fade;
    vu0_q position;
    vu0_q tail;
    vu0_q velocity;
} Streak;

extern Streak *func_00490968(s32);
extern u8 *D_00298AD4;
extern s32 D_0021DDB4;

static __inline__ u64 bits_hi(f32 f) {
    u64 r;
    __asm__("mfc1 %0, %1" : "=r"(r) : "f"(f));
    return r << 32;
}

static __inline__ vu0_q w_of(f32 f) {
    return vu0_upper(bits_hi(f));
}

/* Spawns a streak particle with a velocity, a fade colour and a lifetime. */
Streak *func_L01_005CF2A8(vu0_q *position, vu0_q *velocity, s32 life, s32 color, f32 size, f32 a, f32 b, f32 tailSize) {
    Streak *particle;
    vu0_q v;
    vu0_q p;

    particle = func_00490968(0x5F);
    if (particle == 0) {
        return 0;
    }
    {
        color = color & 0xFFFFFF;
        particle->color = color | 0x80000000;
        particle->fade = color | 0x60000000;
        particle->mode = 0x22;
        particle->flags = 0x48;
        particle->type = 3;
        particle->sprite = *D_00298AD4;
        v = *velocity;
        particle->velocity = v;
        particle->velocity = vu0_set_w(v, w_of(size));
        p = *position;
        particle->position = p;
        particle->tail = *position;
        particle->life = life;
        particle->angle = particle->life - 5;
        if (D_0021DDB4 == 2) {
            particle->position = vu0_set_w(p, vu0_w_bits(0x3C23D70A));
        } else {
            particle->position = vu0_set_w(p, vu0_w_bits(0x3CF5C28F));
        }
        particle->tail = vu0_set_w(particle->tail, w_of(tailSize));
    }
    return particle;
}
