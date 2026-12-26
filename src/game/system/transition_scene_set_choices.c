#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 transition_scene_choices[16];
/* 16 bytes in retail; declared with 8 so its lui/addiu stay adjacent (docs/agents/levers.md). */
extern u8 transition_scene_choice_used[8];
s32 transition_scene_choice_count = 0;
s32 transition_scene_excluded_choice = 0;

/* Copies up to 16 values from src into `transition_scene_choices` (the rest -1), clears the 16 flags in
 * `transition_scene_choice_used`, and records the count and arg2. */
void transition_scene_set_choices(s32 count, s32 *src, s32 arg2)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        if (i < count) {
            transition_scene_choices[i] = src[i];
        } else {
            transition_scene_choices[i] = -1;
        }
        transition_scene_choice_used[i] = 0;
    }
    transition_scene_excluded_choice = arg2;
    transition_scene_choice_count = count;
}
