#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 loading_screen[];
extern void loading_screen_moby_spin(void);
extern s32 timer_tick_pal(void *);
extern void screen_fade_set(f32);

/* Updates the loading screen's fade sequence: waits black, fades in over 25 frames, holds for
   250, then, once ready is set, fades out over 25 frames. Returns 1 when the fade out is done. */
s32 loading_screen_update(s32 ready) {
    s32 *screen;
    s32 result = 0;
    s32 one = 1;
    loading_screen_moby_spin();
    screen = loading_screen;
    switch (screen[0x14 / 4]) {
    case 0:
        if (timer_tick_pal(screen + 0x10 / 4) != 0) {
            screen[0x14 / 4] = one;
            screen[0x10 / 4] = 0x19;
        }
        screen_fade_set(1.0f);
        break;
    case 1:
        if (timer_tick_pal(screen + 0x10 / 4) != 0) {
            screen[0x14 / 4] = 2;
            screen[0x10 / 4] = 0xFA;
        }
        screen_fade_set((f32)screen[0x10 / 4] / 25.0f);
        break;
    case 2:
        if (timer_tick_pal(screen + 0x10 / 4) != 0) {
            screen[0x14 / 4] = 3;
            screen[0x10 / 4] = 0x19;
        }
        screen_fade_set(0.0f);
        break;
    case 3:
        if (ready != 0) {
            result = timer_tick_pal(screen + 0x10 / 4) ? one : 0;
        }
        screen_fade_set(1.0f - (f32)screen[0x10 / 4] / 25.0f);
        break;
    }
    return result;
}
