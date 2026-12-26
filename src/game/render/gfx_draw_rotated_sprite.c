/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 *display_list_cursor;
extern s32 screen_info[];
extern s32 hud_texture_tables[];
extern f32 math_cos(f32);
extern f32 math_sin(f32);

/* v with x and y set. */
static __inline__ vu0_q flat(vu0_q v, f32 x, f32 y) {
    return vu0_set_xy(v, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
}

/* The packet word of a corner: x, y and the depth. */
static __inline__ u64 vertex(vu0_q corner) {
    return (u64)(((s32)vec_x(corner) + screen_info[4] - 8) | ((s64)((s32)vec_y(corner) + screen_info[5] - 8) << 16))
           | ((s64)hud_texture_tables[0] << 32);
}

/* Draws the texture given by tex0, texels 0 to (tw, th), as a blended quad centred on (x, y) and rotated
   by angle; h is the half size along the angle and w the half size across it. first, second and third
   are read before they are set, as on the disc: only their unused lanes z and w are left. */
void gfx_draw_rotated_sprite(f32 x, f32 y, f32 w, f32 h, f32 angle, s32 tw, s32 th, u64 tex0) {
    vu0_q first, second, third;
    vu0_q center, along, across;
    vu0_q c0, c1, c2, c3;
    u64 *packet;
    u8 *p;

    center = flat(third, x, y);
    along = flat(first, h * math_sin(angle), h * math_cos(angle));
    across = flat(second, -w * math_cos(angle), w * math_sin(angle));
    c0 = vu0_sub_xyz(vu0_add_xyz(center, along), across);
    c1 = vu0_add_xyz(vu0_add_xyz(center, along), across);
    c2 = vu0_sub_xyz(vu0_sub_xyz(center, along), across);
    c3 = vu0_add_xyz(vu0_sub_xyz(center, along), across);
    *(s32 *)(display_list_cursor + 0) = 0x10000007;
    *(s32 *)(display_list_cursor + 4) = 0;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 0xC) = 0x50000007;
    p = display_list_cursor;
    packet = (u64 *)(p + 0x10);
    display_list_cursor = (u8 *)packet;
    packet[0] = 0xB400000000008001UL;
    packet[1] = 0x53535353106UL;
    packet[2] = tex0;
    packet[3] = 0x154;
    packet[4] = 0x807F7F7F;
    packet[5] = tw << 4;
    packet[6] = vertex(c0);
    packet[7] = (th << 20) + (tw << 4);
    packet[8] = vertex(c1);
    packet[9] = 0;
    packet[10] = vertex(c2);
    packet[11] = th << 20;
    packet[12] = vertex(c3);
    packet[13] = 0;
    display_list_cursor += 0x70;
}
