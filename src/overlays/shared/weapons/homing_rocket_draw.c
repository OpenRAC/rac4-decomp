#include "common.h"
#include "names/levels.h"

void homing_rocket_draw_trail(s32);
void func_L00_005DE048(s32, s32, s32 *);
void flare_draw_flickering(s32 *, s32, s32);
void homing_rocket_draw_ground_beam(s32);

// Run `homing_rocket_draw_trail`, fetch a vector for the object (kind 0), update it with
// `flare_draw_flickering` (0x103080), then run `homing_rocket_draw_ground_beam`.
void homing_rocket_draw(s32 object) {
    s32 value;
    homing_rocket_draw_trail(object);
    func_L00_005DE048(object, 0, &value);
    flare_draw_flickering(&value, 0x103080, 0);
    homing_rocket_draw_ground_beam(object);
}
