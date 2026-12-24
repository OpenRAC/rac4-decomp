/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad[0x20];
    s16 *arr[1];
} SkyHeader;

extern SkyHeader *D_00221CF0;
extern vu0_q D_00323280[4];

/* A row of three floats and a zero. */
static __inline__ vu0_q row(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    vu0_q xy = vu0_quad_floats(x, y);
    return vu0_join(xy, zw);
}

/* Builds a matrix from three angles. */
static __inline__ void euler(vu0_q *m, f32 *angles) {
    f32 pair[2];
    s32 vf15;
    f32 sa, ca, sb, cb, sc, cc;
    vu0_q q0, q1, q2;

    q0 = vu0_call_c60(angles[0], vf15);
    q1 = vu0_call_c60(angles[1], vf15);
    q2 = vu0_call_c60(angles[2], vf15);
    pair[1] = vec_x(__builtin_prot3w(q0));
    pair[0] = vec_x(q0);
    sa = pair[0];
    ca = pair[1];
    pair[0] = vec_x(q1);
    pair[1] = vec_x(__builtin_prot3w(q1));
    sb = pair[0];
    cb = pair[1];
    pair[0] = vec_x(q2);
    pair[1] = vec_x(__builtin_prot3w(q2));
    sc = pair[0];
    cc = pair[1];
    m[0] = row(cb * cc, cc * (sa * sb) + ca * sc, -(ca * sb) * cc + sa * sc);
    m[1] = row(-cb * sc, ca * cc - sa * sb * sc, cc * sa + ca * sb * sc);
    m[2] = row(sb, -cb * sa, ca * cb);
    vu0_store_unit(&m[3]);
}

/* Advances a sky shell's three rotation angles by its spin, steps times, and builds its matrix. */
void func_004DEBA0(s32 shell, s32 steps) {
    f32 angles[4];
    s32 i;
    s16 *header = D_00221CF0->arr[shell];
    for (i = 0; i < steps; i++) {
        header[2] += header[5];
        header[3] += header[6];
        header[4] += header[7];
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
