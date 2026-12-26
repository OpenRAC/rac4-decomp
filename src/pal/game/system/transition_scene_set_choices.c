/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 transition_scene_choices[16];
extern u8 transition_scene_choice_used[16];
s32 transition_scene_choice_count = 0;
s32 transition_scene_excluded_choice = 0;

void transition_scene_set_choices(s32 count, s32 *items, s32 value) {
    int i;

    for (i = 0; i < 16; i++) {
        if (i < count) {
            transition_scene_choices[i] = items[i];
        } else {
            transition_scene_choices[i] = -1;
        }
        transition_scene_choice_used[i] = 0;
    }
    transition_scene_excluded_choice = value;
    transition_scene_choice_count = count;
}
