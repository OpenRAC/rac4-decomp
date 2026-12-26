#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

u32 D_L01_00222794 = 0x6F107C10;
u32 D_L01_00222798 = 0x7F207C20;
f32 D_L01_0022279C = 0.0f;
f32 D_L01_002227A0 = 160.0f;
f32 D_L01_002227A4 = 200.0f;

extern f32 math_sin(f32 angle);
extern u32 color_mix_pal(u32 from, u32 to, f32 blend);
extern f32 rand_range_pal(f32 low, f32 high);
extern f32 angle_add_pal(f32 angle, f32 step);
extern void draw_billboard(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);

void energy_orb_draw_billboards(u8 *object) {
    const f32 *state = (const f32 *)((PalObject *)object)->data;
    f32 blend = math_sin(D_L01_0022279C) * 0.5f + 0.5f;
    u32 color = color_mix_pal(D_L01_00222794, D_L01_00222798, blend);
    f32 wobble = rand_range_pal(D_L01_002227A0, D_L01_002227A4);
    const f32 *position = (const f32 *)(object + 0x10);

    D_L01_0022279C = angle_add_pal(D_L01_0022279C, wobble * 0.017453292f * 0.020000001f);
    draw_billboard(position, 0x43, color, 1, 1.0f, -0.1f, state[0]);
    draw_billboard(position, 0x31, 0x7FFFFFFF, 1, 0.3f, 0.0f, -state[1]);
    draw_billboard(position, 0x4B, 0x7F7F7F10, 3, 0.75f, 0.025f, -state[0]);
}
