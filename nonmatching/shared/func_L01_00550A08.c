/* Not matching yet: BYTES 69/944 (23 words differ) (tools/try_func.py func_L01_00550A08 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q sphere;
    vu0_q position;
} Moby;

typedef struct {
    vu0_q point;
    vu0_q moby;
    vu0_q normal;
} Hit;

extern s32 D_00222B20[2];
extern s32 D_00222B50[2];
extern Hit D_00242360;
extern void func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_0044E100(void *, vu0_q *, vu0_q *, s32, s32, s32, s32, void *, s32, s32);
extern void func_0044E7C8(void *, void *, vu0_q, s32, s32, s32, s32, f32);
extern s32 func_00453568(u8 *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_0047E4C8(void *, vu0_q *, s32, s32);
extern void func_L01_00552758(void *, vu0_q, vu0_q, f32, s32, s32, s32, s32);

/* The dot product of two vectors. */
static __inline__ f32 dot3(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(saved[0]);
}

/* Multiplies a vector's w by a number. */
static __inline__ vu0_q scale_w(vu0_q v, vu0_q k) {
    __asm__("vmulx.w %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

static __inline__ void normalize2(vu0_q *unit) {
    vu0_q saved[2], sum, r;
    s32 bits, acc, q;
    sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *unit = saved[1] = r;
    }
}

static __inline__ vu0_q unit_of(vu0_q v) {
    normalize2(&v);
    return v;
}

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* Lets lightning jump from points of an object to the ground below it, at random times: a bolt and a flash where it
   strikes for each of three points. */
void func_L01_00550A08(void *unused, Moby *moby, u8 *timer, s32 color, s32 low, s32 high, s32 next, s32 sparks) {
    if (moby != 0) {
        if (sparks != 0) {
            func_0044E7C8(D_00222B20, moby, *(vu0_q *)D_00222B50, 0xFFFF, next, 2, 3, 1.0f);
        }
        if (func_00453568(timer)) {
            vu0_q points[3];
            vu0_q sphere;
            vu0_q up;
            vu0_q way;
            s32 i;
            s32 n;

            vu0_q lift = vu0_const_x(0x3DCCCCCD);

            *timer = func_00472590(low, high);
            sphere = moby->sphere;
            sphere = vu0_scale_xyz(sphere, vu0_lit_x(0.0009765625f));
            sphere = scale_w(sphere, vu0_lit_x(0.0009765625f));
            way = vu0_rotated_axis();
            for (n = 2; n != -1; n--) {
            }
            {
                vu0_q axis[1];

                axis[0] = way;
                up = way;
            }
            func_0047E4C8(moby, points, 3, -1);
            for (i = 0; i < 3; i++) {
                vu0_q from;
                vu0_q to;
                vu0_q normal;
                f32 length;

                way = points[i];
                way = vu0_sub_xyz(way, sphere);
                from = way;
                length = vec_w(sphere) * func_004725D8(1.0f, 2.0f);
                from = vu0_resize_copy(from, length);
                to = vu0_scale_xyz(up, vu0_float_x(dot3(from, up)));
                from = vu0_sub_xyz(from, to);
                to = vu0_scale(up, vu0_float_x(-vec_w(sphere) * 3.0f));
                from = vu0_add_xyz(from, vu0_add_xyz(moby->position, vu0_scale_xyz(up, lift)));
                to = vu0_add_xyz(to, moby->position);
                func_00441088(&from, &to, 0x82, moby, 0);
                from = D_00242360.point;
                normal = unit_of(D_00242360.normal);
                func_0044E100(D_00222B20, &points[i], &from, *timer - 2, 2, 1, color, moby, 0, next);
                func_L01_00552758(D_00222B20, from, normal, 1.0f, 0x7F808080, 0x808080, 1, 1);
            }
        }
    }
}
