#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 unknown0[0x70];
    s32 max_ammo;
    s32 ammo;
    s32 shown_ammo;
    u8 tail[0x3C];
} State;
typedef struct {
    u8 unknown0[0x26E4];
    void *inventory;
} Hero;
typedef struct {
    u8 unknown0[0x20];
    s8 suppressCost;
} Mode;

extern State quick_select[];
extern s32 is_online_game;
extern Mode *match_rules;
extern s32 gui_context_current(void);
extern s32 func_004A86E0(void);
extern Hero *local_hero_get(s32);
extern s32 weapon_is_ammoless(s32);
extern s32 weapon_get_max_ammo(void *, s32);
extern s32 weapon_get_ammo(void *, s32);
extern void func_004A8778(s32, s32);
extern void func_004A89A0(s32, s32);

/* Refreshes the quick select ammo and maximum ammo texts for the highlighted weapon. */
void func_004A8E78(void)
{
    s32 player = gui_context_current();
    s32 weapon = func_004A86E0();
    State *menu = &quick_select[player];
    Hero *hero = local_hero_get(player);
    s32 max_ammo;
    s32 ammo;

    if (weapon_is_ammoless(weapon)) {
        max_ammo = 0;
    } else {
        max_ammo = weapon_get_max_ammo(hero->inventory, weapon);
    }
    if (is_online_game == 1 && match_rules->suppressCost) {
        max_ammo = 0;
    }
    if (menu->max_ammo != max_ammo) {
        menu->max_ammo = max_ammo;
        func_004A8778(player, max_ammo);
    }
    ammo = weapon_get_ammo(hero->inventory, weapon);
    menu->ammo = ammo;
    if (menu->shown_ammo != ammo) {
        menu->shown_ammo = ammo;
        func_004A89A0(player, ammo);
    }
}
