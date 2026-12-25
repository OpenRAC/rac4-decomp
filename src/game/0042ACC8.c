/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct { vu0_q a, b; } Shape;
typedef struct { u8 pad[0x5E]; u16 f5E; } Rec;
typedef struct { vu0_q pos; u8 pad10[0x460]; } Cam;
extern u8 D_002212B0[8];
extern u8 D_00270918[];
extern Cam D_00229C80[];
extern s32 D_0021DD9C;
f32 D_0021E838 = 2.0f;
s32 D_0021E844 = 0x62;
s32 D_0021E840 = 0x204080;
extern Rec *func_00476660(void *);
extern s32 func_0046C590(void *, void *);
extern vu0_q func_00477B90(f32);
extern f32 func_00472798(void *, f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_004945C0(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00474EC8(void *, s32, void *, s32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Spawns flames on a dying moby, on its collision shapes or surface points. */
void func_0042ACC8(u8 *obj) {
    vu0_q points[16];
    f32 pair[2];
    s32 vf15;
    vu0_q a[1];
    vu0_q off[1];
    Rec *r;
    s32 shape_count;
    s32 point_count;
    s32 n;
    s32 k;
    s32 j;
    u8 *textures;
    f32 ang;
    s32 i;
    u8 *table;
    vu0_q view, here;

    r = func_00476660(obj);
    if (r == 0) {
        return;
    }
    shape_count = func_0046C590(obj, 0);
    if (shape_count != 0) {
        Shape *shape = (Shape *)0x70000000;

        for (k = 0; k < shape_count; k++, shape++) {
            f32 size;
            f32 w;
            vu0_q q;

            q = shape->a;
            w = vec_w(q);
            textures = D_00270918;
            if (w == 0.0f) {
                u8 *particle;

                copy(&a[0], q);
                a[0] = vu0_set_w_one(a[0]);
                func_00472798(off, 0.0f, w);
                a[0] = vu0_add_xyz(a[0], off[0]);
                n = func_00472630(2.0f, 5.0f);
                size = func_004725D8(0.7f, 1.0f) * w;
                func_004945C0(a, D_002212B0, func_00472590(10, 15), 0x407FFF, n, 0x7F, 0x7F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                particle = func_004945C0(a, D_002212B0, func_00472590(10, 15), 0x20FF, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(textures + 0x198);
                }
            } else {
                u8 *particle;
                vu0_q c;
                vu0_q from = vu0_set_w_one(q);
                vu0_q to = shape->b;
                f32 t = func_004725D8(0.0f, 1.0f);

                c = vu0_lerp_xyz(from, vu0_set_w_one(to), vu0_float_x(t));
                add_to(&c, func_00477B90(w * 0.4f));
                n = func_00472630(2.0f, 5.0f);
                size = func_004725D8(0.7f, 1.0f) * w;
                particle = func_004945C0(&c, D_002212B0, func_00472590(10, 15), 0, n, 0x4F, 0x4F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                if (particle != 0) {
                    particle[2] = **(u8 **)(textures + D_0021E844 * 4);
                    particle[3] = 0x44;
                }
                particle = func_004945C0(&c, D_002212B0, func_00472590(10, 15), D_0021E840, n, 0x20, 0x10, size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(textures + 0xD4);
                }
            }
        }
        return;
    }
    for (i = 15; i != -1; i--) {
    }
    point_count = func_00474EC8(obj, 0x10, points, r->f5E, D_0021E838);
    here = *(vu0_q *)(obj + 0x10);
    view = D_00229C80[D_0021DD9C].pos;
    ang = func_004539F0(vec_x(view) - vec_x(here), vec_y(view) - vec_y(here));
    for (j = 0; j < point_count; j++) {
        f32 size;
        u8 *particle;

        n = func_00472630(2.0f, 5.0f);
        size = func_004725D8(0.6f, 1.0f) * 0.1f;
        func_004725D8(9.0f, 12.0f);
        vu0_sin_cos(func_00453B10(ang, func_00472630(0.0f, 1.3962634f)), pair, vf15);
        func_004725D8(0.0f, 12.0f);
        func_004945C0(&points[j], D_002212B0, func_00472590(30, 50), 0x407FFF, n, 0x7F, 0x7F, size * 210000.0f, 0.01f * 210000.0f, 0.00083333335f, 1);
        table = D_00270918;
        n *= -2;
        particle = func_004945C0(&points[j], D_002212B0, func_00472590(30, 50), 0x20FF, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.00083333335f, 0);
        if (particle != 0) {
            particle[2] = **(u8 **)(table + 0xD4);
        }
    }
}
