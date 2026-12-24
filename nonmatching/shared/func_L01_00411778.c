/* Not matching yet: SIZE ours 948 / disc 936 (tools/try_func.py func_L01_00411778 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern s32 D_00223790;
extern s32 D_001D3F40[];
extern vu0_q D_0021F920[];
extern s32 D_00222B10[];
extern f32 func_00453BA0(f32);
extern f32 func_00453940(f32);
extern f32 func_00453928(f32);
extern s32 func_0044DF08(s32 *, u32, s64);

/* Queues a textured quad rotated by angle radians about one of its corners. */
void func_L01_00411778(s32 x, s32 y, s32 a2, s32 a3, s32 w, s32 h, s32 u, s32 v, s32 du, s32 dv, f32 angle, s64 color, s64 tex) {
    vu0_q center, down, side, c0, c1, c2;
    f32 fx, fy, fh;
    s32 u_right, v1, u_left, v_top, v_bottom;
    s64 depth;
    s64 *data;

    u_left = u << 4;
    u_right = (u + du) << 4;
    v1 = v + dv;
    fh = h;
    angle = func_00453BA0(angle);
    fx = x;
    fy = y;
    center = vu0_pack(vu0_pair(vu0_word(fx), vu0_word(fy)), 0);
    v_top = v << 20;
    fx = fh * func_00453940(angle);
    fy = fh * func_00453928(angle);
    down = vu0_pack(vu0_pair(vu0_word(fx), vu0_word(fy)), 0);
    v_bottom = v1 << 20;
    fx = (f32)-w * func_00453928(angle);
    fy = (f32)w * func_00453940(angle);
    depth = 0xFFFFF000000000UL;
    side = vu0_pack(vu0_pair(vu0_word(fx), vu0_word(fy)), 0);
    c1 = vu0_sub_xyz(center, down);
    c0 = vu0_add_xyz(c1, side);
    *(s32 *)(D_00223790 + 0) = 0x10000007;
    *(s32 *)(D_00223790 + 4) = 0;
    *(s32 *)(D_00223790 + 8) = 0;
    *(s32 *)(D_00223790 + 0xC) = 0x50000007;
    D_00223790 += 0x10;
    *(vu0_q *)D_00223790 = D_0021F920[0];
    D_00223790 += 0x10;
    c2 = vu0_add_xyz(center, side);
    data = (s64 *)D_00223790;
    data[0] = tex;
    data[1] = 0x154;
    data[2] = color;
    data[3] = v_top + u_left;
    data[4] = (s64)(((s32)vec_x(c0) << 4) + D_001D3F40[4] - 8) | (s64)(((s32)vec_y(c0) << 4) + D_001D3F40[5] - 8) << 16 | depth;
    data[5] = v_top + u_right;
    data[6] = (s64)(((s32)vec_x(c1) << 4) + D_001D3F40[4] - 8) | (s64)(((s32)vec_y(c1) << 4) + D_001D3F40[5] - 8) << 16 | depth;
    data[7] = v_bottom + u_left;
    data[8] = (s64)(((s32)vec_x(c2) << 4) + D_001D3F40[4] - 8) | (s64)(((s32)vec_y(c2) << 4) + D_001D3F40[5] - 8) << 16 | depth;
    data[9] = v_bottom + u_right;
    data[10] = (s64)(((s32)vec_x(center) << 4) + D_001D3F40[4] - 8) | (s64)(((s32)vec_y(center) << 4) + D_001D3F40[5] - 8) << 16 | depth;
    data[11] = 0;
    D_00223790 += 0x60;
    func_0044DF08(D_00222B10, 6, tex);
}
