#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Vehicle_4A5720 {
    u8 pad0[0x2E8];
    f32 health;
    f32 max_health;
} Vehicle_4A5720;

typedef struct Player {
    u8 pad0[0x2E20];
    f32 health;
    u8 pad2E24[0xD0];
    Vehicle_4A5720 *vehicle;
    u8 pad2EF8[0x2C];
    f32 max_health;
} Player;

typedef struct HealthHud {
    f32 vehicle_health;
    f32 x4;
    f32 vehicle_max_health;
    f32 health;
    f32 x10;
    f32 max_health;
    u8 pad18[0x8];
    f32 x20;
    u8 pad24[0x4];
    u8 in_vehicle;
    u8 pad29[0x1B];
    s32 dirty;
    s32 x48;
    u8 pad4C[0x4];
} HealthHud;

extern HealthHud hud_health[];
extern s32 D_00221628;
extern s32 is_online_game;
extern s16 D_00171B50[];
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_get_rect(s32, f32 *, f32 *, f32 *, f32 *);
extern void func_00504840(s32, f32, f32, f32, f32);
extern f32 func_00525C00(Player *);

/* Reads the current player's health and vehicle health with their maximums into the HUD record,
   flagging it dirty when any changed. */
void func_004A5720(void)
{
    s32 player = gui_context_current();
    HealthHud *hud = &hud_health[player];
    Player *hero = local_hero_get(player);
    f32 a;
    f32 b;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    u8 in_vehicle;

    in_vehicle = hero->vehicle != 0;
    if (hud->in_vehicle != in_vehicle) {
        hud->in_vehicle = in_vehicle;
        hud->dirty = 1;
        hud->x48 = 0;
    }
    if (hud->in_vehicle) {
        a = hero->vehicle->health;
        b = hero->vehicle->max_health;
    } else {
        a = 0.0f;
        b = 1.0f;
    }
    if (hud->x4 != hud->vehicle_health || hud->vehicle_health != a || hud->vehicle_max_health != b) {
        hud->vehicle_health = a;
        hud->vehicle_max_health = b;
        hud->dirty = 1;
    }
    if (is_online_game == 1) {
        a = hero->health;
        b = hero->max_health;
    } else {
        a = hero->health;
        b = D_00171B50[0];
    }
    if (hud->x10 != hud->health || hud->health != a || hud->max_health != b) {
        if (is_online_game != 1 && hud->max_health < 100.0f && 100.0f <= b) {
            gui_element_get_rect(ui_id_offset(&D_00221628, 6), &left, &top, &right, &bottom);
            func_00504840(ui_id_offset(&D_00221628, 6), left, top, right - 0.03f, bottom);
        }
        hud->health = a;
        hud->max_health = b;
        hud->dirty = 1;
    }
    if (is_online_game != 1) {
        a = func_00525C00(hero);
        if (a != hud->x20) {
            hud->x20 = a;
            hud->dirty = 1;
        }
    }
}
