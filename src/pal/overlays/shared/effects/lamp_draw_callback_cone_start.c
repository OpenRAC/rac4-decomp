/* cflags: -mno-split-addresses */
#include "pal/render_context.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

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

extern s32 effect_sphere_is_visible(void *context, const f32 *position, f32 radius, f32 value);
extern void lamp_draw_disc(void *object, f32 scale);
extern void lamp_draw_cone(void *object, f32 first, f32 second);

static inline s32 query_effect(const EffectObject *object, const EffectState *state)
{
    return effect_sphere_is_visible(&draw_camera, state->position, (f32)object->height, state->extent * 2.0f);
}

/* When the lamp is in view, draws its full disc and the cone from the fraction at pvars+8 down
   to 0. */
void lamp_draw_callback_cone_start(EffectObject *object)
{
    EffectState *state = object->state;

    if (state == NULL || query_effect(object, state) == -1) {
        return;
    }
    lamp_draw_disc(object, 1.0f);
    lamp_draw_cone(object, state->value, 0.0f);
}

/* When the lamp is in view, draws its full disc and the cone from 1 to the fraction at pvars+8. */
void lamp_draw_callback_cone_end(EffectObject *object)
{
    EffectState *state = object->state;
    f32 scale;

    if (state == NULL || query_effect(object, state) == -1) {
        return;
    }
    scale = 1.0f;
    lamp_draw_disc(object, scale);
    lamp_draw_cone(object, scale, state->value);
}
