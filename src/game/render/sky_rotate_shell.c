/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad[0x20];
    s16 *arr[1];
} SkyHeader;

extern SkyHeader *sprite_state;
extern vu0_q sky_shell_matrix[4];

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
void sky_rotate_shell(s32 shell, s32 steps) {
    f32 angles[4];
    s32 i;
    s16 *shell_data = sprite_state->arr[shell];
    for (i = 0; i < steps; i++) {
        shell_data[2] += shell_data[5];
        shell_data[3] += shell_data[6];
        shell_data[4] += shell_data[7];
    }
    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = 0.0f;
    angles[3] = 0.0f;
    if (shell_data[2] != 0) angles[0] = shell_data[2] * 9.58738019107841e-05f;
    if (shell_data[3] != 0) angles[1] = shell_data[3] * 9.58738019107841e-05f;
    if (shell_data[4] != 0) angles[2] = shell_data[4] * 9.58738019107841e-05f;
    euler(sky_shell_matrix, angles);
}
