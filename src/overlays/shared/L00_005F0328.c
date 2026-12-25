/* cflags: @divpad -G16 -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/level_00.h"

typedef union Vec4 {
    vu0_q q;
    f32 f[4];
} Vec4;

extern u8 *D_002223F0;
extern vu0_q D_002223B0;
extern vu0_q D_002223E0;
extern s32 D_0021E974;
extern s32 chunk_state[];

// Looks up the height at pos in the 256x256 byte height map (origin D_002223B0, cell size D_002223E0); 1023 off the map or on an empty cell.
f32 func_L00_005F0328(vu0_q pos)
{
    u8 *map = D_002223F0;
    vu0_q origin;
    vu0_q scale;
    Vec4 d;
    f32 x;
    f32 y;
    u8 h;

    if (map == 0) {
        return 0.0f;
    }
    origin = D_002223B0;
    scale = D_002223E0;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(d.q) : "0"(pos), "j"(origin));
    d.f[0] /= vec_x(scale);
    d.f[1] /= vec_y(scale);
    if (d.f[0] < 0.0f || 256.0f < d.f[0] || d.f[1] < 0.0f || 256.0f < d.f[1] || D_0021E974 != chunk_state[0]) {
        return 1023.0f;
    }
    h = map[((s32)d.f[1] << 8) + (s32)d.f[0]];
    if (h == 0xFF) {
        return 1023.0f;
    }
    return h * vec_z(scale) + vec_z(origin);
}
