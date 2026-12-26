/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    u8 pad000[0x10A];
    u8 f10A;
    u8 pad10B[0x118 - 0x10B];
    f32 start_yaw;
    f32 yaw_velocity;
    f32 direction;
} TimedTurnerVars;

typedef struct {
    u8 pad00[0x20];
    u8 mode;
    u8 pad21[0xAC - 0x21];
    TimedTurnerVars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern f32 angle_add_pal(f32, f32);
extern f32 timed_turner_get_progress(Moby *);
extern f32 lerp_float_pal(f32, f32, f32);
extern void angle_approach_accel_pal(f32 *, f32, f32 *, f32, f32, f32, s32);

static inline f32 per_frame(f32 value, f32 step)
{
    return value * step;
}

/* Turns the moby's yaw towards its target, with a speed that ramps with its turn factor. A
   nonzero second argument aims back at the start yaw. */
void timed_turner_rotate(Moby *moby, s32 returning)
{
    TimedTurnerVars *vars = moby->vars;
    f32 target;
    f32 speed;

    if (moby->mode == 6 && vars->f10A != 0)
        return;
    if (moby->mode == 1) {
        vars->direction += 1440.0f;
    } else if (moby->mode == 2) {
        vars->direction -= 1440.0f;
    }
    {
        f32 v = vars->direction;

        v = MIN(v, 1.0f);
        vars->direction = MAX(v, -1.0f);
    }
    if (returning != 0) {
        target = vars->start_yaw;
    } else {
        target = angle_add_pal(moby->yaw, vars->direction >= 0.0f ? 50.2654839f : -50.2654839f);
    }
    speed = lerp_float_pal(360.0f, 1440.0f, timed_turner_get_progress(moby));
    speed = per_frame(speed * fabs_asm(vars->direction) * 0.0174532924f, 0.020000001f);
    angle_approach_accel_pal(&moby->yaw, target, &vars->yaw_velocity, 0.010053097f, 0.010053097f, speed,
                  vars->direction >= 0.0f ? 1 : -1);
}
