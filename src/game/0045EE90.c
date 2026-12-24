/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

extern u8 *D_00221E20;
extern s32 D_001D3F40[];
extern s32 D_0023F430[];
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);

/* v with x and y set. */
static __inline__ vu0_q flat(vu0_q v, f32 x, f32 y) {
    return vu0_set_xy(v, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
}

/* The packet word of a corner: x, y and the depth. */
static __inline__ u64 vertex(vu0_q corner) {
    return (u64)(((s32)vec_x(corner) + D_001D3F40[4] - 8) | ((s64)((s32)vec_y(corner) + D_001D3F40[5] - 8) << 16))
           | ((s64)D_0023F430[0] << 32);
}

/* Draws the texture given by tex0, texels 0 to (tw, th), as a blended quad centred on (x, y) and rotated
   by angle; h is the half size along the angle and w the half size across it. first, second and third
   are read before they are set, as on the disc: only their unused lanes z and w are left. */
void func_0045EE90(f32 x, f32 y, f32 w, f32 h, f32 angle, s32 tw, s32 th, u64 tex0) {
    vu0_q first, second, third;
    vu0_q center, along, across;
    vu0_q c0, c1, c2, c3;
    u64 *packet;
    u8 *p;

    center = flat(third, x, y);
    along = flat(first, h * func_00453940(angle), h * func_00453928(angle));
    across = flat(second, -w * func_00453928(angle), w * func_00453940(angle));
    c0 = vu0_sub_xyz(vu0_add_xyz(center, along), across);
    c1 = vu0_add_xyz(vu0_add_xyz(center, along), across);
    c2 = vu0_sub_xyz(vu0_sub_xyz(center, along), across);
    c3 = vu0_add_xyz(vu0_sub_xyz(center, along), across);
    *(s32 *)(D_00221E20 + 0) = 0x10000007;
    *(s32 *)(D_00221E20 + 4) = 0;
    *(s32 *)(D_00221E20 + 8) = 0;
    *(s32 *)(D_00221E20 + 0xC) = 0x50000007;
    p = D_00221E20;
    packet = (u64 *)(p + 0x10);
    D_00221E20 = (u8 *)packet;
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
    D_00221E20 += 0x70;
}
