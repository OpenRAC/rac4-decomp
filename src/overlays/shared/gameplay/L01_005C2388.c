/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 x0;
    s32 x4;
    s32 spin;
    f32 growth;
    f32 rise;
    s32 color;
} Data;

extern u8 *D_0029898C[];
extern u8 *func_00490968(s32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);

/* Spawns a puff jittered around the point, spinning either way. */
u8 *func_L01_005C2388(vu0_q *position, s32 spin_step, f32 jitter, f32 min_growth, f32 max_growth, f32 rise_speed, f32 size, s32 color) {
    u8 *particle = func_00490968(0xD);

    if (particle != 0) {
        Data *data;
        f32 x, y, z;

        *(vu0_q *)(particle + 0x10) = *position;
        particle[9] = 0x44;
        particle[3] = 0x48;
        *(f32 *)(particle + 0xC) = size;
        data = (Data *)(particle + 0x20);
        *(s32 *)(particle + 4) = color;
        particle[1] = 0;
        particle[8] = 0;
        particle[2] = *D_0029898C[0];
        x = rand_range_signed(0.0f, jitter);
        y = rand_range_signed(0.0f, jitter);
        z = rand_range_signed(0.0f, jitter);
        { vu0_q xy = vu0_quad_floats(x, y); *(vu0_q *)(particle + 0x10) = vu0_add_xyz(*(vu0_q *)(particle + 0x10), vu0_join(xy, vu0_z_and_zero(z))); }
        *(s16 *)(particle + 0xA) = 0xA;
        data->x4 = 0;
        if (rand_below(2)) {
            data->spin = spin_step;
        } else {
            data->spin = -spin_step;
        }
        data->color = color & 0xFFFFFF;
        data->growth = rand_range(min_growth, max_growth);
        data->rise = rise_speed;
    }
    return particle;
}
