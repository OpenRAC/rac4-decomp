#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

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

extern State quick_select_pal[];
extern s32 is_online_game;
extern Mode *match_rules;
extern s32 gui_context_current_pal(void);
extern s32 quick_select_get_highlighted_weapon(void);
extern Hero *local_hero_get_pal(s32);
extern s32 weapon_is_ammoless(s32);
extern s32 weapon_get_max_ammo_pal(void *, s32);
extern s32 weapon_get_ammo_pal(void *, s32);
extern void quick_select_set_max_ammo_text(s32, s32);
extern void quick_select_set_ammo_text(s32, s32);

/* Refreshes the quick select ammo and maximum ammo texts for the highlighted weapon. */
void quick_select_ammo_update(void)
{
    s32 player = gui_context_current_pal();
    s32 weapon = quick_select_get_highlighted_weapon();
    State *menu = &quick_select_pal[player];
    Hero *hero = local_hero_get_pal(player);
    s32 max_ammo;
    s32 ammo;

    if (weapon_is_ammoless(weapon)) {
        max_ammo = 0;
    } else {
        max_ammo = weapon_get_max_ammo_pal(hero->inventory, weapon);
    }
    if (is_online_game == 1 && match_rules->suppressCost) {
        max_ammo = 0;
    }
    if (menu->max_ammo != max_ammo) {
        menu->max_ammo = max_ammo;
        quick_select_set_max_ammo_text(player, max_ammo);
    }
    ammo = weapon_get_ammo_pal(hero->inventory, weapon);
    menu->ammo = ammo;
    if (menu->shown_ammo != ammo) {
        menu->shown_ammo = ammo;
        quick_select_set_ammo_text(player, ammo);
    }
}
