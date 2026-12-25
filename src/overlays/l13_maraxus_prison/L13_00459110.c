/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    s32 place;
    u8 pad04[0x18];
    f32 f1C;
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

extern Place *D_002229A0;
extern vu0_q *D_00222710;
extern struct {
    s32 *colors;
    f32 *uv;
} D_00222714;
extern const vu0_q D_003A15F0[6][4];
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_L01_0054FF10(void *, vu0_q *, s32);

/* Draws the six sides of a box at a place, its picture turning and the top sinking while it fades in. */
void func_L13_00459110(Moby *moby) {
    Vars *vars = moby->vars;
    Place *place = &D_002229A0[vars->place];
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
    size = vars->f1C * vars->f1C * 0.2f;
    x = math_cos(vars->turn) * 0.08f;
    y = math_sin(vars->turn) * 0.08f;
    gs_set_texture(&D_00222710, 0xD);
    gs_set_blend_mode(&D_00222710, 1, 4, 1);
    low = 0.5f - size;
    high = 0.5f + size;
    D_00222714.uv[0] = low + x;
    D_00222714.uv[1] = high + y;
    D_00222714.uv[2] = high - y;
    D_00222714.uv[3] = high + x;
    D_00222714.uv[4] = low - x;
    D_00222714.uv[5] = low - y;
    D_00222714.uv[6] = high + y;
    D_00222714.uv[7] = low - x;
    D_00222714.colors[0] = color;
    D_00222714.colors[1] = color;
    D_00222714.colors[2] = color;
    D_00222714.colors[3] = color;
    for (i = 0; i < 6; i++) {
        copy_aligned(&D_00222710[0], &D_003A15F0[i][0], 0xC);
        copy_aligned(&D_00222710[1], &D_003A15F0[i][1], 0xC);
        copy_aligned(&D_00222710[2], &D_003A15F0[i][2], 0xC);
        copy_aligned(&D_00222710[3], &D_003A15F0[i][3], 0xC);
        if (vars->f1C < full) {
            for (j = 0; j < 4; j++) {
                vu0_q v = D_00222710[j];

                if (vec_z(v) > 0.0f) {
                    v = vu0_sub_z(v, vu0_float_x((1.0f - vars->f1C) * 2.0f));
                    D_00222710[j] = v;
                }
            }
        }
        func_L01_0054FF10(&D_00222710, m, 1);
    }
}
