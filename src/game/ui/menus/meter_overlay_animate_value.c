#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    int f0, f4;
    float current, target;
    char pad[0x18];
    int timer;
    unsigned char changed;
} MeterOverlayState;
extern MeterOverlayState meter_overlay_state[];
extern int timer_tick(int *);
extern f32 math_approach_fraction(f32 *, f32, f32, f32);
extern void meter_overlay_draw(void);
/* Moves the shown value toward the real one after a 30-frame delay and redraws the bar while
   they differ. */
void meter_overlay_animate_value(void)
{
    int changing = 0, redraw = 0;
    if (meter_overlay_state[0].target != meter_overlay_state[0].current) {
        if (meter_overlay_state[0].timer)
            timer_tick(&meter_overlay_state[0].timer);
        else
            math_approach_fraction(&meter_overlay_state[0].target, meter_overlay_state[0].current, 0.1f, 0.005f);
        redraw = 1;
        changing = 1;
    } else
        meter_overlay_state[0].timer = 30;
    if (redraw)
        meter_overlay_draw();
    meter_overlay_state[0].changed = changing;
}
