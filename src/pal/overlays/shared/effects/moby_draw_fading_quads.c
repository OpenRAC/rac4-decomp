/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0x1c];
    s32 timer;
} State;

typedef struct {
    u8 pad[0x10];
    vu0_q pos;
    u8 rest[0x8c];
    State *state;
    u8 gap[0x10];
    vu0_q axes[3];
} Obj;

extern void draw_cycled_quad(vu0_q *m, vu0_q v, f32 x, f32 y, s32 a2, s32 a3, s32 n, s32 unused);
extern void ribbon_burst_draw(Obj *);

/* Draw both layers using the same position and timer-dependent alpha. */
void moby_draw_fading_quads(Obj *moby)
{
    f32 width;
    f32 t = moby->state->timer / 20.0f;
    f32 fade = 1.0f - t;
    vu0_q *axes = moby->axes;
    vu0_q position = vu0_add_xyz(vu0_scale_xyz(axes[2], vu0_scalar((s32)0xbf333333)), moby->pos);
    u32 color = ee_rgb(5, 5, 48) | ((u32)(int)(t * 47.0f) << 24);

    width = fade * 1.7f + 0.4f;
    draw_cycled_quad(axes, position, fade * 9.0f, fade * 0.7f + 0.3f, (s32)color, 43, 10, 0);
    draw_cycled_quad(axes, position, fade * 18.0f, width, (s32)color, 43, 10, 0);
    ribbon_burst_draw(moby);
}
