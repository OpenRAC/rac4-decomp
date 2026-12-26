/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
#include "names/game.h"

typedef struct {
    u8 pad[0x5c];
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

extern void draw_scrolling_texture_quad(vu0_q *m, vu0_q v, f32 x, f32 y, s32 a2, s32 a3, s32 n, s32 unused);
extern void func_004245D0(Obj *);

/* Draw both layers using the same position and timer-dependent alpha. */
void func_00424C78(Obj *moby)
{
    f32 width;
    vu0_q p = vu0_add_xyz(vu0_scale_xyz(moby->axes[2], vu0_const_x(0xbf333333)), moby->pos);
    f32 progress = moby->state->timer / 20.0f;
    f32 fade = 1.0f - progress;
    u32 color = ee_rgb(5, 5, 48) | ((u32)(int)(progress * 47.0f) << 24);
    width = fade * 1.7f + 0.4f;
    draw_scrolling_texture_quad(moby->axes, p, fade * 9.0f, fade * 0.7f + 0.3f, (s32)color, 43, 10, 0);
    draw_scrolling_texture_quad(moby->axes, p, fade * 18.0f, width, (s32)color, 43, 10, 0);
    func_004245D0(moby);
}
