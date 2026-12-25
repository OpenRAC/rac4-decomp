/* Not matching yet: SIZE ours 1732 / disc 1724 (tools/try_func.py func_004EBD30 --diff). Not part of the build. */
/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q *corners;
    s32 *colors;
    void *image;
} Quad;

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q basis[3];
} Camera;

typedef struct {
    u8 pad0[8];
    s16 kind;
    u8 padA[0x38 - 0xA];
    f32 f38;
} State;

typedef struct {
    s32 f0;
    s32 f4;
    f32 f8;
    f32 fC;
} Layout;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Marker;

extern Quad D_00221270;
extern Camera D_00229BC0;
extern State D_00327A60;
extern Layout D_003DB568[];
extern u8 D_003D0030[];
extern s32 D_002209B8;

extern void func_00453718(void *, const void *, u32);
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DAB0(void *, s32);
extern void func_004EC3F0(Marker *);

/* Entry i of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Sets the corners of the quad around a point, from its two half axes. */
static __inline__ void set_corners(vu0_q centre, const vu0_q *a, const vu0_q *b, vu0_q size) {
    D_00221270.corners[0] = vu0_sub_xyz(vu0_add_xyz(centre, vu0_scale_xyz(*a, size)), vu0_scale_xyz(*b, size));
    D_00221270.corners[1] = vu0_add_xyz(vu0_add_xyz(centre, vu0_scale_xyz(*a, size)), vu0_scale_xyz(*b, size));
    D_00221270.corners[2] = vu0_sub_xyz(vu0_sub_xyz(centre, vu0_scale_xyz(*a, size)), vu0_scale_xyz(*b, size));
    centre = vu0_sub_xyz(centre, vu0_scale_xyz(*a, size));
    centre = vu0_add_xyz(centre, vu0_scale_xyz(*b, size));
    D_00221270.corners[3] = centre;
}

/* Gives the four corners of the quad one color. */
static __inline__ void set_color(s32 color) {
    D_00221270.colors[0] = color;
    D_00221270.colors[1] = color;
    D_00221270.colors[2] = color;
    D_00221270.colors[3] = color;
}

/* Draws the quad with a texture. */
static __inline__ void draw(s32 mode) {
    func_0044D538(&D_00221270, 0x16);
    func_0044D2B8(&D_00221270, mode, 1, 1);
    func_0044DAB0(&D_00221270, 1);
}

/* Stores v scaled to length 1; a zero vector stays zero. */
static __inline__ void store_unit(vu0_q *out, vu0_q v) {
    vu0_q *place = out;
    vu0_q r = v;

    vu0_normalize(&r);
    *place = r;
}

/* v turned around an axis. */
static __inline__ vu0_q turn_about(vu0_q v, vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle, vf15);
    vu0_q quat = vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);

    return vu0_spin_back(v, vu0_scale(quat, vu0_root2_x()));
}

/* The size 1. */
static __inline__ vu0_q full_size(void) {
    return vu0_const_x(0x3F800000);
}

/* The point at a height below the camera. */
static __inline__ vu0_q above_camera(void) {
    const vu0_q *view = D_00229BC0.basis;

    return vu0_sub_xyz(D_00229BC0.position, vu0_scale_xyz(view[2], full_size()));
}

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Draws a marker's card and its shadow, tilted to a point at a height below the camera. */
static __inline__ void draw_card(Marker *marker) {
    vu0_q m[3];
    const vu0_q *view = D_00229BC0.basis;
    vu0_q front, side, turned, place, normal, two;
    f32 depth;
    s32 kind;

    front = view[0];
    side = view[1];
    turned = turn_about(front, side, -0.17453292f);
    kind = D_00327A60.kind;
    depth = D_003DB568[kind].f8 + -0.5f + D_00327A60.f38 * (D_003DB568[kind].fC + 1.5f);
    m[0] = front;
    m[1] = side;
    m[2] = view[2];
    store_unit(&m[0], turned);
    store_unit(&m[2], vu0_cross_xyz(m[1], m[0], m[1]));
    place = marker->position;
    place = vu0_add_xyz(place, vu0_scale_xyz(m[0], vu0_const_x(0xBF000000)));
    place = vu0_add_xyz(place, vu0_sub_xyz(vu0_scale_xyz(m[2], vu0_float_x(depth)),
                                             vu0_scale_xyz(m[2], vu0_scalar(D_003DB568[kind].f4))));
    normal = vu0_sub_xyz(above_camera(), place);
    vu0_normalize(&normal);
    if (dot(normal, m[2]) < 0.0f) {
        m[0] = vu0_neg_xyz(normal);
    }
    two = vu0_const_x(0x40000000);
    D_002209B8 |= 1;
    set_corners(vu0_add_xyz(place, vu0_scale_xyz(m[2], vu0_const_x(0x3D75C28F))), &m[0], &m[1], two);
    func_00453718(D_00221270.image, entry(D_003D0030, 3), 0x20);
    set_color(0xFF20B020);
    draw(1);
    set_corners(place, &m[0], &m[1], two);
    func_00453718(D_00221270.image, entry(D_003D0030, 3), 0x20);
    set_color(0x80000000);
    draw(4);
}

/* Draws the frame of a marker: a dark quad over the screen, then the marker's card with its shadow, tilted to the camera. */
void func_004EBD30(Marker *marker) {
    const vu0_q *view = D_00229BC0.basis;
    vu0_q one = full_size();

    set_corners(vu0_add_xyz(D_00229BC0.position, vu0_scale_xyz(view[0], vu0_const_x(0x3F000000))), &view[1], &view[2], one);
    func_00453718(D_00221270.image, entry(D_003D0030, 3), 0x20);
    set_color(0);
    draw(1);
    draw_card(marker);
    func_004EC3F0(marker);
}
