#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 rand_below(s32 a0);
extern void transition_scene_clear_used(void);

extern s32 level_change_state_short[];
extern u8 transition_scene_choice_used_short[8];
extern s32 transition_scene_choices_short[];

s32 transition_scene_choice_count = 0;
s32 transition_scene_excluded_choice = 0;

/* Pick an unused random index from `transition_scene_choices_short`, resetting the used flags when all are taken. */
s32 transition_scene_pick_random(void) {
    s32 i;
    s32 prev;
    s32 idx;

    for (i = 0; i < transition_scene_choice_count; i++) {
        if (i != transition_scene_excluded_choice && transition_scene_choice_used_short[i] == 0) {
            break;
        }
    }

    if (i == transition_scene_choice_count) {
        transition_scene_clear_used();
    }

    prev = level_change_state_short[5];
    do {
        idx = rand_below(transition_scene_choice_count);
    } while (idx == prev || transition_scene_choice_used_short[idx] != 0);

    transition_scene_choice_used_short[idx] = 1;
    return transition_scene_choices_short[idx];
}
