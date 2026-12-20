#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 floor;
    s32 ceiling;
    u8 pad10[9];
    u8 flags;
} Falloff;

extern s32 D_0021DE10;

/* Clamp to the end values, then apply linear or quadratic distance falloff. */
static inline s32 calculate_falloff(s32 base, const Falloff *params, s32 force_quadratic, f32 distance, f32 near, f32 far)
{
    s32 level;
    s32 drop_floor;
    level = D_0021DE10;
    drop_floor = 0;
    if (level == 0 || level >= 0x28)
        drop_floor = 1;
    if (drop_floor)
        base = 0;
    if (!(params->flags & 1) && !force_quadratic)
        goto linear;
    if (distance <= near) {
above:
        return params->ceiling;
    }
    if (far <= distance) {
below:
        return base;
    }
    {
        f32 dx, span;
        s32 height;
        dx = far - distance;
        span = far - near;
        height = params->ceiling - base;
        return base + (s32)((dx * dx) * (f32)height / (span * span));
    }
linear:
    if (distance <= near)
        goto above;
    if (far <= distance)
        goto below;
    {
        f32 dx = far - distance;
        f32 span = far - near;
        s32 height = params->ceiling - base;
        return base + (s32)(dx * (f32)height / span);
    }
}

s32 func_004E0148(const Falloff *address, s32 force_quadratic, f32 distance, f32 near, f32 far)
{
    return calculate_falloff(address->floor, address, force_quadratic, distance, near, far);
}
