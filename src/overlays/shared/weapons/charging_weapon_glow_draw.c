/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xF4];
    f32 texture_phase;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u32 u;
    u32 v;
} Offset;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q unit_square_corners[];
extern Offset charging_weapon_glow_offset[];
extern void points_rotate_about_center(void *, u64, s32, void *, f32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Returns the dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Both words of an offset in one register. */
static __inline__ u64 offset_words(Offset offset) {
    return ((u64)offset.v << 32) | offset.u;
}

/* Moves the texture of a sheet along by the phase. */
static __inline__ void scroll(void *sheet, Offset offset, f32 phase) {
    points_rotate_about_center(sheet, offset_words(offset), 4, quad_colors.texcoords, phase);
}

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return unit_square_corners[index];
}

/* A corner turned by the four rows of a sheet. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Returns a vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* Places the four corners of a sheet; the position becomes a point (w = 1) for good. */
static __inline__ void place_at(const vu0_q *basis, vu0_q *position, f32 width, f32 height) {
    vu0_q m[4];
    vu0_q *rows = m;
    vu0_q x = basis[0];
    vu0_q y = scaled(basis[1], width);
    vu0_q z = scaled(basis[2], height);
    s32 i;

    *position = vu0_set_w(*position, vu0_w_bits(0x3F800000));
    set_rows(rows, x, y, z, *position);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&quad_corners[i], corner(i), row[0], row);
    }
}

/* Places the four corners of a sheet around a position. */
static __inline__ void place(const vu0_q *basis, vu0_q position, f32 width, f32 height) {
    vu0_q m[4];
    vu0_q *rows = m;
    s32 i;

    set_rows(rows, basis[0], scaled(basis[1], width), scaled(basis[2], height), vu0_set_w(position, vu0_w_bits(0x3F800000)));
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&quad_corners[i], corner(i), row[0], row);
    }
}

/* Draws the glow of a lamp as two sheets, a wide faint one and a narrow bright one, more of it the more the lamp points along
 * a direction. */
void charging_weapon_glow_draw(Moby *moby, vu0_q *frame, vu0_q direction, f32 near, f32 fade) {
    Vars *vars;
    vu0_q position;
    s32 color;
    f32 facing;
    f32 rest;
    f32 width;
    f32 height;

    if (near == 0.0f || fade == 0.0f) {
        return;
    }
    vars = moby->vars;
    rest = 1.0f - near;
    facing = dot(frame[0], direction);
    {
        Offset offset = charging_weapon_glow_offset[0];

        {
            color = ((s32)(fabs_asm(facing) * fade * 32.0f) << 24) | 0x40ED;
            width = rest * 12.0f + 3.0f;
            height = rest * 10.5f + 1.5f;
            position = moby->position;
            position = vu0_add_xyz(position, vu0_scale_xyz(frame[0], vu0_float_x(rest * 12.0f + 0.5f)));
            quad_colors.colors[0] = color;
            quad_colors.colors[1] = color;
            quad_colors.colors[2] = color;
            quad_colors.colors[3] = color;
            gs_set_texture(&quad_corners, 0x37);
            gs_set_blend_mode(&quad_corners, 0, 2, 1);
            copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
            scroll(&quad_corners, offset, vars->texture_phase);
            place_at(moby->basis, &position, width, height);
            draw_buffers_submit_quad(&quad_corners, 1);
        }
        {
            position = moby->position;
            position = vu0_add_xyz(position, vu0_scale_xyz(frame[0], vu0_float_x(rest * 12.0f + 0.5f)));
            color = ((s32)(fabs_asm(facing) * fade * 144.0f) << 24) | 0x40ED;
            width = rest * 7.0f + 3.0f;
            height = rest * 5.5f + 1.5f;
            quad_colors.colors[0] = color;
            quad_colors.colors[1] = color;
            quad_colors.colors[2] = color;
            quad_colors.colors[3] = color;
            {
                gs_set_texture(&quad_corners, 0x39);
                gs_set_blend_mode(&quad_corners, 0, 2, 1);
                copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
                scroll(&quad_corners, offset, vars->texture_phase);
            }
            place(moby->basis, position, width, height);
            draw_buffers_submit_quad(&quad_corners, 1);
        }
    }
}
