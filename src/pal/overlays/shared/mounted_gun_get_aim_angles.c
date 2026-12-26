#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef union {
    f32 f[4];
    Quadword q;
} Vector;
extern f32 angle_add_pal(f32 angle, f32 delta);

/* Writes the aim rotation for a moby to output: the current pvar angles plus their offsets in
   mode 2 state 5, otherwise the stored angles; factor is set to 0.5 in the two special cases. */
Vector *mounted_gun_get_aim_angles(Vector *output, const u8 *moby, f32 *factor)
{
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (moby[0x69] == 2 && moby[0x20] == 5) {
        Vector result;
        f32 pitch;
        f32 yaw;

        if (factor)
            *factor = 0.5f;
        pitch = angle_add_pal(*(f32 *)(vars + 0x174), *(f32 *)(vars + 0x194));
        yaw = angle_add_pal(*(f32 *)(vars + 0x178), *(f32 *)(vars + 0x198));
        result.f[1] = pitch;
        result.f[2] = yaw;
        result.f[0] = 0.0f;
        result.f[3] = 0.0f;
        output->q = result.q;
    } else if (moby[0x69] == 3 && moby[0x20] == 6) {
        if (factor)
            *factor = 0.5f;
        output->q = *(Quadword *)(vars + 0x170);
    } else {
        output->q = *(Quadword *)(vars + 0x170);
    }
    return output;
}
