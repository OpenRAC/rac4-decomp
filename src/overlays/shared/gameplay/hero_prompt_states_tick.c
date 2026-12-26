/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 active;
    s32 f4;
    s32 frames_left;
    s32 idle_frames;
    s32 f10[3];
} HeroPromptState;

extern HeroPromptState D_004C8A98[10];

/* Ticks ten records: counts idle frames up to 10 while the first word is 0, and clears that word
   when the countdown in the third word reaches 0. */
void hero_prompt_states_tick(void) {
    HeroPromptState *entry = D_004C8A98;
    s32 timer;
    HeroPromptState *end = D_004C8A98 + 10;

    do {
        if (entry->active == 0) {
            s32 v = entry->idle_frames + 1;
            entry->idle_frames = (v < 11) ? v : 10;
        } else {
            entry->idle_frames = 0;
        }
        timer = entry->frames_left;
        if (timer != 0) {
            timer--;
            entry->frames_left = timer;
            if (timer == 0) {
                entry->active = 0;
            }
        }
        entry++;
    } while ((s32)entry < (s32)end);
}
