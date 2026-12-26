/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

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
    f32 camera_fraction;
} MenuPreview;

typedef struct {
    s32 f0;
    f32 f4;
    f32 depth;
    f32 depth_span;
} MenuPreviewLayout;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Marker;

extern Quad D_00221270;
extern Camera camera_position;
extern MenuPreview menu_preview;
extern MenuPreviewLayout menu_preview_layouts[];
extern u8 billboard_texture_coords[];
extern s32 D_002209B8;

extern void copy_aligned(void *, const void *, u32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void menu_preview_draw_screen_static(Marker *);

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
    gs_set_texture(&D_00221270, 0x16);
    gs_set_blend_mode(&D_00221270, mode, 1, 1);
    draw_buffers_submit_quad(&D_00221270, 1);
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
    /* FAKEMATCH: the root of 2 is pinned to $vf4. It and the sine and cosine have a rank of 1/3 and 3/10 in local-alloc.c (two
     * references in three instructions, three in five), so the root would take $vf3 first and leave $vf4 to the other. */
    register vu0_q root __asm__("vf4");
    vu0_q quat = vu0_axis_quat(axis, angle);

    vu0_root2_to(root);

    return vu0_spin_back(v, vu0_scale(quat, root));
}

/* The size 1. */
static __inline__ vu0_q full_size(void) {
    return vu0_const_x(0x3F800000);
}

/* The point at a height below the camera. */
static __inline__ vu0_q above_camera(void) {
    const vu0_q *view = camera_position.basis;

    vu0_q up = vu0_scale_xyz(view[2], full_size());

    return vu0_sub_xyz(camera_position.position, up);
}

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Draws the frame of a marker: a dark quad over the screen, then the marker's card with its shadow, tilted to the camera. */
void menu_preview_draw_card(Marker *marker) {
    vu0_q one = full_size();
    vu0_q m[3];
    const vu0_q *view = camera_position.basis;
    vu0_q front, side, turned, centre, place, normal, two;
    f32 depth, span;
    s32 kind;
    const MenuPreviewLayout *row;

    side = camera_position.position;
    front = vu0_add_xyz(side, vu0_scale_xyz(view[0], vu0_const_x(0x3F000000)));
    set_corners(front, &view[1], &view[2], one);
    copy_aligned(D_00221270.image, entry(billboard_texture_coords, 3), 0x20);
    set_color(0);
    draw(1);
    front = view[0];
    side = view[1];
    m[0] = front;
    m[1] = side;
    m[2] = view[2];
    turned = turn_about(front, side, -0.17453292f);
    kind = menu_preview.kind;
    span = menu_preview_layouts[kind].depth_span + 1.5f;
    depth = menu_preview_layouts[kind].depth + -0.5f;
    depth += menu_preview.camera_fraction * span;
    {
        vu0_q *out = &m[0];
        vu0_q unit = turned;

        vu0_normalize(&unit);
        /* FAKEMATCH: a use of side that leaves no code. With its three references global.c ranks it behind the vector of ones,
         * which then takes $vf6; the disc has side in $vf6 and the ones in $vf7. */
        __asm__("" : : "j"(side));
        *out = unit;
    }
    {
        vu0_q a = m[0];
        vu0_q c = m[1];

        store_unit(&m[2], vu0_cross_xyz(c, a, c));
    }
    row = menu_preview_layouts;
    /* FAKEMATCH: the test leaves no code. It ends cse's block, so cse forgets that row holds a known symbol and keeps it as
     * the first operand of the addu below. */
    if (row == NULL) {
        row = NULL;
    }
    row = row + kind;
    centre = marker->position;
    place = centre;
    place = vu0_add_xyz(place, vu0_scale_xyz(m[0], vu0_const_x(0xBF000000)));
    {
        vu0_q up = m[2];

        front = vu0_scale_xyz(up, vu0_float_x(depth));
        place = vu0_add_xyz(place, vu0_sub_xyz(front, vu0_scale_xyz(up, vu0_load_x(row->f4))));
    }
    normal = vu0_sub_xyz(above_camera(), place);
    vu0_normalize(&normal);
    if (dot(normal, m[2]) < 0.0f) {
        m[0] = vu0_neg_xyz(normal);
    }
    two = vu0_const_x(0x40000000);
    D_002209B8 |= 1;
    centre = vu0_add_xyz(place, vu0_scale_xyz(m[2], vu0_const_x(0x3D75C28F)));
    set_corners(centre, &m[0], &m[1], two);
    copy_aligned(D_00221270.image, entry(billboard_texture_coords, 3), 0x20);
    set_color(0xFF20B020);
    draw(1);
    centre = place;
    set_corners(centre, &m[0], &m[1], two);
    copy_aligned(D_00221270.image, entry(billboard_texture_coords, 3), 0x20);
    set_color(0x80000000);
    draw(4);
    menu_preview_draw_screen_static(marker);
}
