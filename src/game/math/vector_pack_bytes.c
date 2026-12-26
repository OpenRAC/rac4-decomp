/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 vector_floats_to_bytes(vu0_q *);

/* Packs a vector into one word: x, y and z scaled to signed offsets around 127, with a shared
   scale byte taken from the largest absolute component. */
void vector_pack_bytes(vu0_q vector, s32 *out) {
    vu0_q buf;
    vu0_q t;
    f32 x, y, z, ax, ay, az, k, nf, largest_abs;
    vu0_q w, c;
    s32 m;
    s32 scale_byte;

    x = vec_x(vector);
    y = vec_y(vector);
    z = vec_z(vector);
    ax = fabs_asm(x);
    ay = fabs_asm(y);
    az = fabs_asm(z);
    if (ay < ax) {
        ay = ax;
    }
    largest_abs = (az < ay) ? ay : az;
    scale_byte = (s32)(largest_abs * 10000.0f / 63.0f);
    if (scale_byte >= 256) {
        scale_byte = 255;
    }
    if (scale_byte <= 0) {
        scale_byte = 1;
    }
    nf = scale_byte;
    w = vu0_w_float(nf);
    k = 1.0f / (nf * 0.0001f);
    t = vu0_scale_xyz(vector, vu0_float_x(k));
    buf = t;
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(t) : "j"(vu0_const_x(0x42FE0000)));
    buf = t;
    t = vu0_set_w(t, w);
    buf = t;
    *out = vector_floats_to_bytes(&buf);
}
