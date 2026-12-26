#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void homing_rocket_get_tail_position_level(void *, void *);
extern s32 func_L00_005F47F8(s32);
extern void flare_draw_flickering(void *, s32, s32);
extern void draw_lightning_bolt(u128, void *, s32, s32, f32, f32);
extern u8 rocket_trail_points[];

// Unless the object is missing, in state 0xFE or 0xFD, or has no +0xAC block:
// fetch a scratch vector, choose a value (0x103080, or func_L00_005F47F8(0)
// when the +0x4D byte is 2) and pass them with the `rocket_trail_points` entry for the
// +0x6C index to `draw_lightning_bolt`.
void homing_rocket_draw_tail_effects(u8 *object) {
    u128 scratch;
    u8 *state;
    s32 value;
    if (object == 0) return;
    if (object[0x20] == 0xFE) return;
    if (object[0x20] == 0xFD) return;
    state = *(u8 **)(object + 0xAC);
    if (state == 0) return;
    homing_rocket_get_tail_position_level(object, &scratch);
    value = 0x103080;
    if (state[0x4D] == 2) value = func_L00_005F47F8(0);
    flare_draw_flickering(&scratch, value, 0);
    draw_lightning_bolt(scratch, rocket_trail_points + (*(s32 *)(state + 0x6C) << 6), value, 4, 0.0f, 0.25f);
}
