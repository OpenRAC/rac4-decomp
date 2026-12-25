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

extern State D_00308208[];
extern s32 is_online_game;
extern Mode *match_rules;
extern s32 func_00506BB8(void);
extern s32 func_004A9450(void);
extern Hero *func_00511CC0(s32);
extern s32 weapon_is_ammoless(s32);
extern s32 func_00549398(void *, s32);
extern s32 func_00549368(void *, s32);
extern void func_004A94E8(s32, s32);
extern void func_004A9718(s32, s32);

/* Refreshes the quick select ammo and maximum ammo texts for the highlighted weapon. */
void func_004A9BF0(void)
{
    s32 player = func_00506BB8();
    s32 weapon = func_004A9450();
    State *menu = &D_00308208[player];
    Hero *hero = func_00511CC0(player);
    s32 max_ammo;
    s32 ammo;

    if (weapon_is_ammoless(weapon)) {
        max_ammo = 0;
    } else {
        max_ammo = func_00549398(hero->inventory, weapon);
    }
    if (is_online_game == 1 && match_rules->suppressCost) {
        max_ammo = 0;
    }
    if (menu->max_ammo != max_ammo) {
        menu->max_ammo = max_ammo;
        func_004A94E8(player, max_ammo);
    }
    ammo = func_00549368(hero->inventory, weapon);
    menu->ammo = ammo;
    if (menu->shown_ammo != ammo) {
        menu->shown_ammo = ammo;
        func_004A9718(player, ammo);
    }
}
