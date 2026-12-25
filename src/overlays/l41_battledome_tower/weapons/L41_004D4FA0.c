/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    u64 regs[4];
} Quad;

extern u8 D_00222590[4];
extern vu0_q D_0022CD00[];
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);

/* Draws a camera-facing ribbon through the points as two strips, a core as wide as the
   fourth word of each point and a glow scale times as wide. When closed is set, the last quad
   joins back to the first. The two empty loops are the constructors of the quads' four points. */
void func_L41_004D4FA0(vu0_q *points, s32 texture, s32 texture2, s32 count, s32 color, s32 color2,
    s32 closed, f32 unused, f32 scale, f32 scroll) {
    Quad core, glow;
    vu0_q ones = vu0_ones();
    vu0_q spread, first0, first1, second0, second1;
    vu0_q offset, camera, direction;
    f32 zero, start, end;
    s32 i, acc;

    {
        s32 n;

        for (n = 3; n != -1; n--) {
        }
    }
    spread = vu0_float_x(scale);
    {
        s32 n;

        for (n = 3; n != -1; n--) {
        }
    }
    func_L01_0055B1C0(&core, texture, 1, 0x80);
    *(s32 *)&core.uv[0] = 0;
    zero = core.uv[0];
    end = scroll + 1.0f;
    start = scroll + zero;
    core.color[3] = color;
    core.color[2] = color;
    core.color[1] = color;
    core.color[0] = color;
    *(s32 *)&core.uv[1] = 0;
    core.uv[3] = 1.0f;
    *(s32 *)&core.uv[5] = 0;
    core.uv[7] = 1.0f;
    core.uv[2] = start;
    core.uv[0] = start;
    core.uv[6] = end;
    core.uv[4] = end;
    func_L01_0055B1C0(&glow, texture2, 1, 0x80);
    glow.color[3] = color2;
    glow.color[2] = color2;
    glow.color[1] = color2;
    glow.color[0] = color2;
    glow.uv[1] = zero;
    glow.uv[3] = 1.0f;
    glow.uv[5] = zero;
    glow.uv[7] = 1.0f;
    glow.uv[2] = start;
    glow.uv[0] = start;
    glow.uv[6] = end;
    glow.uv[4] = end;
    {
        vu0_q here;

        here = points[0];
        camera = vu0_sub_xyz(here, D_0022CD00[0]);
        direction = vu0_sub_xyz(points[1], here);
        direction = vu0_cross_acc(direction, camera, direction, acc);
        offset = vu0_resize_by(&direction, vec_w(here), ones);
        core.v[0] = vu0_add_xyz(points[0], offset);
        core.v[1] = vu0_sub_xyz(points[0], offset);
        first0 = vu0_to_quad(core.v[0]);
        first1 = vu0_to_quad(core.v[1]);
        offset = vu0_scale_xyz(offset, spread);
        glow.v[0] = vu0_add_xyz(points[0], offset);
        glow.v[1] = vu0_sub_xyz(points[0], offset);
        second0 = vu0_to_quad(glow.v[0]);
        second1 = vu0_to_quad(glow.v[1]);
    }
    for (i = 1; i < count; i++) {
        if (i >= count - 1 && closed == 0) {
            continue;
        }
        {
            vu0_q here;

            here = points[i];
            camera = vu0_sub_xyz(here, D_0022CD00[0]);
            direction = vu0_sub_xyz(here, points[i - 1]);
            direction = vu0_cross_acc(direction, camera, direction, acc);
            offset = vu0_resize_by(&direction, vec_w(here), ones);
            core.v[2] = vu0_add_xyz(points[i], offset);
            core.v[3] = vu0_sub_xyz(points[i], offset);
            offset = vu0_scale_xyz(offset, spread);
            glow.v[2] = vu0_add_xyz(points[i], offset);
            glow.v[3] = vu0_sub_xyz(points[i], offset);
            if (i == count - 1) {
                core.v[2] = first0;
                core.v[3] = first1;
                glow.v[2] = second0;
                glow.v[3] = second1;
            }
            gfx_draw_textured_quad(D_00222590, &core, 0, 0);
            gfx_draw_textured_quad(D_00222590, &glow, 0, 0);
            core.v[0] = core.v[2];
            core.v[1] = core.v[3];
            glow.v[0] = glow.v[2];
            glow.v[1] = glow.v[3];
        }
    }
}
