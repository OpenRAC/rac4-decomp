/* cflags: @stackargs -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *dma_packet_cursor_l01;
extern s32 screen_info[];
extern vu0_q gs_rotated_sprite_giftag[];
extern s32 quad_corners;
extern f32 angle_wrap_floor(f32);
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern void gs_state_cache_update(s32 *, u32, s64);

/* The vector (x, y, 0, 0). */
static __inline__ vu0_q flat(f32 x, f32 y) {
    return pcpyld_asm(0, vu0_quad_xy(x, y));
}

/* The packet word of a corner: x, y and the depth. */
static __inline__ u64 vertex(vu0_q corner) {
    return (s64)(((s32)vec_x(corner) << 4) + screen_info[4] - 8) | (s64)(((s32)vec_y(corner) << 4) + screen_info[5] - 8) << 16 | 0xFFFFF000000000UL;
}

void gs_draw_rotated_sprite(s32 x, s32 y, s32 a2, s32 a3, s32 w, s32 h, s32 u, s32 v, s32 du, s32 dv, f32 angle, s64 color, s64 tex) STACK_ARGS;

/* Queues a textured quad rotated by angle radians about one of its corners. */
void gs_draw_rotated_sprite(s32 x, s32 y, s32 a2, s32 a3, s32 width, s32 height, s32 u, s32 v, s32 du, s32 dv, f32 angle, s64 color, s64 tex) {
    vu0_q center, down, side, c0, c1, c2;
    s32 end, u0, u1, v0, v1;
    s64 *packet;

    u0 = u << 4;
    u1 = (u + du) << 4;
    end = v + dv;
    angle = angle_wrap_floor(angle);
    center = flat(x, y);
    down = flat(height * math_sin(angle), height * math_cos(angle));
    side = flat(-width * math_cos(angle), width * math_sin(angle));
    v0 = v << 20;
    v1 = end << 20;
    c0 = vu0_add_xyz(vu0_sub_xyz(center, down), side);
    c1 = vu0_sub_xyz(center, down);
    c2 = vu0_add_xyz(center, side);
    *(s32 *)(dma_packet_cursor_l01 + 0) = 0x10000007;
    *(s32 *)(dma_packet_cursor_l01 + 4) = 0;
    *(s32 *)(dma_packet_cursor_l01 + 8) = 0;
    *(s32 *)(dma_packet_cursor_l01 + 0xC) = 0x50000007;
    dma_packet_cursor_l01 += 0x10;
    *(vu0_q *)dma_packet_cursor_l01 = gs_rotated_sprite_giftag[0];
    dma_packet_cursor_l01 += 0x10;
    packet = (s64 *)dma_packet_cursor_l01;
    packet[0] = tex;
    packet[1] = 0x154;
    packet[2] = color;
    packet[3] = v0 + u0;
    packet[4] = vertex(c0);
    packet[5] = v0 + u1;
    packet[6] = vertex(c1);
    packet[7] = v1 + u0;
    packet[8] = vertex(c2);
    packet[9] = v1 + u1;
    packet[10] = vertex(center);
    packet[11] = 0;
    dma_packet_cursor_l01 += 0x60;
    gs_state_cache_update(&quad_corners, 6, tex);
}
