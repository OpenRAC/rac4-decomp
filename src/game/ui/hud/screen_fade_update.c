/* cflags: -fno-cse-skip-blocks */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

f32 screen_fade_amount __attribute__((weak)) = 0.0f;

/* Sets the screen fade amount for a frame of a sequence: 1 at and outside its ends, ramping to 0
   over fadeIn frames and back over the last fadeOut frames. */
void screen_fade_update(s32 frame, s32 count, s32 fadeIn, s32 fadeOut) {
    count--;
    if (frame <= 0 || frame >= count) {
        screen_fade_amount = 0.0f;
    } else if (frame <= fadeIn) {
        screen_fade_amount = (f32)frame / (f32)fadeIn;
    } else if (frame > count - fadeOut) {
        screen_fade_amount = (f32)(count - frame) / (f32)fadeOut;
    } else {
        screen_fade_amount = 1.0f;
    }
    screen_fade_amount = 1.0f - screen_fade_amount;
}
