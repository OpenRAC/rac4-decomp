/* cflags: -mno-split-addresses */
#include "pal/render_context.h"

typedef struct {
    u8 pad00[8];
    f32 value;
    f32 extent;
    u8 pad10[0x10];
    f32 position[4];
} EffectState;

typedef struct {
    u8 pad00[0x32];
    s16 height;
    u8 pad34[0x78];
    EffectState *state;
} EffectObject;

extern s32 func_004535C0(void *context, const f32 *position, f32 radius, f32 value);
extern void func_L01_004DC2A0(void *object, f32 scale);
extern void func_L01_004DC5D8(void *object, f32 first, f32 second);

static inline s32 query_effect(const EffectObject *object, const EffectState *state)
{
    return func_004535C0(&D_00222C28, state->position, (f32)object->height, state->extent * 2.0f);
}

void func_L01_004DC968(EffectObject *object)
{
    EffectState *state = object->state;

    if (state == NULL || query_effect(object, state) == -1) {
        return;
    }
    func_L01_004DC2A0(object, 1.0f);
    func_L01_004DC5D8(object, state->value, 0.0f);
}

void func_L01_004DC9F0(EffectObject *object)
{
    EffectState *state = object->state;
    f32 scale;

    if (state == NULL || query_effect(object, state) == -1) {
        return;
    }
    scale = 1.0f;
    func_L01_004DC2A0(object, scale);
    func_L01_004DC5D8(object, scale, state->value);
}
