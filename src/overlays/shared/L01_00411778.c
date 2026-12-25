/* cflags: @stackargs -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"

extern u8 *D_00223790;
extern s32 D_001D3F40[];
extern vu0_q D_0021F920[];
extern s32 D_00222B10;
extern f32 func_00453BA0(f32);
extern f32 func_00453940(f32);
extern f32 func_00453928(f32);
extern void func_0044DF08(s32 *, u32, s64);

/* The vector (x, y, 0, 0). */
static __inline__ vu0_q flat(f32 x, f32 y) {
    return pcpyld_asm(0, vu0_quad_xy(x, y));
}

/* The packet word of a corner: x, y and the depth. */
static __inline__ u64 vertex(vu0_q corner) {
    return (s64)(((s32)vec_x(corner) << 4) + D_001D3F40[4] - 8) | (s64)(((s32)vec_y(corner) << 4) + D_001D3F40[5] - 8) << 16 | 0xFFFFF000000000UL;
}

void func_L01_00411778(s32 x, s32 y, s32 a2, s32 a3, s32 w, s32 h, s32 u, s32 v, s32 du, s32 dv, f32 angle, s64 color, s64 tex) STACK_ARGS;

/* Queues a textured quad rotated by angle radians about one of its corners. */
void func_L01_00411778(s32 x, s32 y, s32 a2, s32 a3, s32 w, s32 h, s32 u, s32 v, s32 du, s32 dv, f32 angle, s64 color, s64 tex) {
    vu0_q center, down, side, c0, c1, c2;
    s32 end, u0, u1, v0, v1;
    s64 *data;

    u0 = u << 4;
    u1 = (u + du) << 4;
    end = v + dv;
    angle = func_00453BA0(angle);
    center = flat(x, y);
    down = flat(h * func_00453940(angle), h * func_00453928(angle));
    side = flat(-w * func_00453928(angle), w * func_00453940(angle));
    v0 = v << 20;
    v1 = end << 20;
    c0 = vu0_add_xyz(vu0_sub_xyz(center, down), side);
    c1 = vu0_sub_xyz(center, down);
    c2 = vu0_add_xyz(center, side);
    *(s32 *)(D_00223790 + 0) = 0x10000007;
    *(s32 *)(D_00223790 + 4) = 0;
    *(s32 *)(D_00223790 + 8) = 0;
    *(s32 *)(D_00223790 + 0xC) = 0x50000007;
    D_00223790 += 0x10;
    *(vu0_q *)D_00223790 = D_0021F920[0];
    D_00223790 += 0x10;
    data = (s64 *)D_00223790;
    data[0] = tex;
    data[1] = 0x154;
    data[2] = color;
    data[3] = v0 + u0;
    data[4] = vertex(c0);
    data[5] = v0 + u1;
    data[6] = vertex(c1);
    data[7] = v1 + u0;
    data[8] = vertex(c2);
    data[9] = v1 + u1;
    data[10] = vertex(center);
    data[11] = 0;
    D_00223790 += 0x60;
    func_0044DF08(&D_00222B10, 6, tex);
}
