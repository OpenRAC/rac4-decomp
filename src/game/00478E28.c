/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

extern s32 func_004538B8(vu0_q *);

/* Packs a vector into four bytes: x, y and z offset by 127 and a shared scale byte. */
void func_00478E28(vu0_q v, s32 *out) {
    vu0_q buf;
    vu0_q t;
    f32 x, y, z, ax, ay, az, k, nf, largest;
    vu0_q w, c;
    s32 m;
    s32 n;

    x = vec_x(v);
    y = vec_y(v);
    z = vec_z(v);
    ax = fabs_asm(x);
    ay = fabs_asm(y);
    az = fabs_asm(z);
    if (ay < ax) {
        ay = ax;
    }
    largest = (az < ay) ? ay : az;
    n = (s32)(largest * 10000.0f / 63.0f);
    if (n >= 256) {
        n = 255;
    }
    if (n <= 0) {
        n = 1;
    }
    nf = n;
    w = vu0_w_float(nf);
    k = 1.0f / (nf * 0.0001f);
    t = vu0_scale_xyz(v, vu0_float_x(k));
    buf = t;
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(t) : "j"(vu0_const_x(0x42FE0000)));
    buf = t;
    t = vu0_set_w(t, w);
    buf = t;
    *out = func_004538B8(&buf);
}
