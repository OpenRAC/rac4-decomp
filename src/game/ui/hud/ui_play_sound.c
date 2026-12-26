#include "common.h"
#include "names/game.h"

extern void sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);

// Forward the index to the two helpers.
void ui_play_sound(s32 arg0) {
    sound_play_by_index(arg0, 0, 0);
    sound_update();
}
