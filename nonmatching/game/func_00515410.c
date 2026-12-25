/* Not matching yet: SIZE ours 772 / disc 768 (tools/try_func.py func_00515410 --diff). Not part of the build. */
/* cflags: -fno-opt-stack -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q center;
    u8 *spline;
    s32 kind;
    s32 off;
    s32 pad;
} Rail;

extern Rail *D_00221354;
extern s32 D_00221358;
extern s32 func_00495FB8(u8 *, vu0_q *, vu0_q *, s32 *, f32 *, s32, f32, f32, f32);
extern s32 func_00441088(void *, void *, s32, s32, s32);

static __inline__ f32 length3(vu0_q d) {
    vu0_q ones = vu0_ones();
    vu0_q saved[2];
    d = vu0_square(d);
    __asm__("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(d) : "j"(ones));
    __asm__("vsqrt Q, %0x" : : "j"(d));
    saved[0] = d;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(d));
    saved[1] = d;
    return vu0_read_x(saved[1]);
}

static __inline__ f32 length2(vu0_q d) {
    vu0_q saved[2];
    d = vu0_square(d);
    d = vu0_sum_xy(d);
    __asm__("vsqrt Q, %0x" : : "j"(d));
    saved[0] = d;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(d));
    saved[1] = d;
    return vu0_read_x(saved[1]);
}

static __inline__ s32 outside(Rail *r, vu0_q from) {
    return ((f32 *)r)[3] < length3(vu0_sub_xyz(r->center, from));
}

/* Finds the rail point nearest `from` and returns 1 with the rail, point, segment, parameter and kind. */
s32 func_00515410(u8 *hero, vu0_q from, s32 *out_spline, vu0_q *out_point, s32 *out_segment, f32 *out_t, s32 *out_kind, s32 ignored, s32 required, s32 no_probe) {
    vu0_q k;
    s32 segment;
    f32 t;
    vu0_q top, bottom;
    s32 i;
    for (i = 0; i < D_00221358; i++) {
        f32 horizontal;
        f32 vertical;
        s32 solid;
        if (D_00221354[i].off) continue;
        if (ignored && (s32)D_00221354[i].spline == ignored) continue;
        if (required && (s32)D_00221354[i].spline != required) continue;
        if (*(s32 *)D_00221354[i].spline == 0) continue;
        {
            u8 far;
            f32 d = length3(vu0_sub_xyz(D_00221354[i].center, from));
            far = 1;
            if (!(((f32 *)&D_00221354[i])[3] < d)) far = 0;
            if (far) continue;
        }
        if (!func_00495FB8(D_00221354[i].spline, &from, out_point, &segment, &t, D_00221354[i].kind, 12.0f, 10.0f, 0.0f)) continue;
        horizontal = 0.9f;
        vertical = 1.5f;
        if (*(u32 *)(hero + 0x25D4) < 2) horizontal = 0.3f;
        if (*(s16 *)(hero + 0x400) != 0) {
            horizontal += 0.5f;
            vertical = 10.0f;
        }
        solid = 1;
        if (!no_probe) {
            top = *out_point;
            bottom = *out_point;
            k = vu0_const_x(0x3E800000);
            top = vu0_add_z(top, k);
            k = vu0_const_x(0x3F800000);
            bottom = vu0_sub_z(bottom, k);
            if (func_00441088(&top, &bottom, 2, 0, 0) == 0) solid = 0;
        }
        {
            f32 distance, dz;
            k = vu0_sub_xyz(from, *out_point);
            distance = length2(k);
            dz = fabs_asm(((f32 *)&from)[2] - ((f32 *)out_point)[2]);
            if (distance < horizontal && dz < vertical && solid) {
            *out_spline = (s32)D_00221354[i].spline;
            *out_segment = segment;
            *out_t = t;
            *out_kind = D_00221354[i].kind;
            return 1;
            }
        }
    }
    return 0;
}
