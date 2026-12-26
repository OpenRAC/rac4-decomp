/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* The object that holds the weapon. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Holder;

/* The weapon's own variables. */
typedef struct {
    u8 pad000[0x5F0];
    Holder *holder;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x32 - 0x20];
    s16 draw_distance; /* how far off it is still drawn */
    u8 pad34[0xAC - 0x34];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

/* A step of the glow along a blade. */
typedef struct {
    f32 f0;     /* place along the blade, 0 to 1 */
    f32 f4;     /* brightness */
    f32 length; /* length */
    f32 size;   /* width */
} BladeGlowKey;

/* A view: the matrix of its camera comes first. */
typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

/* The points of the blade's edge, in the space of its bone. */
extern vu0_q blade_weapon_flare_points[];
vu0_q *blade_flare_points = blade_weapon_flare_points;

/* The sheet that is drawn next: four corners, their colours and texture coordinates. */
extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    void *texcoords;
} quad_colors;
extern s32 draw_camera[2];

/* The frame counter. */
extern s32 game_frame_count;

/* The number of the view that is drawn, the place of its camera, and all views. */
extern s32 current_view;
extern vu0_q camera_position;
extern Axes D_00230450[];

/* The steps of the glow. */
extern BladeGlowKey blade_glow_keys[];

/* The corners of a sheet of one by one. */
extern vu0_q unit_square_corners[];

/* Texture coordinates, eight for each entry. */
extern u8 strip_texcoord_sets[];

/* -1 for a point that is too far off or out of view. */
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);

/* The place, or the matrix, of one of an object's bones. */
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);

/* The sheet's settings, its texture, a copy of memory, and the drawing itself. */
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

/* The mix of two colours, the mix of two numbers, and a random number between two. */
extern s32 color_mix(s32, s32, f32);
extern f32 lerp_float(f32, f32, f32);
extern f32 rand_range(f32, f32);

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* The difference of two vectors, by address and by value. */
static __inline__ void difference_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q difference_of(vu0_q a, vu0_q b) {
    vu0_q r;

    difference_to(&r, &a, &b);
    return r;
}

/* The way from one point to another, the second by address or by value. */
static __inline__ vu0_q way_to(vu0_q from, const vu0_q *to) {
    return vu0_sub_xyz(*to, from);
}

static __inline__ vu0_q way_between(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Cross product of a and b with the caller's ACC variable; w comes from b. */
static __inline__ vu0_q cross_at(const vu0_q *a, const vu0_q *b, s32 *acc) {
    return vu0_cross_acc(*b, *a, *b, *acc);
}

/*
 * Makes the matrix of a sprite that faces the camera: three axes and the centre.
 *   line   from the point to the camera, the first axis
 *   row    a row of the camera's matrix, the side is at right angles to it
 *   depth  how far the sprite is moved towards the camera
 */
static __inline__ void face(vu0_q line, vu0_q row, const vu0_q *at, f32 width, f32 height, f32 depth, vu0_q *m) {
    vu0_q view, side, up, right, high, base;
    s32 acc;

    view = line;

    side = cross_at(&row, &view, &acc);
    up = cross_at(&view, &side, &acc);
    right = vu0_resize_at_open(&side, width);
    high = vu0_resize_at_acc(&up, height, &acc);
    base = vu0_resize_at_acc2(&line, depth, &acc);
    base = vu0_add_xyz(base, *at);
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(m, view, right, high, base);
}

/*
 * A corner turned by the four rows of a sheet. The first row comes by value: it is read again for each corner, the
 * others through the pointer.
 */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return unit_square_corners[index];
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4_slot(*v, m, r);
    *out = r[0];
}

/* Draws a sprite that faces the camera. */
static __inline__ void draw_sprite(const vu0_q *at, f32 width, f32 height, f32 depth) {
    vu0_q m[4];
    vu0_q eye, row;
    s32 i;

    eye = way_between(*at, camera_position);
    row = D_00230450[current_view].rows[0];
    face(eye, row, at, width, height, depth, m);
    for (i = 0; i < 4; i++) {
        const vu0_q *rows = m;

        turn(&quad_corners[i], corner(i), rows[0], rows);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Copies a vector by address. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/*
 * Draws a strip between two points, turned to the camera. side is half of its width, across the strip and the line to
 * the camera; lift moves it towards the camera, so that it stands in front of the blade.
 */
static __inline__ void draw_strip(const vu0_q *from, const vu0_q *to, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    eye = way_to(*from, &camera_position);
    along = vu0_sub_xyz(*to, *from);
    near_side = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(near_side, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    far_side = vu0_sub_xyz(lift, side);
    near_side = side;
    near_side = vu0_add_xyz(near_side, lift);
    quad_corners[0] = vu0_add_xyz(*from, near_side);
    quad_corners[1] = vu0_add_xyz(*from, far_side);
    quad_corners[2] = vu0_add_xyz(*to, near_side);
    quad_corners[3] = vu0_add_xyz(*to, far_side);
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* The third row of a matrix. */
static __inline__ vu0_q third(const vu0_q *axes) {
    return axes[2];
}

/* Copies the texture coordinates of the one or the other end of the strip. */
static __inline__ void set_texture(const u8 *table, u8 odd) {
    if (odd) {
        copy_aligned(quad_colors.texcoords, entry(table, 4), 0x20);
    } else {
        copy_aligned(quad_colors.texcoords, entry(table, 3), 0x20);
    }
}

/* Draws the glowing edges of the two blades of the weapon, flares at their roots and flares on
   the holder moby; nothing is drawn out of range and the glow fades over the last 10 units. */
void blade_weapon_draw_glow(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q base;
    vu0_q tip;
    vu0_q point;
    f32 range, distance, near;
    f32 fade;
    s32 i, j;
    s32 color;

    if (effect_sphere_is_visible(draw_camera, &vars->holder->position, moby->draw_distance, 4.0f) == -1) {
        return;
    }
    distance = length_of(vu0_sub_xyz(moby->position, camera_position));

    /* How bright the glow is at this distance. */
    range = moby->draw_distance;
    near = range - 10.0f;
    if (distance < near) {
        fade = 1.0f;
    } else {
        if (distance > range - 0.0f) {
            return;
        }
        fade = 1.0f - (distance - near) / 10.0f;
    }

    for (i = 0; i < 2; i++) {
        s32 k = 0;
        s32 n = 0;
        f32 at, part;
        f32 length, size, height;

        moby_joint_world_position(moby, i + 1, &base);
        at = (game_frame_count + i * 4) % 16 * 0.125f;
        /* The edge starts a little below the bone. */
        base = difference_of(base, vu0_scale_xyz(third(moby->basis), vu0_const_x(0x3E4CCCCD)));
        if (at > 1.0f) {
            at -= 1.0f;
            n = 1;
        }
        at *= 0.7f;
        gs_set_texture(&quad_corners, 0x3F);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        while (at < 1.0f) {
            const u8 *table = strip_texcoord_sets;
            s32 odd = n & 1;
            const BladeGlowKey *key, *next;

            while (blade_glow_keys[k + 1].f0 < at) {
                k++;
            }
            key = &blade_glow_keys[k];
            next = &blade_glow_keys[k + 1];
            part = (at - key->f0) / (next->f0 - key->f0);
            length = lerp_float(key->length, next->length, part) * 3.0f;
            size = lerp_float(key->size, next->size, part) * 1.25f;
            color = color_mix(0x80000000, 0x80204080, lerp_float(key->f4, next->f4, part) * fade);
            set_colors(color);
            set_texture(table, odd);
            tip = difference_of(base, vu0_scale_xyz(third(moby->basis), vu0_float_x(length)));
            draw_strip(&base, &tip, size, 0.1f);
            n++;
            at += 0.7f;
        }
        size = 0.8f;
        color = ((s32)(rand_range(32.0f, 64.0f) * fade) << 24) + 0x102040;
        at = rand_range(size, 1.0f);
        height = rand_range(size, 1.0f);
        point = difference_of(base, vu0_scale_xyz(third(moby->basis), vu0_float_x(height + -0.3f)));
        gs_set_texture(&quad_corners, 0xC);
        set_colors(color);
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 4), 0x20);
        draw_sprite(&point, at, height, -0.5f);
    }

    /* The flares of the holder. */
    {
        vu0_q bone[4];

        moby_joint_world_matrix(vars->holder, 8, bone);
        gs_set_texture(&quad_corners, 0xB);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        color = color_mix(0x80000000, 0x80102040, fade);
        set_colors(color);
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 4), 0x20);
        for (j = 0; j < 6; j++) {
            put_at(&point, &blade_flare_points[j], bone);
            draw_sprite(&point, 0.4f, 0.3f, 0.1f);
        }
    }
}
