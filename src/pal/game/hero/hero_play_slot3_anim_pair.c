#include "common.h"
#include "names/pal/game.h"

// If both target objects are ready and `hero_select_slot3_anim_pair_pal` returns data, apply it to each object.
extern void moby_set_anim(void *, s32, s32, f32);
extern s32 hero_select_slot3_anim_pair_pal(void *, s32, void *, void *);
/* Plays the animation pair chosen by `hero_select_slot3_anim_pair_pal` on the two objects of weapon slot 3, when
   both exist and the first is in animation 1. */
void hero_play_slot3_anim_pair(void *hero) {
    void *first = *(void **)((u8 *)hero + 0x23E0);
    void *second = *(void **)((u8 *)hero + 0x23E4);
    s32 first_anim;
    s32 second_anim;
    if (first != 0 && second != 0 && *((u8 *)first + 0x54) == 1 &&
        hero_select_slot3_anim_pair_pal(hero, 0, &first_anim, &second_anim) != 0) {
        moby_set_anim(first, first_anim, 6, 0.0f);
        moby_set_anim(second, second_anim, 6, 0.0f);
    }
}
