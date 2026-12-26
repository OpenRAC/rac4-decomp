/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    vu0_q pad40[4];
} Cuboid;

typedef struct {
    s32 from;
    s32 to;
    u8 pad8[4];
    f32 bottom;
    f32 top;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Cuboid *level_cuboids;
extern s32 game_frame_count;
extern s32 quad_corners;
extern s32 draw_camera;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_disc_rim_band(void *, const vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* A vector made half a unit longer. */
static __inline__ vu0_q longer(vu0_q v) {
    return resized(v, length_of(v) + 0.5f);
}

/* The same as resized, with the squared length stored before the root is started. */
static __inline__ vu0_q resized_side(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* A side vector made half a unit longer. */
static __inline__ vu0_q longer_side(vu0_q v) {
    return resized_side(v, length_of(v) + 0.5f);
}

/* Draws an energy wall between two cuboids: two bands with the same place, the second one wider, their pictures moving with the
 * frame counter. */
void energy_wall_draw_bands(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q from, way;
    f32 length;

    if (vars->from == -1 || vars->to == -1) {
        return;
    }
    from = level_cuboids[vars->from].position;
    way = vu0_sub_xyz(level_cuboids[vars->to].position, from);
    length = length_of(way);
    {
        vu0_q rows[4];
        vu0_q side;
        f32 low, start;

        gs_set_texture_pal(&quad_corners, 28);
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        rows[0] = way;
        side = vu0_join(vu0_pair_const_q(0, 0), vu0_pair_mixed(vars->top - vars->bottom, 1.0f));
        rows[2] = side;
        side = vu0_cross_xyz(way, side, way);
        rows[1] = resized(side, length);
        rows[3] = vu0_set_z(from, vu0_load_x(vars->bottom));
        low = (game_frame_count % 100) / 100.0f;
        draw_disc_rim_band(&draw_camera, rows, 0xFF004050, 0xFF004050, 16, 0, 1, low, 0.0f, 1.0f);
        gs_set_texture_pal(&quad_corners, 11);
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        rows[0] = longer(rows[0]);
        rows[1] = longer_side(rows[1]);
        start = (game_frame_count % 100) / 100.0f;
        low = (game_frame_count % 42) / 42.0f;
        draw_disc_rim_band(&draw_camera, rows, 0xB0103060, 0xB0103060, 16, 0, 1, low, start, 1.0f);
    }
}
