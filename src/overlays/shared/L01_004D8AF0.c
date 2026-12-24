/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    u8 pad000[0x10A];
    u8 f10A;
    u8 pad10B[0x118 - 0x10B];
    f32 f118;
    f32 f11C;
    f32 f120;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 mode;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern f32 func_00453B10(f32, f32);
extern f32 func_L01_004D8E10(Moby *);
extern f32 func_004756D0(f32, f32, f32);
extern void func_00475F00(f32 *, f32, f32 *, f32, f32, f32, s32);

static inline f32 per_frame(f32 value, f32 step)
{
    return value * step;
}

/* Turns the moby's yaw towards its target, with a speed that ramps with its turn factor. */
void func_L01_004D8AF0(Moby *moby, s32 done)
{
    Vars *vars = moby->vars;
    f32 target;
    f32 speed;

    if (moby->mode == 6 && vars->f10A != 0)
        return;
    if (moby->mode == 1) {
        vars->f120 += 1440.0f;
    } else if (moby->mode == 2) {
        vars->f120 -= 1440.0f;
    }
    {
        f32 v = vars->f120;

        v = MIN(v, 1.0f);
        vars->f120 = MAX(v, -1.0f);
    }
    if (done != 0) {
        target = vars->f118;
    } else {
        target = func_00453B10(moby->yaw, vars->f120 >= 0.0f ? 50.2654839f : -50.2654839f);
    }
    speed = func_004756D0(360.0f, 1440.0f, func_L01_004D8E10(moby));
    speed = per_frame(speed * fabs_asm(vars->f120) * 0.0174532924f, 0.0166666675f);
    func_00475F00(&moby->yaw, target, &vars->f11C, 0.00698131723f, 0.00698131723f, speed,
                  vars->f120 >= 0.0f ? 1 : -1);
}
