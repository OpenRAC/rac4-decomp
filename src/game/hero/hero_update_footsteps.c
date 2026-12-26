#include "common.h"
#include "names/game.h"

extern void hero_play_footstep_sound(void *, unsigned char, int, int, int);
extern s32 hero_anim_passed_frame(void *arg0, f32 fparg0);

/* In hero mode 1, plays footstep sounds when the animation passes the step frames of the current
   sequence. */
void hero_update_footsteps(void *hero_ptr) {
    unsigned char *hero = hero_ptr;
    unsigned char surface;

    if (*(s32 *)(hero + 0x25D4) != 1) {
        return;
    }
    if (*(s32 *)(hero + 0x25CC) == 2 && *(s32 *)(hero + 0x370) < 15) {
        return;
    }
    surface = hero[0x43B];
    if (*(s32 *)(hero + 0x25CC) == 2 && *(s32 *)(hero + 0x370) == 0x16) {
        hero_play_footstep_sound(hero, surface, 0, 1, 0x1E);
    }
    switch ((*(unsigned char **)(hero + 0x2EF0))[0x54]) {
    case 5:
    case 6:
        if (hero_anim_passed_frame(hero, 38.5f)) {
            hero_play_footstep_sound(hero, surface, 0, 1, 0x1E);
        }
        if (hero_anim_passed_frame(hero, 12.0f)) {
            hero_play_footstep_sound(hero, surface, 1, 1, 0x1E);
        }
        break;
    case 7:
    case 86:
    case 92:
    case 94:
    case 96:
        if (hero_anim_passed_frame(hero, 12.0f)) {
            hero_play_footstep_sound(hero, surface, 0, 1, 0x1E);
        }
        if (hero_anim_passed_frame(hero, 1.0f)) {
            hero_play_footstep_sound(hero, surface, 1, 1, 0x1E);
        }
        break;
    case 8:
    case 91:
    case 93:
    case 95:
    case 97:
        if (hero_anim_passed_frame(hero, 8.0f)) {
            hero_play_footstep_sound(hero, surface, 0, 1, 0x1E);
        }
        if (hero_anim_passed_frame(hero, 21.0f)) {
            hero_play_footstep_sound(hero, surface, 1, 1, 0x1E);
        }
        break;
    }
}
