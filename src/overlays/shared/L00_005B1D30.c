/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

/* The screen's extent in GS coordinates. */
typedef struct {
    u8 pad00[0x10];
    s32 left;
    s32 top;
} Screen;

extern Screen D_001D3F40;
extern s32 D_00222250;
extern u8 *D_00222EE0;
extern void func_0044DF08(void *, u32, s64);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);

/* The vector (x, y, 0, 0). */
static __inline__ vu0_q flat(f32 x, f32 y) {
    return pcpyld_asm(0, vu0_quad_xy(x, y));
}

/* A corner of the picture as a GS coordinate with its depth and fog. */
#define CORNER(v)                                                        \
    ((s64)((s32)(vec_x(v) * 16.0f) + D_001D3F40.left - 8) |              \
     ((s64)((s32)(vec_y(v) * 16.0f) + D_001D3F40.top - 8) << 16) | depth)

/* Draws a picture on the screen, turned by an angle around a point of it that is given as a part of its size; it can be mirrored. */
void func_L00_005B1D30(f32 x, f32 y, f32 width, f32 height, f32 angle, s32 columns, s32 rows, s64 texture, s64 z,
                       s32 color, u8 flip_u, u8 flip_v, f32 pivot_u, f32 pivot_v) {
    vu0_q centre, across, down, left, right, above, below, corner;
    s32 u0, u1, v0, v1;
    s64 depth;
    f32 rest_v;
    u64 *packet;

    if (flip_u != 0) {
        u0 = columns << 4;
        u1 = 16;
    } else {
        u1 = columns << 4;
        u0 = 16;
    }
    if (flip_v != 0) {
        v0 = rows << 20;
        v1 = 0x100000;
    } else {
        v1 = rows << 20;
        v0 = 0x100000;
    }
    centre = flat(x, y);
    across = flat(width * func_00453928(angle), -width * func_00453940(angle));
    down = flat(height * func_00453940(angle), height * func_00453928(angle));
    *(u32 *)(D_00222EE0 + 0) = 0x10000007;
    *(u32 *)(D_00222EE0 + 4) = 0;
    *(u32 *)(D_00222EE0 + 8) = 0;
    *(u32 *)(D_00222EE0 + 12) = 0x50000007;
    rest_v = 1.0f - pivot_v;
    left = vu0_sub_xyz(centre, vu0_scale_xyz(across, vu0_float_x(1.0f - pivot_u)));
    below = vu0_scale_xyz(down, vu0_float_x(rest_v));
    right = vu0_add_xyz(centre, vu0_scale_xyz(across, vu0_float_x(pivot_u)));
    above = vu0_scale_xyz(down, vu0_float_x(pivot_v));
    depth = z << 32;
    packet = (u64 *)(D_00222EE0 + 0x10);
    D_00222EE0 = (u8 *)packet;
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
    D_00222EE0 += 0x70;
    func_0044DF08(&D_00222250, 6, texture);
}
