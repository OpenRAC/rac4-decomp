/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"
typedef long long s128;

extern f32 hero_motion_rate_scale[];
extern f32 seconds_per_frame[];

void hero_turn_to_heading(u8 *a0, s32 a1, f32 a2, f32 a3, f32 a4);

/* Makes the camera's angle and axes the wanted heading and direction and turns the hero toward
   them, counting in 0x60C the frames with no angle left to turn. Does nothing for a local hero
   whose camera has type 0x21. */
void hero_turn_to_camera(u8 *hero) {
    f32 temp_f0;
    f32 temp_f13;
    f32 temp_f1;

    if (((*(u8 *)((s8 *)(hero) + (0x266D))) == 0) || ((*(s16 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(hero) + (0x2EFC)))) + (0x50)))) + (0x86))) != 0x21)) {
        (*(f32 *)((s8 *)(hero) + (0x17A0))) = (f32) (*(f32 *)((s8 *)(hero) + (0x2CE8)));
        (*(f32 *)((s8 *)(hero) + (0x17A4))) = (f32) (*(f32 *)((s8 *)(hero) + (0x5FC)));
        (*(s128 *)((s8 *)(hero) + (0x1790))) = (s128) (*(s128 *)((s8 *)(hero) + (0x2CF0)));
        temp_f13 = hero_motion_rate_scale[0];
        temp_f0 = (*(f32 *)((s8 *)(hero) + (0x25C4)));
        hero_turn_to_heading(hero, 0, temp_f13 * 0.042f * temp_f0, temp_f13 * 0.25f * temp_f0, seconds_per_frame[0] * 19.198622f * temp_f0);
        temp_f1 = (*(f32 *)((s8 *)(hero) + (0x17A8)));
        (*(f32 *)((s8 *)(hero) + (0x62C))) = temp_f1;
        (*(f32 *)((s8 *)(hero) + (0x5FC))) = (f32) (*(f32 *)((s8 *)(hero) + (0x17A4)));
        if (temp_f1 == 0.0f) {
            (*(u32 *)((s8 *)(hero) + (0x60C))) = (*(u32 *)((s8 *)(hero) + (0x60C))) + 1U;
            return;
        }
        (*(s32 *)((s8 *)(hero) + (0x60C))) = 0;
    }
}
