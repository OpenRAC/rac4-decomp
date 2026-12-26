/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -ffast-math -Wuninitialized */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
typedef struct L41DescriptorState {
    u8 unknown00[0x64];
    f32 value64;
    s32 value68;
    u8 unknown6C[0xC];
    f32 value78;
    u8 unknown7C[4];
    s32 status80;
} L41DescriptorState;

typedef struct L41DescriptorObject {
    u8 unknown00[0x10];
    f32 position[4];
    u8 unknown20[0x8C];
    L41DescriptorState *state;
} L41DescriptorObject;

extern L41DescriptorObject *hill_moby_l41;

L41DescriptorObject *hill_moby_l41 = NULL;

s64 func_L41_004469F8(void);

s32 func_L41_00446900(void);

/* Only the address of the first byte of this effect context is used. */
extern u8 D_L41_002226A8[1];
extern s32 func_L41_004535C0(void *context, const f32 *position, f32 radius, f32 value);

s32 func_L41_00446748(void);

typedef struct { vu0_q rows[4]; } Matrix;
typedef struct {
    vu0_q pos, pad;
    Matrix matrix;
} Camera;
extern Camera D_L00_0022CD00;
extern s32 lerp_int(s32 first, s32 last, f32 fraction);

/* Fade the descriptor output over the eight units beyond its inner radius. */
s32 hill_get_fade_level(void)
{
    L41DescriptorObject *object = hill_moby_l41;
    L41DescriptorState *state;
    vu0_q scratch[2], ones, delta, sum;
    f32 distance, fraction;

    if (object == NULL)
        return 0;

    ones = vu0_ones();
    delta = vu0_sub_xyz(D_L00_0022CD00.pos, *(vu0_q *)object->position);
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
