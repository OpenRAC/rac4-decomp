#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void draw_billboard(const f32 *, s32, u32, s32, f32, f32, f32);
extern f32 math_sin(f32);
extern f32 angle_add(f32, f32);
extern u32 color_mix(u32, u32, f32);
extern f32 rand_range(f32, f32);

u32 energy_orb_pulse_first_color = 0;
u32 energy_orb_pulse_second_color = 0;
f32 energy_orb_pulse_phase = 0;
f32 energy_orb_pulse_min_rate = 0;
f32 energy_orb_pulse_max_rate = 0;

typedef struct {
    char f0[0x10];
    f32 f10[39];
    f32 *fAC;
} Type1;

/* Updates the animation phase and draws three effects at the object position. */
void energy_orb_draw_billboards(Type1 *object)
{
    f32 *angles = object->fAC;
    f32 phase = math_sin(energy_orb_pulse_phase);
    u32 color;
    f32 rate;
    f32 *position = object->f10;

    color = color_mix(energy_orb_pulse_first_color, energy_orb_pulse_second_color, phase * 0.5f + 0.5f);
    rate = rand_range(energy_orb_pulse_min_rate, energy_orb_pulse_max_rate);
    energy_orb_pulse_phase = angle_add(energy_orb_pulse_phase, rate * 0.017453292f * 0.016666668f);
    draw_billboard(position, 0x43, color, 1, 1.0f, -0.1f, angles[0]);
    draw_billboard(position, 0x31, 0x7FFFFFFF, 1, 0.3f, 0.0f, -angles[1]);
    draw_billboard(position, 0x4B, 0x7F7F7F10, 3, 0.75f, 0.025f, -angles[0]);
}
