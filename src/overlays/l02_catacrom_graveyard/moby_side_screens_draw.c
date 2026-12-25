/* cflags: @divpad -mno-split-addresses -G16 -ffast-math -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[0x38];
    f32 sweep[2];
} Vars;

typedef struct {
    u8 pad00[0x24];
    f32 size;
} Class;

typedef struct {
    u8 pad00[0x24];
    Class *kind;
    u8 pad28[0x48];
    f32 size;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

f32 D_00220EC0[3] = { -1.0f, 0.0f, -1.7f };

extern vu0_q *D_00222590[1];
extern u32 *D_00222594[1];
extern TexCoord *D_00222598[];
extern u64 func_00448F98(s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void func_0044D668(void *, u64);
extern void draw_buffers_submit_quad(void *, s32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void func_004FE178(vu0_q *, f32);

/* Tells whether a piece is left out. */
static __inline__ s32 is_missing(s32 parts, s32 index) {
    return ((parts >> index) & 1) == 0;
}

/* A height on the texture; the second side's is a little lower. */
#define height_on(side, height)  \
    __extension__({              \
        f32 v_ = (height);       \
        if ((side) != 0) {       \
            v_ = v_ * 0.81f;     \
        }                        \
        v_;                      \
    })

/* Turns the rows of a matrix by another one. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = b[0], y = b[1], z = b[2], w = b[3];
    vu0_q r0 = a[0], r1 = a[1], r2 = a[2], r3 = a[3];
    s32 acc;

    out[0] = vu0_turn4_row(r0, x, y, z, w, acc);
    out[1] = vu0_turn4_row(r1, x, y, z, w, acc);
    out[2] = vu0_turn4_row(r2, x, y, z, w, acc);
    out[3] = vu0_turn4_row(r3, x, y, z, w, acc);
}

/* Gives the four corners of a sheet one colour. */
static __inline__ void set_colors(u32 color) {
    D_00222594[0][0] = color;
    D_00222594[0][1] = color;
    D_00222594[0][2] = color;
    D_00222594[0][3] = color;
}

/* Puts two corners of a sheet on both sides of a point. */
static __inline__ void set_pair(s32 first, vu0_q place, vu0_q side) {
    D_00222590[0][first] = vu0_add_xyz(place, side);
    D_00222590[0][first + 1] = vu0_sub_xyz(place, side);
}

/* Puts the four corners of a sheet round a line, by its two heights. */
static __inline__ void put_heights(vu0_q center, vu0_q *m, f32 width, f32 top, f32 bottom) {
    vu0_q above = center, below = center, side;

    above = vu0_add_xyz(above, vu0_scale_xyz(m[2], vu0_float_x(top)));
    side = vu0_scale_xyz(m[0], vu0_float_x(width));
    set_pair(0, above, side);
    below = vu0_add_xyz(below, vu0_scale_xyz(m[2], vu0_float_x(bottom)));
    set_pair(2, below, side);
}

/* Draws the two screens at the sides of a moby, each as up to three pieces round a bright line that moves along it. */
void moby_side_screens_draw(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4], turn[4];
    s32 i, j;

    for (i = 0; i < 2; i++) {
        f32 low = vars->sweep[i] - 0.05f;
        s32 parts = 0;
        f32 scale, width, height, away;
        vu0_q step, center;

        if (low > 0.0f) {
            parts = 1;
        }
        if (vars->sweep[i] + 0.05f > 0.0f && low < 1.0f) {
            parts |= 2;
        }
        if (vars->sweep[i] + 0.05f < 1.0f) {
            parts |= 4;
        }
        width = (scale = moby->size / moby->kind->size) * 3.0f;
        away = scale * -3.9f;
        height = scale * 2.2f;
        moby_joint_world_matrix(moby, 0, m);
        m[3] = vu0_add_xyz(m[3], vu0_scale_xyz(m[0], vu0_load_x(D_00220EC0[0])));
        m[3] = vu0_add_xyz(m[3], vu0_scale_xyz(m[1], vu0_load_x(D_00220EC0[1])));
        m[3] = vu0_add_xyz(m[3], vu0_scale_xyz(m[2], vu0_load_x(D_00220EC0[2])));
        func_004FE178(turn, i == 0 ? 0.610865235f : -0.610865235f);
        step = vu0_scale_xyz(moby->basis[1], vu0_float_x(away));
        step = vu0_scale_xyz(step, vu0_float_x(i == 0 ? 1.0f : -1.0f));
        center = m[3];
        center = vu0_add_xyz(center, step);
        multiply(m, turn, m);
        for (j = 0; j < 3; j++) {
            u32 color;
            f32 low, high;

            if (is_missing(parts, j)) {
                continue;
            }
            func_0044D668(&D_00222590, func_00448F98(i == 0 ? 101 : -1, 1));
            gs_set_blend_mode(&D_00222590, j != 1, 1, 1);
            if (j != 1) {
                color = i == 0 ? 0xAF303030 : 0xCF404040;
            } else {
                color = 0x7F1F1F1F;
            }
            set_colors(color);
            D_00222598[0][0].u = D_00222598[0][2].u = j == 1 ? 0.95f : 1.0f;
            D_00222598[0][1].u = D_00222598[0][3].u = j == 1 ? 0.05f : 0.0f;
            low = vars->sweep[i] - 0.05f;
            high = vars->sweep[i] + 0.05f;
            high = high < 1.0f ? high : 1.0f;
            low = low > 0.0f ? low : 0.0f;
            if (j == 0) {
                D_00222598[0][0].v = D_00222598[0][1].v = 0.0f;
                D_00222598[0][2].v = D_00222598[0][3].v = height_on(i, low);
                put_heights(center, m, width, height, (0.5f - low) * 2.0f * height);
            } else if (j == 1) {
                D_00222598[0][0].v = D_00222598[0][1].v = height_on(i, low);
                D_00222598[0][2].v = D_00222598[0][3].v = height_on(i, high);
                put_heights(center, m, width, (0.5f - low) * 2.0f * height, (0.5f - high) * 2.0f * height);
            } else {
                D_00222598[0][0].v = D_00222598[0][1].v = height_on(i, high);
                D_00222598[0][2].v = D_00222598[0][3].v = i == 0 ? 1.0f : 0.81f;
                {
                    vu0_q side, above, below;

                    below = vu0_sub_xyz(center, vu0_scale_here(m[2], vu0_float_x(height)));
                    above = vu0_add_xyz(center, vu0_scale_xyz(m[2], vu0_float_x((0.5f - high) * 2.0f * height)));
                    side = vu0_scale_xyz(m[0], vu0_float_x(width));
                    D_00222590[0][0] = vu0_add_xyz(above, side);
                    D_00222590[0][1] = vu0_sub_xyz(above, side);
                    D_00222590[0][2] = vu0_add_xyz(below, side);
                    D_00222590[0][3] = vu0_sub_xyz(below, side);
                }
            }
            draw_buffers_submit_quad(&D_00222590, 1);
        }
    }
}
