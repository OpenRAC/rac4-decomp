/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_13.h"
#include "names/levels.h"

typedef struct {
    s32 place;
    u8 pad04[0x18];
    f32 fade_in;
    f32 turn;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x40];
} Place;

extern Place *level_cuboids;
extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    f32 *uv;
} quad_colors;
extern const vu0_q switch_box_quad_corners[6][4];
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void quad_draw_transformed(void *, vu0_q *, s32);

/* Draws the six sides of a box at a place, its picture turning and the top sinking while it fades in. */
void switch_box_draw(Moby *moby) {
    Vars *vars = moby->vars;
    Place *place = &level_cuboids[vars->place];
    vu0_q m[4];
    f32 size, x, y, low, high;
    f32 full = 1.0f;
    s32 color = 0x84030101;
    s32 i, j;

    m[0] = place->rows[0];
    m[1] = place->rows[1];
    m[2] = place->rows[2];
    vu0_store_unit(&m[3]);
    m[3] = place->rows[3];
    m[3] = vu0_set_w(m[3], vu0_w_const(0x3F80));
    size = vars->fade_in * vars->fade_in * 0.2f;
    x = math_cos(vars->turn) * 0.08f;
    y = math_sin(vars->turn) * 0.08f;
    gs_set_texture(&quad_corners, 0xD);
    gs_set_blend_mode(&quad_corners, 1, 4, 1);
    low = 0.5f - size;
    high = 0.5f + size;
    quad_colors.uv[0] = low + x;
    quad_colors.uv[1] = high + y;
    quad_colors.uv[2] = high - y;
    quad_colors.uv[3] = high + x;
    quad_colors.uv[4] = low - x;
    quad_colors.uv[5] = low - y;
    quad_colors.uv[6] = high + y;
    quad_colors.uv[7] = low - x;
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    for (i = 0; i < 6; i++) {
        copy_aligned(&quad_corners[0], &switch_box_quad_corners[i][0], 0xC);
        copy_aligned(&quad_corners[1], &switch_box_quad_corners[i][1], 0xC);
        copy_aligned(&quad_corners[2], &switch_box_quad_corners[i][2], 0xC);
        copy_aligned(&quad_corners[3], &switch_box_quad_corners[i][3], 0xC);
        if (vars->fade_in < full) {
            for (j = 0; j < 4; j++) {
                vu0_q v = quad_corners[j];

                if (vec_z(v) > 0.0f) {
                    v = vu0_sub_z(v, vu0_float_x((1.0f - vars->fade_in) * 2.0f));
                    quad_corners[j] = v;
                }
            }
        }
        quad_draw_transformed(&quad_corners, m, 1);
    }
}
