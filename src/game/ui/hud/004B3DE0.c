#include "common.h"
#include "names/game_data.h"

extern s32 func_0044B080(void *, f32);
extern s32 results_screen_state[];

/* Advances the results step once func_0044B080 reports success for the object at rate 0.05. */
void func_004B3DE0(void *object)
{
    if (func_0044B080(object, 0.05f)) {
        results_screen_state[0]++;
    }
}
