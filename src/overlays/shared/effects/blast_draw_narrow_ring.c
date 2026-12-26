/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q vertices[4];
    u32 colors[4];
    f32 uv[4][2];
    u64 zero;
    u64 texture;
    u64 alpha;
    u64 test;
} Packet;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x10];
    s32 alpha;
    f32 radius;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    u8 *moby;
} Hero;

extern Hero *current_hero;
s32 blast_ring_blend_a __attribute__((weak)) = 0;
s32 blast_ring_blend_b __attribute__((weak)) = 1;
s32 blast_ring_blend_c __attribute__((weak)) = 0;
s32 blast_ring_blend_d __attribute__((weak)) = 1;
s32 blast_ring_blend_fix __attribute__((weak)) = 0x80;
s32 blast_ring_texture_id __attribute__((weak)) = 0x2B;
s32 blast_ring_color __attribute__((weak)) = 0x204080;
f32 blast_ring_scale __attribute__((weak)) = 1.0f;
extern vu0_q blast_ring_vertex_vectors[];
vu0_q *blast_ring_vertices __attribute__((weak)) = blast_ring_vertex_vectors;
typedef struct {
    s16 vertex;
    s16 uv;
} Corner;

extern Corner blast_ring_corners[][4];
extern f32 blast_ring_texture_coords[][2];
extern u8 quad_corners[4];
extern u64 texture_cache_get_tex0(s32, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void gfx_draw_textured_quad(void *, Packet *, s32, s32);

static __inline__ vu0_q *camera_rows(Hero *hero) {
    return (vu0_q *)(hero->moby + 0xC0);
}

/* Draws the narrow ring of the blast: 64 textured quads scaled, turned by the hero's matrix and
   lifted along the up vector, with the radius at +0x34 of the vars. */
void blast_draw_narrow_ring(Moby *moby) {
    Packet packet;
    vu0_q matrix[3];
    vu0_q lift;
    Vars *vars;
    s32 i;
    s32 j;
    s32 uv_index;
    s32 n;

    for (n = 3; n != -1; n--) {
    }
    vars = moby->vars;
    packet.texture = texture_cache_get_tex0(blast_ring_texture_id, 1);
    packet.test = (u64)blast_ring_blend_a | ((u64)blast_ring_blend_b << 2) | ((u64)blast_ring_blend_c << 4) | ((u64)blast_ring_blend_d << 6) |
                  ((u64)blast_ring_blend_fix << 32);
    packet.alpha = 0xFF9000000260UL;
    qzero_r(&matrix[0]);
    qzero_r(&matrix[1]);
    qzero_r(&matrix[2]);
    packet.zero = 0;
    ((f32 *)&matrix[0])[0] = vars->radius;
    ((f32 *)&matrix[1])[1] = vars->radius;
    ((f32 *)&matrix[2])[2] = vars->radius * 0.125f;
    packet.colors[3] = blast_ring_color + (vars->alpha << 24);
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3];
    lift = vu0_scale_xyz(gravity_get_direction(vars->position, 1), vu0_const_x(0x3E800000));
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            uv_index = blast_ring_corners[i][j].uv;
            packet.vertices[j] = vu0_scale_xyz(blast_ring_vertices[blast_ring_corners[i][j].vertex], vu0_load_x(blast_ring_scale));
            packet.uv[j][0] = blast_ring_texture_coords[uv_index][0];
            packet.uv[j][1] = blast_ring_texture_coords[uv_index][1];
            packet.vertices[j] = vu0_turn(packet.vertices[j], matrix);
            packet.vertices[j] = vu0_turn(packet.vertices[j], camera_rows(current_hero));
            packet.vertices[j] = vu0_add_xyz(packet.vertices[j], vars->position);
            packet.vertices[j] = vu0_add_xyz(packet.vertices[j], lift);
        }
        gfx_draw_textured_quad(quad_corners, &packet, 0, 0);
    }
}
