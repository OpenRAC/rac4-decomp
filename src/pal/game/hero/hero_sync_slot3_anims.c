/* PAL version of func_00522D00: frame counts for 50 Hz. */
#include "common.h"
#include "names/pal/game.h"

s32 hero_select_slot3_anim_pair(s32, s32, s32 *, s32 *);
void moby_set_anim_ntsc(u8 *, s32, f32, s32);

/* When the value at 0x2404 is 2, plays on the two slot 3 objects the animations that match the
   hero's animation, or returns them to animation 1. */
void hero_sync_slot3_anims(u8 *hero, s32 anim_id, s32 frame, f32 blend_time) {
    u8 *first;
    u8 *second;
    s32 first_anim;
    s32 second_anim;

    if (*(s32 *)(hero + 0x2404) == 2) {
        first = *(u8 **)(hero + 0x23E0);
        second = *(u8 **)(hero + 0x23E4);
        if (first != NULL && second != NULL) {
            if (hero_select_slot3_anim_pair((s32)hero, anim_id, &first_anim, &second_anim) != 0 && anim_id != 0) {
                if (first[0x54] != first_anim) {
                    s32 i21 = (s32)blend_time;
                    f32 f20 = (f32)frame;
                    moby_set_anim_ntsc(first, first_anim, f20, i21);
                    moby_set_anim_ntsc(second, second_anim, f20, i21);
                }
                return;
            }
            {
                s64 idle = 1;

                if (first[0x54] != 1) moby_set_anim_ntsc(first, idle, 0.0f, 6);
                if (second[0x54] != idle) moby_set_anim_ntsc(second, idle, 0.0f, 6);
            }
        }
    }
}
