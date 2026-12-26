#include "common.h"
#include "names/pal/game.h"

extern s32 hero_anim_passed_frame(u8 *, f32);
extern void hero_play_footstep_sound(u8 *, u8, s32, s32, s32);

// Switch on the byte at +0x54 of the structure at +0x2EF0: each group tests
// `hero_anim_passed_frame` at two values and calls `hero_play_footstep_sound` for each that passes.
void hero_update_footsteps(u8 *p) {
    u8 id;

    if (*(s32 *)(p + 0x25D4) != 1) {
        return;
    }
    if (*(s32 *)(p + 0x25CC) == 2 && *(s32 *)(p + 0x370) < 12) {
        return;
    }
    id = p[0x43B];
    if (*(s32 *)(p + 0x25CC) == 2 && *(s32 *)(p + 0x370) == 18) {
        hero_play_footstep_sound(p, id, 0, 1, 30);
    }
    switch ((*(u8 **)(p + 0x2EF0))[0x54]) {
    case 5:
    case 6:
        if (hero_anim_passed_frame(p, 38.5f)) {
            hero_play_footstep_sound(p, id, 0, 1, 30);
        }
        if (hero_anim_passed_frame(p, 12.0f)) {
            hero_play_footstep_sound(p, id, 1, 1, 30);
        }
        break;
    case 7:
    case 86:
    case 92:
    case 94:
    case 96:
        if (hero_anim_passed_frame(p, 12.0f)) {
            hero_play_footstep_sound(p, id, 0, 1, 30);
        }
        if (hero_anim_passed_frame(p, 1.0f)) {
            hero_play_footstep_sound(p, id, 1, 1, 30);
        }
        break;
    case 8:
    case 91:
    case 93:
    case 95:
    case 97:
        if (hero_anim_passed_frame(p, 8.0f)) {
            hero_play_footstep_sound(p, id, 0, 1, 30);
        }
        if (hero_anim_passed_frame(p, 21.0f)) {
            hero_play_footstep_sound(p, id, 1, 1, 30);
        }
        break;
    }
}
