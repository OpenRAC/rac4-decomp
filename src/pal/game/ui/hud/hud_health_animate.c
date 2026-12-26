#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 targetX;
    f32 x;
    u8 unknown8[4];
    f32 targetY;
    f32 y;
    u8 unknown14[0xC];
    f32 target20;
    f32 current24;
    u8 visible;
    u8 unknown29[3];
    f32 alpha;
    u8 unknown30[8];
    s32 yTimer;
    s32 xTimer;
    u8 unknown40[4];
    s32 changed;
    u8 tail[8];
} State;

extern State hud_health[];
extern s32 is_online_game;
extern s32 gui_context_current_pal(void);
extern f32 math_approach_fraction_pal(f32 *, f32, f32, f32);
extern s32 timer_tick_pal(s32 *);
extern void hud_health_draw_bars(void);

/* Animates the shown health values toward the real ones, holding a dropping bar for 30 frames
   first, and records whether anything moved. */
void hud_health_animate(void)
{
    s32 changed = 0;
    State *state = &hud_health[gui_context_current_pal()];

    if (math_approach_fraction_pal(&state->alpha, (f32)state->visible, 0.0f, 0.05f) != 0.0f) {
        changed = 1;
    }
    if (state->y != state->targetY) {
        if (state->visible) {
            state->y = state->targetY;
        } else if (state->yTimer) {
            timer_tick_pal(&state->yTimer);
        } else {
            math_approach_fraction_pal(&state->y, state->targetY, 0.1f, 0.3f);
        }
        changed = 1;
    } else {
        state->yTimer = 30;
    }
    if (state->x != state->targetX) {
        if (!state->visible) {
            state->x = state->targetX;
        } else if (state->xTimer) {
            timer_tick_pal(&state->xTimer);
        } else {
            math_approach_fraction_pal(&state->x, state->targetX, 0.1f, 0.3f);
        }
        changed = 1;
    } else {
        state->xTimer = 30;
    }
    if (is_online_game != 1 && state->current24 != state->target20) {
        state->current24 = state->target20;
    }
    hud_health_draw_bars();
    state->changed = changed;
}
