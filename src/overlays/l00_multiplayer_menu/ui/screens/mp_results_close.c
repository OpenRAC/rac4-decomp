/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_0071BE80(s32);
s32 music_play_random_in_range(s32, s32, s32);
s32 mp_screen_close_widgets();

/* Closes the results screen: runs the base menu close and resets the shared display effect. */
void mp_results_close(s32 menu) {
    mp_screen_close_widgets();
    func_0071BE80(menu);
    music_play_random_in_range(0, 0, 0x400);
}
