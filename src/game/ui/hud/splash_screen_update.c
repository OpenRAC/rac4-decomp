/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 state, timer, f08, f0C, f10;
    f32 alpha;
} SplashScreen;

extern SplashScreen splash_screen[];
extern s32 splash_screen_fade_out_ticks[];
extern s32 timer_tick(s32 *);
extern void screen_fade_set(f32);

/* Steps a three stage screen: 90 frames with alpha falling from the timer, 90 frames at 0, then
   30 frames. Returns the given value when the last stage ends, else 0. */
s32 splash_screen_update(s32 next_value) {
    SplashScreen *screen = splash_screen;
    s32 result = 0;

    switch (screen->state) {
    case 0:
        if (timer_tick(&screen->timer)) {
            screen->state = 1;
            screen->timer = 90;
        } else {
            screen->alpha = (f32)screen->timer / 90.0f;
        }
        break;
    case 1:
        if (timer_tick(&screen->timer)) {
            screen->state = 2;
            screen->timer = 30;
        }
        screen->alpha = 0.0f;
        break;
    case 2:
        result = timer_tick(&screen->timer) != 0 ? next_value : 0;
        screen->alpha = 1.0f - (f32)splash_screen_fade_out_ticks[0] / 30.0f;
        break;
    }
    screen_fade_set(0.0f);
    return result;
}
