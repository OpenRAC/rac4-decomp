/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* The screen's extent in GS coordinates. */
typedef struct {
    u8 pad00[0x10];
    s32 left;
    s32 top;
} Screen;

extern Screen screen_info;
extern s32 quad_draw_context_full;
extern u8 *dma_packet_ptr;
extern void gs_state_cache_update(void *, u32, s64);
extern f32 math_cos(f32);
extern f32 math_sin(f32);

/* The vector (x, y, 0, 0). */
static __inline__ vu0_q flat(f32 x, f32 y) {
    return pcpyld_asm(0, vu0_quad_xy(x, y));
}

/* A corner of the picture as a GS coordinate with its depth and fog. */
#define CORNER(v)                                                        \
    ((s64)((s32)(vec_x(v) * 16.0f) + D_001D3F40.left - 8) |              \
     ((s64)((s32)(vec_y(v) * 16.0f) + D_001D3F40.top - 8) << 16) | depth)

/* Draws a textured picture on screen, rotated by an angle about a pivot given as a fraction of
   its size, optionally mirrored horizontally or vertically. */
void screen_picture_draw_rotated(f32 x, f32 y, f32 width, f32 height, f32 angle, s32 texture_width, s32 texture_height, s64 texture, s64 screen_depth,
                       s32 color, u8 flip_u, u8 flip_v, f32 pivot_x, f32 pivot_y) {
    vu0_q centre, across, down, left, right, above, below, corner;
    s32 u0, u1, v0, v1;
    s64 depth;
    f32 rest_v;
    u64 *packet;

    if (flip_u != 0) {
        u0 = texture_width << 4;
        u1 = 16;
    } else {
        u1 = texture_width << 4;
        u0 = 16;
    }
    if (flip_v != 0) {
        v0 = texture_height << 20;
        v1 = 0x100000;
    } else {
        v1 = texture_height << 20;
        v0 = 0x100000;
    }
    centre = flat(x, y);
    across = flat(width * math_cos(angle), -width * math_sin(angle));
    down = flat(height * math_sin(angle), height * math_cos(angle));
    *(u32 *)(dma_packet_ptr + 0) = 0x10000007;
    *(u32 *)(dma_packet_ptr + 4) = 0;
    *(u32 *)(dma_packet_ptr + 8) = 0;
    *(u32 *)(dma_packet_ptr + 12) = 0x50000007;
    rest_v = 1.0f - pivot_y;
    left = vu0_sub_xyz(centre, vu0_scale_xyz(across, vu0_float_x(1.0f - pivot_x)));
    below = vu0_scale_xyz(down, vu0_float_x(rest_v));
    right = vu0_add_xyz(centre, vu0_scale_xyz(across, vu0_float_x(pivot_x)));
    above = vu0_scale_xyz(down, vu0_float_x(pivot_y));
    depth = screen_depth << 32;
    packet = (u64 *)(dma_packet_ptr + 0x10);
    dma_packet_ptr = (u8 *)packet;
    packet[0] = 0xB400000000008001;
    packet[1] = 0x53535353106;
    packet[2] = texture;
    packet[3] = 0x154;
    packet[4] = color;
    packet[5] = u0 | v0;
    corner = vu0_add_xyz(left, below);
    packet[6] = CORNER(corner);
    packet[7] = u1 | v0;
    corner = vu0_add_xyz(right, below);
    packet[8] = CORNER(corner);
    packet[9] = u0 | v1;
    corner = vu0_sub_xyz(left, above);
    packet[10] = CORNER(corner);
    packet[11] = u1 | v1;
    corner = vu0_sub_xyz(right, above);
    packet[12] = CORNER(corner);
    packet[13] = 0;
    dma_packet_ptr += 0x70;
    gs_state_cache_update(&quad_draw_context_full, 6, texture);
}
