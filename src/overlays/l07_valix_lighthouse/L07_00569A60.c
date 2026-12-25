/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern u8 *func_00490968(s32);
extern s32 func_001633D0(void);
extern f32 rand_range(f32, f32);
extern s32 func_L00_005C07A8(s32, s32, f32);
extern u8 *D_00295470[];

typedef struct {
    s32 *col;
    s16 *size;
    s16 *life;
    s32 pad0C;
    s32 w10;
    f32 f14;
} Spec;

/* Spawns a particle at a random point along the direction, with colour and size lerped by the same fraction. */
u8 *func_L07_00569A60(vu0_q *position, vu0_q *direction, Spec *spec, s32 blend_flag, s32 user_value) {
    u8 *particle = func_00490968(0x56);
    u8 *motion;
    f32 fraction;
    f32 mix;

    if (particle != 0) {
        particle[9] = 0xA0;
        particle[3] = blend_flag != 0 ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = *D_00295470[0];
        particle[8] = func_001633D0();
        fraction = rand_range(0.0f, 1.0f);
        mix = fraction / (f32)(spec->life[1] - spec->life[0]);
        *(s32 *)(particle + 4) = func_L00_005C07A8(spec->col[0], spec->col[1], mix);
        *(f32 *)(particle + 0xC) = ((f32)spec->size[0] + mix * (f32)(spec->size[1] - spec->size[0])) * 1000.0f;
        *(vu0_q *)(particle + 0x10) = vu0_add_xyz(*position, vu0_scale_xyz(*direction, vu0_float_x(fraction)));
        *(s16 *)(particle + 0xA) = spec->w10 - (fraction > 0.5f);
        motion = particle + 0x20;
        *(vu0_q *)motion = vu0_scale_xyz(*direction, vu0_float_x(fraction * spec->f14));
        *(s32 *)(motion + 0x18) = user_value;
        *(Spec **)(motion + 0x10) = spec;
        *(s16 *)(motion + 0x14) = 0;
    }
    return particle;
}
