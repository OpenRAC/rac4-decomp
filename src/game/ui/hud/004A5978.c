#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    f32 vehicle_health;
    f32 f4;
    char _p8[0x4];
    f32 health;
    f32 f10;
    char _p14[0xC];
    f32 f20;
    f32 f24;
    u8 in_vehicle;
    char _p29[0x3];
    f32 f2C;
    char _p30[0x8];
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
} Type1;

extern void timer_tick(s32 *timer);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_004A5B18(void);
extern s32 gui_context_current(void);
extern s32 is_online_game;
extern Type1 hud_health[];

/* Animates the shown health values toward the real ones, holding a dropping bar for 30 frames
   first, and records whether anything moved. */
void func_004A5978(void)
{
    s32 changed = 0;
    Type1 *hud = &hud_health[gui_context_current()];

    if (math_approach_fraction(&hud->f2C, hud->in_vehicle, 0.0f, 0.05f) != 0.0f) {
        changed = 1;
    }
    if (hud->f10 != hud->health) {
        if (hud->in_vehicle != 0) {
            hud->f10 = hud->health;
        } else if (hud->f38 != 0) {
            timer_tick(&hud->f38);
        } else {
            math_approach_fraction(&hud->f10, hud->health, 0.1f, 0.3f);
        }
        changed = 1;
    } else {
        hud->f38 = 30;
    }
    if (hud->f4 != hud->vehicle_health) {
        if (hud->in_vehicle == 0) {
            hud->f4 = hud->vehicle_health;
        } else if (hud->f3C != 0) {
            timer_tick(&hud->f3C);
        } else {
            math_approach_fraction(&hud->f4, hud->vehicle_health, 0.1f, 0.3f);
        }
        changed = 1;
    } else {
        hud->f3C = 30;
    }
    if (is_online_game != 1 && hud->f24 != hud->f20) {
        hud->f24 = hud->f20;
    }
    func_004A5B18();
    hud->f44 = changed;
}
