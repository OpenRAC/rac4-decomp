/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -ffast-math -Wuninitialized */
#include "vu0.h"
#include "pal/l41_descriptor_state.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

L41DescriptorObject *hill_moby_l41 = NULL;

/* Returns 144 when the active hill moby has a valid cuboid index, otherwise 0. */
s64 func_L41_004469F8(void)
{
    s32 result;

    if (hill_moby_l41 == NULL)
        return 0;
    result = 144;
    if (hill_moby_l41->state->status80 < 0)
        return 0;
    return result;
}

/* Returns the value at pvars+0x68 of the active hill moby (its current color), or 0 when there
   is none. */
s32 hill_get_color(void)
{
    if (hill_moby_l41 == NULL)
        return 0;
    return hill_moby_l41->state->value68;
}

/* Only the address of the first byte of this effect context is used. */
extern u8 draw_camera_l41[1];
extern s32 effect_sphere_is_visible(void *context, const f32 *position, f32 radius, f32 value);

s32 func_L41_00446748(void)
{
    L41DescriptorObject *object = hill_moby_l41;
    L41DescriptorState *state;

    if (object == NULL)
        return 0;
    state = object->state;
    if (state->status80 < 0)
        return 0;

    return effect_sphere_is_visible(draw_camera_l41, object->position, 40.0f, state->value78) != -1;
}

typedef struct { vu0_q rows[4]; } Matrix;
typedef struct {
    vu0_q pos, pad;
    Matrix matrix;
} Camera;
extern Camera D_L00_0022CAC0;
extern s32 lerp_int(s32 first, s32 last, f32 fraction);

/* Fade the descriptor output over the eight units beyond its inner radius. */
s32 func_L41_00446920(void)
{
    L41DescriptorObject *object = hill_moby_l41;
    L41DescriptorState *state;
    vu0_q scratch[2], ones, delta, sum;
    f32 distance, fraction;

    if (object == NULL)
        return 0;

    ones = vu0_ones();
    delta = vu0_sub_xyz(D_L00_0022CAC0.pos, *(vu0_q *)object->position);
    do {
        state = object->state;
        delta = vu0_square(delta);
    } while (0);
    sum = vu0_sum_xyz(delta, ones);
    scratch[1] = vu0_length_x(&scratch[0], sum, delta);
    distance = vu0_read_x(scratch[1]) - state->value78;
    if (distance < 32.0f) {
        fraction = 1.0f;
    } else {
        fraction = (distance - 32.0f) * 0.125f;
        fraction = fraction < 1.0f ? fraction : 1.0f;
        fraction = fraction > 0.0f ? fraction : 0.0f;
        fraction = 1.0f - fraction;
    }
    return lerp_int(0, 40, state->value64 * fraction);
}
