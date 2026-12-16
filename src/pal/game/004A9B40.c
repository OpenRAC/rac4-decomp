/* cflags: @divpad -ffast-math */
#include "common.h"
#include "pal/menu_context.h"

typedef struct {
    s32 kind;
    u8 pad4[0x64];
    f32 timer;
    u8 pad6C[0x4C];
} State;

extern State D_00308208[];
extern s32 D_00221750;
extern s32 func_00505410(u32 handle, f32 amount);

/* Decay the timer for the active page and update its progress display. */
void func_004A9B40(void)
{
    State *state = &D_00308208[func_00505B20()];

    if (state->timer > 0.0f && state->kind == 2) {
        f32 remaining = state->timer - 0.033f;
        f32 duration = 5.0f;
        f32 unit;

        remaining = remaining > 0.0f ? remaining : 0.0f;
        state->timer = remaining;
        unit = remaining / duration;
        unit = unit < 1.0f ? unit : 1.0f;
        func_00505410(func_004A1A60(&D_00221750, 0x2F), unit);
    }
}
