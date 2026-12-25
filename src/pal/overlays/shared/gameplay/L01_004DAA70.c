/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    u8 pad000[0x10A];
    u8 f10A;
    u8 pad10B[0x118 - 0x10B];
    f32 start_yaw;
    f32 yaw_velocity;
    f32 direction;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 mode;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern f32 func_00454328(f32, f32);
extern f32 func_L01_004DAD90(Moby *);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_004767E0(f32 *, f32, f32 *, f32, f32, f32, s32);

static inline f32 per_frame(f32 value, f32 step)
{
    return value * step;
}

/* Turns the moby's yaw towards its target, with a speed that ramps with its turn factor. A
   nonzero second argument aims back at the start yaw. */
void func_L01_004DAA70(Moby *moby, s32 returning)
{
    Vars *vars = moby->vars;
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
        target = func_00454328(moby->yaw, vars->direction >= 0.0f ? 50.2654839f : -50.2654839f);
    }
    speed = func_00475FB0(360.0f, 1440.0f, func_L01_004DAD90(moby));
    speed = per_frame(speed * fabs_asm(vars->direction) * 0.0174532924f, 0.020000001f);
    func_004767E0(&moby->yaw, target, &vars->yaw_velocity, 0.010053097f, 0.010053097f, speed,
                  vars->direction >= 0.0f ? 1 : -1);
}
