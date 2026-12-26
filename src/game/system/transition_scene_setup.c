/* cflags: -O2 -G8 -Wa,-G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 transition_scene_load(s32, s32);
s32 snd_banks_load(s32, s32);
s32 transition_scene_start(s32);
s32 scene_for_each_moby(void *);
void transition_scene_moby_init_flags(void);
extern s8 transition_scene_finished_flags[2];

/* Sets up a transition: loads the scene chunk, starts scene 0, installs a callback and loads 7
   banks. Returns 1. */
s32 transition_scene_setup(void) {
    transition_scene_finished_flags[0] = 0;
    transition_scene_finished_flags[1] = 0;
    transition_scene_load(1, 0);
    transition_scene_start(0);
    scene_for_each_moby(transition_scene_moby_init_flags);
    snd_banks_load(7, 0);
    return 1;
}
