/* Not matching yet: BYTES 111/1552 (44 words differ) (tools/try_func.py func_0042ACC8 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct { vu0_q a, b; } Shape;
typedef struct { f32 x, y; } __attribute__((aligned(16))) Pair;
typedef struct { u8 pad[0x5E]; u16 f5E; } Rec;
typedef struct { vu0_q pos; u8 pad10[0x460]; } Cam;
extern u8 D_002212B0[8];
extern u8 D_00270918[];
extern Cam D_00229C80[];
extern s32 D_0021DD9C;
f32 D_0021E838 = 0;
s32 D_0021E844 = 0;
s32 D_0021E840 = 0;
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

static __inline__ vu0_q LerpXyz(vu0_q a, vu0_q b, f32 t) {
    vu0_q w;
    s32 d;

    w = vu0_from_float(t);
    __asm__("vaddax.xyz ACC, %1, $vf0x" : "=r"(d) : "j"(a));
    __asm__("vmsubax.xyz ACC, %1, %2x" : "=r"(d) : "j"(a), "j"(w), "0"(d));
    __asm__("vmove.w %0, $vf0" : "=j"(b) : "0"(b));
    __asm__("vmaddx.xyz %0, %1, %2x" : "=j"(a) : "j"(b), "j"(w), "r"(d));
    return a;
}

static __inline__ vu0_q SetW1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "=j"(v) : "0"(v));
    return v;
}

/* Spawns flames on a dying moby, on its collision shapes or surface points. */
void func_0042ACC8(u8 *obj) {
    vu0_q points[16];
    Pair cs;
    vu0_q a[1];
    vu0_q off[1];
    Rec *r;
    s32 shape_count;
    s32 point_count;
    s32 n;
    s32 k;
    s32 j;
    u8 *g;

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
            g = D_00270918;
            if (w == 0.0f) {
                u8 *particle;

                a[0] = q;
                __asm__("vmove.w %0, $vf0" : "=j"(a[0]) : "0"(a[0]));
                func_00472798(off, 0.0f, w);
                a[0] = vu0_add_xyz(a[0], off[0]);
                n = func_00472630(2.0f, 5.0f);
                size = func_004725D8(0.7f, 1.0f) * w;
                func_004945C0(a, D_002212B0, func_00472590(10, 15), 0x407FFF, n, 0x7F, 0x7F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                particle = func_004945C0(a, D_002212B0, func_00472590(10, 15), 0x20FF, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + 0x198);
                }
            } else {
                u8 *particle;
                vu0_q c, p1;
                vu0_q t;
                s32 d;

                q = SetW1(q);
                p1 = shape->b;
                c = LerpXyz(q, p1, func_004725D8(0.0f, 1.0f));
                c = vu0_add_xyz(func_00477B90(w * 0.4f), c);
                n = func_00472630(2.0f, 5.0f);
                size = func_004725D8(0.7f, 1.0f) * w;
                particle = func_004945C0(&c, D_002212B0, func_00472590(10, 15), 0, n, 0x4F, 0x4F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + D_0021E844 * 4);
                    particle[3] = 0x44;
                }
                particle = func_004945C0(&c, D_002212B0, func_00472590(10, 15), D_0021E840, n, 0x20, 0x10, size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + 0xD4);
                }
            }
        }
        return;
    }
    {
        f32 ang;
        s32 i;

        for (i = 15; i != -1; i--) {
        }
        point_count = func_00474EC8(obj, 0x10, points, r->f5E, D_0021E838);
        ang = func_004539F0(vec_x(D_00229C80[D_0021DD9C].pos) - vec_x(*(vu0_q *)(obj + 0x10)),
                            vec_y(D_00229C80[D_0021DD9C].pos) - vec_y(*(vu0_q *)(obj + 0x10)));
        for (j = 0; j < point_count; j++) {
            f32 size;
            f32 dir;
            u8 *particle;
            vu0_q t;

            n = func_00472630(2.0f, 5.0f);
            size = func_004725D8(0.6f, 1.0f) * 0.1f;
            func_004725D8(9.0f, 12.0f);
            dir = func_00453B10(ang, func_00472630(0.0f, 1.3962634f));
            __asm__("qmtc2.ni %1, $vf15\n\tvcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(t) : "r"(dir) : "vf15");
            cs.x = vec_x(t);
            cs.y = vec_x(__builtin_prot3w(t));
            func_004725D8(0.0f, 12.0f);
            func_004945C0(&points[j], D_002212B0, func_00472590(30, 50), 0x407FFF, n, 0x7F, 0x7F, size * 210000.0f, 0.01f * 210000.0f, 0.00083333335f, 1);
            g = D_00270918;
            n *= -2;
            particle = func_004945C0(&points[j], D_002212B0, func_00472590(30, 50), 0x20FF, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.00083333335f, 0);
            if (particle != 0) {
                particle[2] = **(u8 **)(g + 0xD4);
            }
        }
    }
}
