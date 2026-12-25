/* Not matching yet: SIZE ours 700 / disc 720 (tools/try_func.py func_L01_0052C1D8 --diff). Not part of the build. */
/* cflags: -fno-gcse -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    vu0_q f70[2];
} Quad;

extern u8 D_00222B10[4];
extern vu0_q D_002301E0[];
f32 D_0021E25C = 0.1f;
s32 D_0021E264 = 0xC8;
s32 D_0021E268 = 0x78;
f32 D_0021E260 = 0.0f;
f32 D_0021E26C = 0.03f;
f32 D_0021E270 = 1.3f;
extern f32 func_004725D8(f32, f32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);
extern void func_L01_0052BE58(void);

static __inline__ f32 lane_y(vu0_q v) {
    vu0_q lane;

    __asm__("vaddy.x %0, $vf0, %1y" : "=j"(lane) : "j"(v));
    return vec_x(lane);
}

static __inline__ vu0_q turn(vu0_q v, vu0_q a, vu0_q b, vu0_q c, s32 *acc) {
    vu0_q r;

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(*acc) : "j"(a), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(*acc) : "0"(*acc), "j"(b), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(*acc) : "0"(*acc), "j"(c), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(*acc), "j"(v));
    return r;
}

/* Draws a camera-facing quad that drifts sideways with a wobbling phase. */
void func_L01_0052C1D8(void) {
    struct {
        Quad quad;
        vu0_q corners[4];
    } f;
    vu0_q row0, row1, row2, centre;
    f32 low, high, step, reach, third, sway;
    vu0_q turned;
    u32 color;
    u64 up, side, back, down, zero;
    s32 acc;
    s32 n;
    s32 i;

    high = 0.1f;
    if (D_0021E25C * high * 2.0f < D_0021E260) {
        low = -0.1f;
        high = 0.0f;
    } else {
        low = -0.1f;
        if (D_0021E260 < D_0021E25C * low * 2.0f) {
            low = 0.0f;
        }
    }
    step = func_004725D8(low, high);
    for (n = 3; n != -1; n--) {
    }
    func_L01_0055B1C0(&f.quad, -1, 1, 0x80);
    D_0021E260 += step * D_0021E26C;
    color = (D_0021E264 << 24) | (D_0021E268 << 16) | (D_0021E268 << 8) | D_0021E268;
    reach = D_0021E260 * D_0021E25C;
    reach += reach;
    third = D_0021E25C / 3.0f;
    sway = D_0021E270;
    f.quad.color[0] = f.quad.color[1] = f.quad.color[2] = f.quad.color[3] = color;
    f.quad.uv[0][0] = 0.0f;
    f.quad.uv[0][1] = 0.0f;
    f.quad.uv[1][0] = 0.0f;
    f.quad.uv[1][1] = 1.0f;
    f.quad.uv[2][0] = 1.0f;
    f.quad.uv[2][1] = 0.0f;
    f.quad.uv[3][0] = 1.0f;
    f.quad.uv[3][1] = 1.0f;
    zero = vu0_pair_const(0, 0);
    up = vu0_pair_const(0, 0x3F800000);
    side = vu0_pair_const(0x3F800000, 0);
    f.corners[0] = vu0_join(up, side);
    back = vu0_pair_const(0xBF800000, 0);
    f.corners[1] = vu0_join(up, back);
    down = vu0_pair_const(0, 0xBF800000);
    f.corners[2] = vu0_join(down, side);
    f.corners[3] = vu0_join(down, back);
    row0 = D_002301E0[0];
    row1 = D_002301E0[1];
    row2 = D_002301E0[2];
    centre = vu0_add_xyz(D_002301E0[-2], turn(vu0_join(vu0_z_float(D_0021E25C), zero), row0, row1, row2, &acc));
    for (i = 0; i < 4; i++) {
        f.corners[i] = vu0_scale_xyz(f.corners[i], vu0_float_x(third));
        f.corners[i] = vu0_set_y(f.corners[i], vu0_float_x(sway * lane_y(f.corners[i])));
        f.corners[i] = vu0_set_y(f.corners[i], vu0_float_x(lane_y(f.corners[i]) + reach));
        turned = turn(f.corners[i], row0, row1, row2, &acc);
        f.quad.v[i] = vu0_add_xyz(centre, turned);
        f.corners[i] = turned;
        f.quad.v[i] = vu0_set_w(f.quad.v[i], vu0_w_const(0x3F80));
    }
    func_0044DB58(D_00222B10, &f.quad, 0, 0);
    func_L01_0052BE58();
}
