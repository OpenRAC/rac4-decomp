/* Not matching yet: SIZE ours 1952 / disc 1984 (tools/try_func.py func_L15_004DE3D8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "vu0.h"

typedef struct {
    u8 pad00[0x69];
    u8 kind;
} Moby;

typedef struct {
    f32 u, v;
} TexCoord;

f32 D_00222138 = 0.0f;

extern s32 D_002202F8;
extern vu0_q *D_00222490;
extern s32 *D_00222494;
extern TexCoord *D_00222498;
extern vu0_q D_0022CCC0;
extern vu0_q D_0022CCE0[];
extern u8 D_003AAEA0[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Gives the four corners of a sheet one colour. */
static __inline__ void set_colors(s32 color) {
    D_00222494[0] = color;
    D_00222494[1] = color;
    D_00222494[2] = color;
    D_00222494[3] = color;
}

/* Spreads the two ends of a strip to its four corners and draws it. */
static __inline__ void draw_strip(vu0_q *points, f32 width) {
    vu0_q side;

    points[1] = vu0_set_xyz(points[1], points[0]);
    points[3] = vu0_set_xyz(points[3], points[2]);
    side = vu0_scale_xyz(D_0022CCE0[2], vu0_float_x(width));
    points[0] = vu0_sub_xyz(points[0], side);
    points[1] = vu0_add_xyz(points[1], side);
    points[2] = vu0_sub_xyz(points[2], side);
    points[3] = vu0_add_xyz(points[3], side);
    D_002202F8 |= 1;
    func_0044DAB0(&D_00222490, 1);
}

/* Draws a beam between two points as three strips, each a little nearer to the camera; its brightness fades out. */
void func_L15_004DE3D8(Moby *moby, f32 size, s32 time, vu0_q from, vu0_q to) {
    s32 outer, middle, inner;
    vu0_q *points;
    vu0_q near_from, near_to, mid_from, mid_to;
    f32 u;

    if (size < 1.0f) {
        D_00222138 = size;
    } else {
        D_00222138 *= 0.8f;
    }
    if (moby->kind == 3) {
        outer = ((s32)(D_00222138 * 31.0f) << 24) | 0xFF113F;
        middle = ((s32)(D_00222138 * 63.0f) << 24) | 0xF77F3F;
        inner = ((s32)(D_00222138 * 255.0f) << 24) | 0x8F3F1F;
    } else {
        outer = ((s32)(D_00222138 * 31.0f) << 24) | 0xFFFFFF;
        middle = ((s32)(D_00222138 * 63.0f) << 24) | 0xFFFFFF;
        inner = ((s32)(D_00222138 * 255.0f) << 24) | 0xFFFFFF;
    }
    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, 16);
    set_colors(outer);
    func_00453718(D_00222498, entry(D_003AAEA0, 3), 0x20);
    points = D_00222490;
    points[0] = vu0_set_xyz(points[0], from);
    points[2] = vu0_set_xyz(points[2], to);
    near_from = resized(vu0_sub_xyz(D_0022CCC0, from), 0.2f);
    points[0] = vu0_add_xyz(points[0], near_from);
    near_to = resized(vu0_sub_xyz(D_0022CCC0, to), 0.2f);
    points[2] = vu0_add_xyz(points[2], near_to);
    draw_strip(points, size * 5.0f);
    func_0044D538(&D_00222490, 16);
    set_colors(middle);
    points[0] = vu0_set_xyz(points[0], from);
    points[2] = vu0_set_xyz(points[2], to);
    mid_from = vu0_resize_at(&near_from, 0.275f);
    points[0] = vu0_add_xyz(points[0], mid_from);
    mid_to = vu0_resize_at(&near_to, 0.275f);
    points[2] = vu0_add_xyz(points[2], mid_to);
    draw_strip(points, size * 2.4f);
    func_0044D538(&D_00222490, 44);
    set_colors(inner);
    points[0] = vu0_set_xyz(points[0], to);
    points[2] = vu0_set_xyz(points[2], from);
    points[2] = vu0_add_xyz(points[2], vu0_resize_at(&mid_from, 0.29f));
    points[0] = vu0_add_xyz(points[0], vu0_resize_at(&mid_to, 0.29f));
    points[1] = vu0_set_xyz(points[1], points[0]);
    points[3] = vu0_set_xyz(points[3], points[2]);
    {
        vu0_q side = vu0_scale_xyz(D_0022CCE0[2], vu0_float_x(size * 0.5f));

        points[0] = vu0_sub_xyz(points[0], side);
        points[1] = vu0_add_xyz(points[1], side);
        points[2] = vu0_sub_xyz(points[2], side);
        points[3] = vu0_add_xyz(points[3], side);
    }
    D_002202F8 |= 1;
    u = time * 0.06f;
    if (u > 8.0f) {
        u -= (f32)((s32)(u * 0.125f) << 3);
    }
    D_00222498[0].u = u + 0.0f;
    D_00222498[1].u = u + 0.0f;
    D_00222498[2].u = u + 1.0f;
    D_00222498[3].u = u + 1.0f;
    D_00222494[0] = inner & 0xFFFFFF;
    D_00222494[1] = inner & 0xFFFFFF;
    func_0044DAB0(&D_00222490, 1);
}
