/* Not matching yet: BYTES 122/828 (tools/try_func.py func_L01_0044FF78 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 f0, f4, f8, fC, f10;
    u8 b14, b15, b16, b17;
} Shape;

static __inline__ vu0_q vu0_max_z(vu0_q v, f32 z) {
    vu0_q t = vu0_float_x(z);
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(t));
    return v;
}

s32 D_00221608 = 0;
f32 D_00221610 = 0.0f;
extern void func_L01_00450348(Shape *, void *, void *, f32);
extern void func_0046C978(void *, s32, vu0_q *);
extern void func_L01_004502B8(vu0_q *, vu0_q *, s32, s32, f32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);

/* Simulates one frame of the hanging rope of the object. */
void func_L01_0044FF78(u8 *moby) {
    Shape shape;
    vu0_q joint;
    u8 *vars;
    vu0_q *q, *q2, *w;
    vu0_q step;
    s32 i, j, k, m, a, n, b;

    vars = *(u8 **)(moby + 0xAC);
    func_L01_00450348(&shape, *(void **)(vars + 0x320), *(void **)(vars + 0x324), (f32)*(u16 *)(moby + 0x6A) / (f32)D_00221608);
    if (*(u16 *)(moby + 0x6A) < D_00221608) {
        shape.f8 = D_00221610;
    }
    {
    vu0_q grav = vu0_pack(vu0_xy_zero(), vu0_pair(vu0_word(shape.f4), 0));
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) & 0xFFFD;
    func_0046C978(moby, 0, &joint);
    ((vu0_q *)vars)[0] = joint;
    ((vu0_q *)vars)[24] = joint;
    step = vu0_resize_copy(*(vu0_q *)(moby + 0xC0), shape.f0);
    for (a = 1; a < shape.b15; a++) {
        ((vu0_q *)vars)[a] = vu0_add_xyz(((vu0_q *)vars)[a - 1], step);
        ((vu0_q *)vars)[a + 24] = ((vu0_q *)vars)[a];
    }
    for (j = shape.b15, q = (vu0_q *)vars + shape.b15, q2 = (vu0_q *)(vars + (shape.b15 * 16 + 0x180)); j < 20; j++, q++, q2++) {
        vu0_q p = *q;
        
        vu0_q d = vu0_sub_xyz(p, *q2);
        vu0_q r;
        d = vu0_scale_f(d, shape.f8);
        r = vu0_add_xyz(p, d);
        *q = r;
        *q = vu0_add_xyz(r, vu0_from_quad(grav));
        *q2 = p;
    }
    }
    for (k = 0; k < shape.b14; k++) {
        for (q = (vu0_q *)vars, i = 0; i < 19; q++, i = n) {
            m = 1;
            n = i + 1;
            if (shape.b17 != 0 && n < 20) {
                do {
                    f32 dist = (f32)m * shape.f0;
                    func_L01_004502B8(q, q + m, !(i < shape.b15), !(i + m < shape.b15), dist * dist);
                    m++;
                } while (shape.b17 >= m && i + m < 20);
            }
        }
    }
    for (b = shape.b15 - 2, q = (vu0_q *)vars; b < 20; b++, q++) {
        f32 h = func_00473FE8(((vu0_q *)vars)[b], 2, 0, 0.5f, 32.0f) + 0.1f;
        *(f32 *)(vars + 0x338) = h;
        *q = vu0_max_z(*q, h);
    }
}
