/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    s32 kind;
    Moby *moby;
} Target;

typedef struct {
    u8 pad0[0x1D4];
    s32 f1D4;
    u8 pad1D8[0x673 - 0x1D8];
    u8 order_icon;
    u8 pad674[0x6A4 - 0x674];
    s16 f6A4;
    u8 pad6A6[0x6BC - 0x6A6];
    Target *f6BC;
} Vars;

struct Moby {
    u8 pad0[0xC];
    f32 bounding_radius;
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x100 - 0xB0];
};

typedef struct {
    s32 texture;
    u32 color;
    u8 pad8[0x18];
} Icon;

extern u8 moby_get_jump_state(void *);
extern void gs_set_texture_by_lookup(void *, s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} quad_colors;
extern Moby *moby_array;
extern vu0_q camera_basis[];
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];
extern Icon squad_command_types[];

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The camera's axes, made smaller, and put a distance in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, vu0_q size, f32 distance) {
    vu0_q x, y, z;
    vu0_q saved[2];

    x = camera_basis[0];
    y = vu0_scale_xyz(camera_basis[1], size);
    z = vu0_scale_xyz(camera_basis[2], size);
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_in(x, -distance, saved), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* Draws a small square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *position, vu0_q size) {
    vu0_q m[4];
    s32 i;

    face(position, m, size, 0.0f);
    for (i = 0; i < 4; i++) {
        transform(&quad_corners[i], &unit_square_corners[i], m);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Moves a point up by a height in a field, in 512ths. */
static __inline__ void raise_by(vu0_q *v, const f32 *height) {
    vu0_q p = *v;

    p = vu0_add_z(p, vu0_float_x(*height * 0.001953125f));
    *v = p;
}

/* Moves a point up by 2.2. */
static __inline__ void raise_far(vu0_q *v) {
    vu0_q p = *v;

    p = vu0_add_z(p, vu0_const_x(0x400CCCCD));
    *v = p;
}

/* The object a number stands for; none for a negative one. */
static __inline__ Moby *moby_at(s32 index) {
    Moby *moby = 0;

    if (index >= 0) {
        moby = &moby_array[index];
    }
    return moby;
}

/* Draws the icon of what an object holds above it, and above its target. */
void squad_bot_draw_order_icons(Moby *moby) {
    Vars *vars = moby->vars;
    u32 color;
    s32 texture;
    s16 count;
    s32 full = 0xC0;

    if (moby_get_jump_state(moby)) {
        return;
    }
    texture = squad_command_types[vars->order_icon].texture;
    if (texture != 0) {
        vu0_q place;

        color = squad_command_types[vars->order_icon].color;
        count = vars->f6A4 > 10 ? 10 : vars->f6A4;
        place = moby->position;
        raise_far(&place);
        color = (color & 0xFFFFFF) | (count * full / 10) << 24;
        gs_set_texture_by_lookup(&quad_corners, texture, 0);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        quad_colors.colors[0] = color;
        quad_colors.colors[1] = color;
        quad_colors.colors[2] = color;
        quad_colors.colors[3] = color;
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        draw_square(&place, vu0_const_x(0x3ECCCCCD));
        if (vars->f6BC != 0 && vars->f6BC->kind == 7 && vars->f6BC->moby != 0) {
            Moby *target = moby_at(vars->f6BC->moby->vars->f1D4);

            if (target != 0) {
                vu0_q above = target->position;

                raise_by(&above, &target->bounding_radius);
                draw_square(&above, vu0_const_x(0x3ECCCCCD));
            }
        }
        if (vars->f6BC != 0 && vars->f6BC->kind == 3 && vars->f6BC->moby != 0) {
            vu0_q above = vars->f6BC->moby->position;

            raise_far(&above);
            draw_square(&above, vu0_const_x(0x3ECCCCCD));
        }
    }
}
