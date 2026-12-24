/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q quad;
    struct {
        f32 x, y, z, w;
    } f;
} Point;

typedef struct {
    Point center;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0xD4];
    u8 *texture;
} Textures;

extern s32 func_0046C590(void *, s32);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_L00_00617B48(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 D_00222B50;
extern Textures D_00298958;

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "=j"(v) : "0"(v));
    return v;
}

static __inline__ void set_w_one(vu0_q *v) {
    __asm__("vmove.w %0, $vf0" : "=j"(*v) : "0"(*v));
}

static __inline__ void move_xyz(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

static __inline__ void add_x(vu0_q *v, f32 d) {
    *v = vu0_add_x(*v, vu0_float_x(d));
}

static __inline__ void add_y(vu0_q *v, f32 d) {
    *v = vu0_add_y(*v, vu0_float_x(d));
}

static __inline__ void add_z(vu0_q *v, f32 d) {
    *v = vu0_add_z(*v, vu0_float_x(d));
}

/* Spawns two sparks at each of a moby's shape points, a small one and a glow six times its size; a shape with two ends has
 * them at a random place between the ends. Returns 0 when there are no shapes. */
s32 func_L01_0055AC68(void *moby, s32 color, s32 glow) {
    vu0_q position, second, point;
    s32 count = func_0046C590(moby, 0);
    Shape *shape;
    s32 i, spin, life;
    u8 *particle;

    if (count == 0) return 0;
    shape = (Shape *)0x70000000;
    for (i = 0; i < count; i++, shape++) {
        if (vec_w(shape->end) == 0.0f) {
            f32 size, glow_size;

            position = shape->center.quad;
            set_w_one(&position);
            func_00472798(&second, 0.0f, vu0_load_f(&shape->center.f.w));
            move_xyz(&position, second);
            spin = func_00472630(2.0f, 5.0f);
            size = func_004725D8(0.7f, 1.0f) * vu0_load_f(&shape->center.f.w);
            func_L00_00617B48(&position, &D_00222B50, func_00472590(10, 15), color, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.00083333335f, 1);
            spin = -(spin * 2);
            life = func_00472590(10, 15);
            glow_size = size * 6.0f;
            particle = func_L00_00617B48(&position, &D_00222B50, life, glow, spin, 0x30, 0x30, glow_size * 210000.0f, 4200.0f, -0.00083333335f, 0);
            if (particle != 0) particle[2] = *D_00298958.texture;
        } else {
            f32 size, reach, glow_size;

            vu0_q to = with_w_one(shape->end);
            vu0_q from = shape->center.quad;
            f32 t = func_004725D8(0.0f, 1.0f);

            point = vu0_lerp_xyz(with_w_one(from), to, vu0_float_x(t));
            reach = -vu0_load_f(&shape->center.f.w) * 0.4f;
            add_x(&point, func_004725D8(-reach, reach));
            add_y(&point, func_004725D8(-reach, reach));
            add_z(&point, func_004725D8(-reach, reach));
            spin = func_00472630(2.0f, 5.0f);
            size = func_004725D8(0.7f, 1.0f) * vu0_load_f(&shape->center.f.w);
            func_L00_00617B48(&point, &D_00222B50, func_00472590(10, 15), color, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.00083333335f, 1);
            spin = -(spin * 2);
            life = func_00472590(10, 15);
            glow_size = size * 6.0f;
            particle = func_L00_00617B48(&point, &D_00222B50, life, glow, spin, 0x30, 0x30, glow_size * 210000.0f, 4200.0f, -0.00083333335f, 0);
            if (particle != 0) particle[2] = *D_00298958.texture;
        }
    }
    return 1;
}
