#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 scene_fade_in_advance(void *, f32);
extern s32 results_screen_state[];

/* Advances the results step once `scene_fade_in_advance` reports success for the object at rate 0.05. */
void results_screen_wait_fade_in(void *object)
{
    if (scene_fade_in_advance(object, 0.05f)) {
        results_screen_state[0]++;
    }
}
