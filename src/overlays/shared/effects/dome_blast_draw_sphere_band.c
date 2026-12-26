/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 quad_corners[4];
extern u8 D_002239D0[4];
extern f32 dome_blast_band_vertex_positions[][3];
extern s32 dome_blast_band_vertex_colors[];
extern f32 dome_blast_band_vertex_texcoords[];
extern void gs_set_register_cached(void *, s32, u64, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void vu1_sprite_program_setup(void);
extern f32 angle_wrap_floor(f32);
extern f32 math_cos(f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void vu1_add_vertex_streams_packet(s32, void *, void *, void *, s32);

/* Sets w to 1. */
static __inline__ vu0_q with_unit_w(vu0_q v)
{
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Draws a textured band of a sphere: 20 segments over an angle of yaw between two angles of pitch, all in degrees,
   moved by a matrix, in one colour, added to the picture when additive is set. */
void dome_blast_draw_sphere_band(vu0_q *matrix, f32 sweep, f32 low, f32 high, s32 texture, s32 colour, s32 additive)
{
    f32 radians;
    f32 segments;
    f32 step;
    s32 i;

    gs_set_register_cached(quad_corners, 8, 0, 0);
    gs_set_register_cached(quad_corners, 0x14, 0xFF9000000260, 0);
    gs_set_register_cached(quad_corners, 0x47, 0x513F1, 0);
    gs_set_register_cached(quad_corners, 6, texture_cache_get_tex0(texture, 1), 0);
    if (additive) {
        gs_set_register_cached(quad_corners, 0x42, 0x8000000048, 0);
    } else {
        gs_set_register_cached(quad_corners, 0x42, 0x8000000041, 0);
    }
    radians = 0.017453292f;
    vu1_sprite_program_setup();
    segments = 20.0f;
    for (step = sweep * radians / segments, i = 0; i < 42; i += 2) {
        f32 t = i / 2;
        f32 angle = angle_wrap_floor(t * step);
        f32 u;
        vu0_q direction;
        vu0_q point[1];

        math_cos(angle);
        u = t / segments;
        dome_blast_band_vertex_colors[i] = colour;
        dome_blast_band_vertex_colors[i + 1] = colour;
        dome_blast_band_vertex_texcoords[i * 2] = u;
        dome_blast_band_vertex_texcoords[i * 2 + 1] = 0.0f;
        dome_blast_band_vertex_texcoords[i * 2 + 2] = u;
        dome_blast_band_vertex_texcoords[i * 2 + 3] = 1.0f;
        direction = with_unit_w(vector_from_angles(D_002239D0, 1.0f, angle, low * radians));
        point[0] = vu0_turn4(direction, matrix);
        dome_blast_band_vertex_positions[i][0] = vec_x(point[0]);
        dome_blast_band_vertex_positions[i][1] = vec_y(point[0]);
        dome_blast_band_vertex_positions[i][2] = vec_z(point[0]);
        direction = with_unit_w(vector_from_angles(D_002239D0, 1.0f, angle, high * radians));
        point[0] = vu0_turn4(direction, matrix);
        dome_blast_band_vertex_positions[i + 1][0] = vec_x(point[0]);
        dome_blast_band_vertex_positions[i + 1][1] = vec_y(point[0]);
        dome_blast_band_vertex_positions[i + 1][2] = vec_z(point[0]);
    }
    vu1_add_vertex_streams_packet(42, dome_blast_band_vertex_positions, dome_blast_band_vertex_colors, dome_blast_band_vertex_texcoords, 1);
}
