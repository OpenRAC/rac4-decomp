/* cflags: -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q f000[4];
    vu0_q f040[4];
    vu0_q f080[4];
    vu0_q f0C0[4];
    vu0_q f100[4];
    vu0_q position;
    vu0_q f150;
    vu0_q axes[3];
} ViewMatrices;

typedef struct {
    u8 pad000[0xC0];
    vu0_q f0C0[4];
    vu0_q f100[4];
    vu0_q f140[4];
    u8 pad180[0x1A0 - 0x180];
    vu0_q f1A0;
    u8 pad1B0[0x1C0 - 0x1B0];
    f32 x_scale;
    f32 y_scale;
} ViewRenderParams;

typedef struct {
    f32 x, y, z, w;
} Vec4;

extern u8 screen_mirror_enabled;
extern ViewMatrices view_matrices;
extern ViewRenderParams view_render_params;
extern vu0_q camera_cull_matrix[4];
extern void camera_build_screen_matrix(void);

/* The product of two matrices: the four rows of a turned by b. */
#define TRANSFORM(out, a, b)                                                  \
    {                                                                         \
        vu0_q *to = out;                                                      \
        const vu0_q *from = a, *by = b;                                       \
        vu0_q x, y, z, w, r0, r1, r2, r3;                                     \
                                                                              \
        x = by[0]; y = by[1]; z = by[2]; w = by[3];                           \
        r0 = from[0]; r1 = from[1]; r2 = from[2]; r3 = from[3];               \
        to[0] = vu0_turn4_row(r0, x, y, z, w, acc);                           \
        to[1] = vu0_turn4_row(r1, x, y, z, w, acc);                           \
        to[2] = vu0_turn4_row(r2, x, y, z, w, acc);                           \
        to[3] = vu0_turn4_row(r3, x, y, z, w, acc);                           \
    }

/* Makes the second axis from the other two. */
static __inline__ void cross_axes(vu0_q *axes) {
    vu0_q x = axes[0], z = axes[2];

    axes[1] = vu0_cross_xyz(z, x, z);
}

/* Copies three axes. */
static __inline__ void copy_axes(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

#define moved(row, offset) vu0_add_xyz(row, vu0_scale_here(*(offset), vu0_float_x(vec_w(row))))
#define moved_lane(row, offset) vu0_add_xyz(row, vu0_scale_here(*(offset), vu0_float_x(vu0_lane_w_fp(row))))

/* A projection with its first two rows scaled. */
static __inline__ void scale_rows(vu0_q *to, const vu0_q *from, const ViewRenderParams *view) {
    to[0] = vu0_scale_xyz(from[0], vu0_load_x(view->x_scale));
    to[1] = vu0_scale_xyz(from[1], vu0_load_x(view->y_scale));
    to[2] = from[2];
    to[3] = from[3];
}

/* Rebuilds the renderer's view matrices from the camera's position and axes. */
void camera_build_view_matrices(void) {
    Vec4 axes[3];
    /* FAKEMATCH: a pin. The disc has y and z of the first axis in $f0, beside the negated floats in $f1 and $f2. local-alloc ranks
     * by floor_log2(refs) * refs / life: a float and its negation share a register and have 4 references, side has 2, so
     * without the pin side comes last and the negated floats take $f0. */
    register f32 side __asm__("$f0");
    s32 acc;

    if (screen_mirror_enabled != 0) {
        cross_axes(view_matrices.axes);
    }
    copy_axes((vu0_q *)axes, view_matrices.axes);
    view_matrices.f000[0] = vu0_join(vu0_quad_floats(-axes[1].x, -axes[2].x), vu0_load_pair(axes[0].x, 0.0f));
    {
        f32 up = axes[2].y;

        /* FAKEMATCH: no instruction. On the disc this row has one more instruction in the first scheduler than in the code:
         * without it the matrix rows and the loads of this row and of the next one take each other's cycles. No plain form of
         * the row leaves such an instruction. */
        __asm__("" : "=f"(up) : "0"(up));
        side = axes[0].y;
        view_matrices.f000[1] = vu0_join(vu0_quad_floats(-axes[1].y, -up), vu0_z_and_zero(side));
    }
    /* FAKEMATCH: a redundant store. It stands again behind the third row, and reload_cse_regs drops one of the two, so no code
     * is left. Until then it is one more instruction for the first scheduler, in the cycles of the third row. */
    vu0_store_unit(&view_matrices.f000[3]);
    side = axes[0].z;
    view_matrices.f000[2] = vu0_join(vu0_quad_floats(-axes[1].z, -axes[2].z), vu0_z_and_zero(side));
    vu0_store_unit(&view_matrices.f000[3]);
    TRANSFORM(view_matrices.f040, view_matrices.f000, view_render_params.f0C0);
    {
        vu0_q *to = view_matrices.f080;
        const vu0_q *offset = &view_render_params.f1A0;
        const vu0_q *from = view_matrices.f000, *by = view_render_params.f100;
        vu0_q x, y, z, w, r0, r1, r2, r3;

        x = by[0]; y = by[1]; z = by[2]; w = by[3];
        r0 = from[0]; r1 = from[1]; r2 = from[2]; r3 = from[3];
        r0 = vu0_turn4_row(r0, x, y, z, w, acc);
        r1 = vu0_turn4_row(r1, x, y, z, w, acc);
        r2 = vu0_turn4_row(r2, x, y, z, w, acc);
        r3 = vu0_turn4_row(r3, x, y, z, w, acc);
        to[0] = r0;
        to[1] = r1;
        to[2] = r2;
        to[3] = r3;
        r0 = moved_lane(r0, offset);
        r1 = moved_lane(r1, offset);
        r2 = moved(r2, offset);
        r3 = moved(r3, offset);
        to[0] = r0;
        to[1] = r1;
        to[2] = r2;
        to[3] = r3;
    }
    TRANSFORM(view_matrices.f0C0, view_matrices.f000, view_render_params.f140);
    scale_rows(view_matrices.f100, view_render_params.f140, &view_render_params);
    TRANSFORM(view_matrices.f100, view_matrices.f000, view_matrices.f100);
    camera_cull_matrix[0] = view_matrices.f000[0];
    camera_cull_matrix[1] = view_matrices.f000[1];
    camera_cull_matrix[2] = view_matrices.f000[2];
    camera_cull_matrix[3] = vu0_set_w(vu0_scale_lit(view_matrices.position, 1024.0f), vu0_w_const(0x4480));
    camera_build_screen_matrix();
}
