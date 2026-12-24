/* Not matching yet: SIZE ours 572 / disc 568 (tools/try_func.py func_004DEBA0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 -fno-gcse */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x20];
    s16 *arr[1];
} SkyHeader;

extern SkyHeader *D_00221CF0;
extern vu0_q D_00323280[4];

static __inline__ vu0_q row(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    vu0_q xy = vu0_quad_floats(x, y);
    return vu0_join(xy, zw);
}

static __inline__ void euler(vu0_q *m, f32 *angles) {
    f32 sc_[2];
    s32 vf15;
    f32 sa, ca, sb, cb, sc, cc;
    vu0_q q0, q1, q2;

    __asm__("sqc2 $vf0, %0" : "=m"(*(vu0_f4 *)&m[3]));
    q0 = vu0_call_c60(angles[0], vf15);
    q1 = vu0_call_c60(angles[1], vf15);
    q2 = vu0_call_c60(angles[2], vf15);
    sc_[1] = vec_x(__builtin_prot3w(q0));
    sc_[0] = vec_x(q0);
    sa = sc_[0];
    ca = sc_[1];
    sc_[0] = vec_x(q1);
    sc_[1] = vec_x(__builtin_prot3w(q1));
    sb = sc_[0];
    cb = sc_[1];
    sc_[0] = vec_x(q2);
    sc_[1] = vec_x(__builtin_prot3w(q2));
    sc = sc_[0];
    cc = sc_[1];
    m[0] = row(cb * cc, cc * (sa * sb) + ca * sc, -(ca * sb) * cc + sa * sc);
    m[1] = row(-cb * sc, ca * cc - sa * sb * sc, cc * sa + ca * sb * sc);
    m[2] = row(sb, -cb * sa, ca * cb);
}

/* Advances a sky shell's three rotation angles by its spin, steps times, and builds its matrix. */
void func_004DEBA0(s32 shell, s32 steps) {
    f32 angles[4];
    s16 *header = D_00221CF0->arr[shell];
    if (steps > 0) {
        s32 spin_x = (u16)header[5], spin_y = (u16)header[6], spin_z = (u16)header[7];
        s32 next_x, next_y, next_z;
        s32 angle_x = (u16)header[2], angle_y = (u16)header[3], angle_z = (u16)header[4];
        do {
            next_x = angle_x + spin_x;
            next_y = angle_y + spin_y;
            next_z = angle_z + spin_z;
            angle_x = next_x;
            angle_y = next_y;
            angle_z = next_z;
        } while (--steps);
        header[4] = next_z;
        header[3] = next_y;
        header[2] = next_x;
    }
    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = 0.0f;
    angles[3] = 0.0f;
    if (header[2] != 0) angles[0] = header[2] * 9.58738019107841e-05f;
    if (header[3] != 0) angles[1] = header[3] * 9.58738019107841e-05f;
    if (header[4] != 0) angles[2] = header[4] * 9.58738019107841e-05f;
    euler(D_00323280, angles);
}
