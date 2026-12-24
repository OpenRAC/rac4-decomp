/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q *corners;
    s32 *colors;
    s32 tex;
} Square;

extern Square D_00222B10;
extern vu0_q D_002301E0[];
extern u8 D_003AC8C0[];
extern vu0_q D_003AC880[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(s32, void *, s32);

static __inline__ u32 address(u32 base, u32 offset) {
    return base + offset;
}

/* The camera's axes made to a size, a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 size, f32 back) {
    vu0_q x = D_002301E0[0], y = D_002301E0[1], z = D_002301E0[2];
    s32 acc;

    y = vu0_scale_xyz(y, vu0_float_x(size));
    z = vu0_scale_xyz(z, vu0_float_x(size));
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_acc(x, -back, acc), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* Draws glows of one size that face the camera, each with its own colour. */
void func_L01_0059FCD8(s32 count, vu0_q *points, s32 *colors, f32 size, f32 back) {
    s32 last = -1;
    s32 i, j;

    func_0044D538(&D_00222B10, 0xB);
    func_0044D2B8(&D_00222B10, 0, 1, 1);
    func_00453718(D_00222B10.tex, (void *)address((u32)D_003AC8C0, 0x60), 0x20);
    for (i = 0; i < count; i++) {
        vu0_q m[4];
        s32 color = colors[i];

        if (color != last) {
            D_00222B10.colors[0] = color;
            D_00222B10.colors[1] = color;
            D_00222B10.colors[2] = color;
            D_00222B10.colors[3] = color;
            last = colors[i];
        }
        face(&points[i], m, size, back);
        for (j = 0; j < 4; j++) {
            put(D_00222B10.corners, j, D_003AC880[j], m);
        }
        func_0044DAB0(&D_00222B10, 1);
    }
}
