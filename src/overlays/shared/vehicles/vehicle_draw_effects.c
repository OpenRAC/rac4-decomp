#include "common.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct Type2 {
    u8 pad0[0x2B8];
    s32 driver;
    s32 gunner;
    u8 pad2C0[0x28];
    f32 health;
    u8 pad2EC[0x44];
    s32 f330;
} Type2;

typedef struct Type1 {
    u8 pad0[0x170];
    Type2 *body;
} Type1;

typedef struct Type0 {
    u8 pad0[0x10];
    f32 position[4];
    u8 pad20[0x12];
    s16 f32;
    u8 pad34[0x33];
    u8 state;
    u8 pad68[0x44];
    Type1 *pvars;
} Type0;

extern s32 draw_camera;
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern s32 effect_sphere_is_visible(void *context, const f32 *position, f32 radius, f32 value);
extern void hover_ship_place_outline_points(Type0 *arg0);
extern void vehicle_draw_team_sparks(Type0 *arg0);
extern void vehicle_draw_engine_flames(Type0 *arg0);

/* Draws a vehicle's effects when it is alive, visible and not in states 7, 8, 10 or 11: an extra
   effect per occupied seat and always the engine flames. */
void vehicle_draw_effects(Type0 *moby) {
    Type1 *vars = moby->pvars;
    Type2 *body;

    if (vars->body->health <= 0.0f) {
        return;
    }
    if (vars->body->f330 != 0) {
        return;
    }
    if (moby->state == 7 || moby->state == 8 || moby->state == 10 || moby->state == 11) {
        return;
    }
    if (effect_sphere_is_visible(&draw_camera, moby->position, (f32)moby->f32, 3.5f) == -1) {
        return;
    }
    if (vars->body->driver != 0) {
        hover_ship_place_outline_points(moby);
    }
    body = vars->body;
    if (body->gunner != 0 || (is_multiplayer == 0 && local_play_mode == 0 && body->driver != 0)) {
        vehicle_draw_team_sparks(moby);
    }
    vehicle_draw_engine_flames(moby);
}
