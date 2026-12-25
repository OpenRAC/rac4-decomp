#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x310];
    vu0_q position;
    void *target;
} TargetState;

typedef struct {
    u8 pad0[0xAC];
    TargetState *state;
} Object;

extern f32 func_L01_0064EEA8(f32 scale);
extern vu0_q projectile_lead_target(Object *, void *, vu0_q, f32, f32);

/* Refresh the position using a zero offset when a target is present. */
void func_L01_004C80D0(Object *object)
{
    TargetState *state = object->state;

    if (state->target) {
        f32 scale = func_L01_0064EEA8(1.2500001f);
        u64 xy = vu0_xy_zero();
        u64 zw = vu0_zw_const(0);
        vu0_q offset = vu0_pack(xy, zw);
        state->position = projectile_lead_target(object, state->target, offset, scale, 0.0f);
    }
}
