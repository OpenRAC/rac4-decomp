#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef int s128 __attribute__((mode(TI)));

s32 hero_turn_to_heading(void *, s32, f32, f32, f32);
extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;

/* Makes the camera's angle and axes the wanted heading and direction and turns the hero toward
   them, counting in 0x60C the frames with no angle left to turn. Does nothing for a local hero
   whose camera has type 0x21. */
void hero_turn_to_camera(u8 *hero) {
    f32 t;
    f32 angle_left;

    if (*(u8 *)(hero + 0x266D) == 0 || *(s16 *)(*(u8 **)(*(u8 **)(hero + 0x2EFC) + 0x50) + 0x86) != 0x21) {
        *(f32 *)(hero + 0x17A0) = *(f32 *)(hero + 0x2CE8);
        *(f32 *)(hero + 0x17A4) = *(f32 *)(hero + 0x5FC);
        *(s128 *)(hero + 0x1790) = *(s128 *)(hero + 0x2CF0);
        t = *(f32 *)(hero + 0x25C4);
        hero_turn_to_heading(hero, 0, hero_motion_rate_scale * 0.042f * t, hero_motion_rate_scale * 0.25f * t, seconds_per_frame * 19.198622f * t);
        angle_left = *(f32 *)(hero + 0x17A8);
        *(f32 *)(hero + 0x62C) = angle_left;
        *(f32 *)(hero + 0x5FC) = *(f32 *)(hero + 0x17A4);
        if (angle_left == 0.0f) {
            *(s32 *)(hero + 0x60C) = *(s32 *)(hero + 0x60C) + 1;
            return;
        }
        *(s32 *)(hero + 0x60C) = 0;
    }
}
