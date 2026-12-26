#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct HealthHud {
    f32 vehicle_health;
    f32 shown_vehicle_health;
    char _p8[0x4];
    f32 health;
    f32 shown_health;
    char _p14[0xC];
    f32 f20;
    f32 f24;
    u8 in_vehicle;
    char _p29[0x3];
    f32 vehicle_blend;
    char _p30[0x8];
    s32 health_hold_timer;
    s32 vehicle_hold_timer;
    s32 f40;
    s32 animating;
    s32 f48;
    f32 f4C;
} HealthHud;

extern void timer_tick(s32 *timer);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void hud_health_draw_bars(void);
extern s32 gui_context_current(void);
extern s32 is_online_game;
extern HealthHud hud_health[];

/* Animates the shown health values toward the real ones, holding a dropping bar for 30 frames
   first, and records whether anything moved. */
void hud_health_animate(void)
{
    s32 changed = 0;
    HealthHud *hud = &hud_health[gui_context_current()];

    if (math_approach_fraction(&hud->vehicle_blend, hud->in_vehicle, 0.0f, 0.05f) != 0.0f) {
        changed = 1;
    }
    if (hud->shown_health != hud->health) {
        if (hud->in_vehicle != 0) {
            hud->shown_health = hud->health;
        } else if (hud->health_hold_timer != 0) {
            timer_tick(&hud->health_hold_timer);
        } else {
            math_approach_fraction(&hud->shown_health, hud->health, 0.1f, 0.3f);
        }
        changed = 1;
    } else {
        hud->health_hold_timer = 30;
    }
    if (hud->shown_vehicle_health != hud->vehicle_health) {
        if (hud->in_vehicle == 0) {
            hud->shown_vehicle_health = hud->vehicle_health;
        } else if (hud->vehicle_hold_timer != 0) {
            timer_tick(&hud->vehicle_hold_timer);
        } else {
            math_approach_fraction(&hud->shown_vehicle_health, hud->vehicle_health, 0.1f, 0.3f);
        }
        changed = 1;
    } else {
        hud->vehicle_hold_timer = 30;
    }
    if (is_online_game != 1 && hud->f24 != hud->f20) {
        hud->f24 = hud->f20;
    }
    hud_health_draw_bars();
    hud->animating = changed;
}
