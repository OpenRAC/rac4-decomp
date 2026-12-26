#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void transition_sounds_stop_all();
extern s32 timer_tick(void *);
extern u8 loading_text_screen_short[];

// Run `transition_sounds_stop_all` once and set the flag at +0x50, then return whether the masked result is nonzero.
s32 level_change_scene_only_update(s32 arg0) {
    u8 *p = loading_text_screen_short;
    if (p[0x50] == 0) {
        transition_sounds_stop_all();
        p[0x50] = 1;
    }
    return (timer_tick(p + 0x4C) & arg0) != 0;
}
