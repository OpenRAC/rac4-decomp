#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x4A];
    s16 index;
    u8 pad4C[0x90 - 0x4C];
    f32 scale;
} ObjectState;

typedef struct {
    u8 pad00[0xC];
    f32 extent;
    u8 pad10[0xAC - 0x10];
    ObjectState *vars;
    u8 padB0[0x50];
} PoolObject;

extern PoolObject *D_00222D14;
extern s32 D_0021DDB8;
extern vu0_q func_L01_00440E68(PoolObject *object);
extern s32 func_L01_004477F0(PoolObject *object, vu0_q vector, s16 *index, f32 w, f32 scale);

s32 func_L01_00440FC0(PoolObject *object)
{
    s32 frame = (object - D_00222D14) + D_0021DDB8;
    vu0_q value;
    ObjectState *state;
    f32 w;

    if (frame % 10 > 0)
        return 0;

    value = func_L01_00440E68(object);
    w = vec_w(value);
    state = object->vars;
    object->extent = w * 1024.0f * 1.5f;
    return func_L01_004477F0(object, value, &state->index, w, state->scale);
}
