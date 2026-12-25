/* cflags: @stackargs @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x70];
    f32 scale;
} Moby;

extern u8 *D_00298A58[];
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

void func_L01_00433820__pal(Moby *moby, const vu0_q *position, const vu0_q *direction, s32 count, s32 life, s32 color, f32 near, f32 far, f32 small, f32 large, f32 spin, s32 fade, s32 sheet, s32 image) STACK_ARGS;

/* Throws particles from random points around a position, when that is near enough to be seen. */
void func_L01_00433820__pal(Moby *moby, const vu0_q *position, const vu0_q *direction, s32 count, s32 life, s32 color, f32 near, f32 far, f32 small, f32 large, f32 spin, s32 fade, s32 sheet, s32 image)
{
    vu0_q point, velocity;
    s32 i;

    if (func_0047C6F8(vu0_set_w(*position, vu0_w_float(far)), 64.0f, 0) == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        u8 *particle;
        f32 speed, low, high;
        s32 turn, frames;

        func_00473078(&point, near, far);
        point = vu0_add_xyz(*position, point);
        speed = func_00472EB8(0.1f, 1.0f);
        velocity = vu0_scale_xyz(*direction, vu0_float_x(speed));
        frames = (life * 5 + 2) / 6;
        turn = func_00472E70(-1, 2);
        low = small * moby->scale * 210000.0f;
        high = large * moby->scale * 210000.0f;
        particle = func_00495C00(&point, &velocity, frames, turn, color, fade, 0, low, high, func_00472EB8(spin * 1.5f, spin));
        if (particle != 0) {
            particle[9] = 0x22;
            particle[2] = D_00298A58[sheet][image];
        }
    }
}
