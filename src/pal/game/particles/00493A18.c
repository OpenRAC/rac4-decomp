/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, fC;
    u8 f10, f11, f12, f13;
    f32 f14, f18;
    s16 f1C, f1E;
} State;

typedef struct {
    u8 f0, f1, frame, f3;
    u32 color;
    u8 angle, f9;
    s16 life;
    f32 size;
    vu0_q position;
    State state;
} Particle;

extern Particle *func_00491450(s32);
extern s32 func_00472E40(s32);
extern u8 *D_00270AC8[];

/* Create a spark that fades from one colour. */
Particle *func_00493A18(vu0_q *position, vu0_q *velocity, s32 life, s32 delay, s32 color, s32 speed, f32 size, f32 a, f32 b, f32 c, f32 w)
{
    Particle *particle = func_00491450(0x2C);

    if (particle) {
        State *state;

        particle->position = *position;
        particle->size = size;
        particle->color = (delay << 24) | color;
        particle->position = vu0_set_w(particle->position, vu0_w_float(w));
        particle->f9 = 0x44;
        particle->f3 = 0x48;
        particle->f1 = 0;

        particle->angle = func_00472E40(0xFF);
        particle->frame = *D_00270AC8[0];
        state = &particle->state;
        particle->life = life;

        vec_unpack(&state->x, *velocity);
        state->f10 = speed * 1.2f;
        state->f14 = a * 1.2f;
        state->f18 = (b - 1.0f) * 1.2f + 1.0f;
        state->f11 = color;
        state->f12 = color >> 8;
        state->f13 = color >> 16;
        state->f1C = life;
        state->f1E = delay;
        state->fC = c;
    }
    return particle;
}
