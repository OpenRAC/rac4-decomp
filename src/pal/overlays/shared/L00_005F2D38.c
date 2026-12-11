/* cflags: @divpad -G16 -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef union Vec4 {
    vu0_q q;
    f32 f[4];
} Vec4;

extern u8 *D_00222730__pal;
extern vu0_q D_002226F0__pal;
extern vu0_q D_00222720;
extern s32 D_0021EA34;
extern s32 D_00266580[];

// Looks up the height at pos in the 256x256 byte height map (origin D_002226F0__pal, cell size D_00222720); 1023 off the map or on an empty cell.
f32 func_L00_005F2D38(vu0_q pos)
{
    u8 *map = D_00222730__pal;
    vu0_q origin;
    vu0_q scale;
    Vec4 d;
    f32 x;
    f32 y;
    u8 h;

    if (map == 0) {
        return 0.0f;
    }
    origin = D_002226F0__pal;
    scale = D_00222720;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(d.q) : "0"(pos), "j"(origin));
    d.f[0] /= vec_x(scale);
    d.f[1] /= vec_y(scale);
    if (d.f[0] < 0.0f || 256.0f < d.f[0] || d.f[1] < 0.0f || 256.0f < d.f[1] || D_0021EA34 != D_00266580[0]) {
        return 1023.0f;
    }
    h = map[((s32)d.f[1] << 8) + (s32)d.f[0]];
    if (h == 0xFF) {
        return 1023.0f;
    }
    return h * vec_z(scale) + vec_z(origin);
}
