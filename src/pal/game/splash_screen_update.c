/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 state;
    s32 timer;
    s32 pad8[3];
    f32 fade;
} Fade;

extern s32 timer_tick_pal(s32 *);
extern void screen_fade_set(f32);

extern Fade splash_screen;
extern s32 splash_screen_fade_out_ticks[];

s32 splash_screen_update(s32 arg0) {
    s32 ret = 0;

    switch (splash_screen.state) {
    case 0:
        if (timer_tick_pal(&splash_screen.timer)) {
            splash_screen.state = 1;
            splash_screen.timer = 75;
        } else {
            splash_screen.fade = (f32)splash_screen.timer / 75.0f;
        }
        break;
    case 1:
        if (timer_tick_pal(&splash_screen.timer)) {
            splash_screen.state = 2;
            splash_screen.timer = 25;
        }
        splash_screen.fade = 0.0f;
        break;
    case 2:
        ret = 0;
        if (timer_tick_pal(&splash_screen.timer)) {
            ret = arg0;
        }
        splash_screen.fade = 1.0f - (f32)splash_screen_fade_out_ticks[0] / 25.0f;
        break;
    }
    screen_fade_set(0.0f);
    return ret;
}
