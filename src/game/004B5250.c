#include "common.h"
typedef struct {
    s32 unknown00;
    s32 phase;
    f32 current;
    f32 target;
    s32 f10;
    s32 color;
    u8 pad18[8];
    f32 progress;
    u8 unknown24;
    u8 flag25;
    u8 pad26[2];
    s32 f28;
    u8 update;
    u8 pad2D[3];
    f32 accumulator;
    s32 f34;
} D_00309840_t;
extern D_00309840_t D_00309840[];

extern s32 D_00221758;
extern f32 func_00475710(f32 value, f32 lower, f32 upper);
extern f32 func_004756D0(f32 first, f32 last, f32 fraction);
extern f32 func_00498580(f32 value, f32 scale, f32 low, f32 high);
extern s32 func_00453C68(s32 color, s32 target, f32 blend);
extern s32 func_004A1A60(s32 *group, s32 id);
extern s32 func_00505328(s32 handle, u32 value);

/* Blend item 5's colour while current is below 0.6, otherwise clear the accumulator. */
void func_004B5250(void) {
    D_00309840_t *state;
    s32 color;
    f32 *slot;
    f32 spread;
    f32 step;
    f32 shaped;
    f32 span;

    state = &D_00309840[0];
    color = state->f10;
    slot = &state->accumulator;
    if (state->current < 0.6f) {
        spread = func_00475710(state->current, 0.0f, 0.6f);
        step = func_004756D0(0.01f, 0.2f, 1.0f - spread);
        *slot += step;
        shaped = func_00498580(*slot, 0.5f, 0.2f, 0.3f);
        span = func_00475710(state->current, 0.6f, 0.0f);
        color = func_00453C68(color, func_00453C68(color, 0x80FFFFFF, span), shaped);
    } else {
        *slot = 0.0f;
    }
    func_00505328(func_004A1A60(&D_00221758, 5), color);
}
