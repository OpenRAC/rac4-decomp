/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Sphere;

typedef struct {
    vu0_q sphere;
} Moby;

extern s32 game_frame_count;
extern vu0_q *D_00221270;
extern struct {
    s32 *colors;
    void *texcoords;
} ribbon_strip_colors;
extern vu0_q camera_view_axes[3];
extern vu0_q billboard_corner_offsets[];
extern u8 billboard_texture_coords[];

extern void random_seed_set(s32);
extern s32 moby_get_random_surface_points(Moby *, vu0_q *, s32, s32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* An entry of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The four rows of a matrix: three axes and a place, which becomes a point (w = 1). */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q place) {
    place = vu0_set_w(place, vu0_w_const(0x3F80));
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = place;
}

/* v times the square root of 2; the word stays in its register over a loop. */
static __inline__ vu0_q scale_root2(vu0_q v) {
    s32 word = vu0_root2_word();
    vu0_q x;

    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
    x = vu0_scale(v, x);
    return x;
}

/* A vector scaled to a length; sum is its squared length. */
static __inline__ vu0_q resized(vu0_q v, f32 length, vu0_q sum) {
    vu0_q out, r = v;
    vu0_q saved[2];
    s32 q, bits;

    saved[0] = sum;
    bits = vu0_resize_test(length, sum, q);
    if (bits) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* v turned by a unit quaternion; acc is the accumulator of the caller. */
#define TURN(v, quat, acc) \
    vu0_spin_acc(v, scale_root2(quat), acc)

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return billboard_corner_offsets[index];
}

/* A corner turned by the four rows of a sheet. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* Draws a spark in the plane of the screen at a place, turned by an angle. */
static __inline__ void draw_spark(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q x = camera_view_axes[0];
    vu0_q y = camera_view_axes[1];
    vu0_q z = camera_view_axes[2];
    vu0_q quat = vu0_axis_quat(x, angle * 0.5f);
    vu0_q base, front, side, up;
    vu0_q m[4];
    vu0_q *rows;
    s32 acc, i;

    front = TURN(x, quat, acc);
    side = TURN(y, quat, acc);
    up = TURN(z, quat, acc);
    side = vu0_scale_xyz(side, vu0_float_x(size));
    up = vu0_scale_xyz(up, vu0_float_x(size));
    rows = m;
    base = resized(front, depth, vu0_sum_acc(vu0_mul(front, front), vu0_ones(), acc));
    base = vu0_add_xyz(base, *at);
    set_rows(rows, front, side, up, base);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&D_00221270[i], corner(i), row[0], row);
    }
    draw_buffers_submit_quad(&D_00221270, 1);
}

/* FAKEMATCH: the disc saves $s3, $s4 and $s5, which hold the word of the root of 2, with sq. The words are 32-bit variables (their place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both.
 * The compiler drops the first attribute of a list, so $s3 is named twice. */
void moby_draw_sparkles(Moby *moby)
    __attribute__((register_precision(s3, 128)))
    __attribute__((register_precision(s3, 128)))
    __attribute__((register_precision(s4, 128)))
    __attribute__((register_precision(s5, 128)));

/* Draws the flickering lights of an object at points in its volume; their number follows the volume of its bounding
 * sphere, and the points stay the same from frame to frame. The empty loop is the one the disc has over the array of points. */
void moby_draw_sparkles(Moby *moby) {
    Sphere sphere;
    vu0_q points[32];
    f32 radius;
    s32 count;
    s32 i, k;

    sphere.q = moby->sphere;
    radius = sphere.f[3] * 0.0009765625f;
    count = radius * 4.18878f * radius * radius * 0.3f;
    if (count > 32) {
        count = 32;
    }
    if (count < 1) {
        count = 1;
    }
    random_seed_set((s32)moby);
    for (k = 31; k != -1; k--) {
    }
    if (moby_get_random_surface_points(moby, points, count, -1)) {
        gs_set_texture(&D_00221270, 0x3C);
        gs_set_blend_mode(&D_00221270, 2, 1, 1);
        ribbon_strip_colors.colors[0] = 0x30FFB0B0;
        ribbon_strip_colors.colors[1] = 0x30FFB0B0;
        ribbon_strip_colors.colors[2] = 0x30FFB0B0;
        ribbon_strip_colors.colors[3] = 0x30FFB0B0;
        copy_aligned(ribbon_strip_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
        for (i = 0; i < count; i++) {
            f32 size = rand_range(0.2f, 0.3f);

            draw_spark(&points[i], size, -0.1f, rand_angle());
        }
    }
    random_seed_set(game_frame_count);
}
