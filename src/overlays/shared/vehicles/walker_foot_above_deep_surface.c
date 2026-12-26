#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC8];
    s16 surface[(0x270 - 0xC8) / 2];
    vu0_q feet[4]; /* z is the time from which the entry counts */
    u8 pad2B0[4];
    f32 ground[4];
} WalkerVars;

extern s32 surface_is_deep(s32);

static inline s32 past(f32 time, const vu0_q *row)
{
    s32 result = 1;

    if (!(time + 16.1f < vu0_lane_z(*row))) {
        result = 0;
    }
    return result;
}

/* Tells whether the entry of the object's slot may be used. */
s32 walker_foot_above_deep_surface(WalkerVars *vars, s32 index, s32 *override)
{
    if (surface_is_deep(override ? *override : vars->surface[index]) == 0) {
        return 0;
    }
    if (vars->ground[index] > 0.0f) {
        u8 early = past(vars->ground[index], &vars->feet[index]);
        if (early) {
            return 0;
        }
    }
    return 1;
}
