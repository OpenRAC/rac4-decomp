#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero {
    char _p0[0x26E4];
    u8 *inventory;
    char _p26E8[0x828];
    s32 player_index;
} Hero;

extern void weapon_give(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void alpha_mod_add(u8 *, s32, s32, s32);
extern void inventory_reset(u8 *);
extern s32 game_difficulty;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 weapon_inventories[];

/* Attaches an inventory to the hero: a fresh one per player in multiplayer, otherwise the shared
   one, filled with the starting weapons if it is empty. */
void hero_init_inventory(Hero *hero) {
    u8 *inventory;

    if (is_online_game == 1) {
        inventory = weapon_inventories + hero->player_index * 0x12B0;
        inventory_reset(inventory);
    } else {
        inventory = weapon_inventories;
        if (inventory[0] == 0) {
            inventory_reset(inventory);
            weapon_give(inventory, 2, 0, 0, 0);
            weapon_give(inventory, 3, 0, 0, 0);
            weapon_give(inventory, 0xC, 0, 0, 0);
            if (is_online_game == 0 && D_0021EDD8 == 1) {
                weapon_give(inventory, 7, 0, 0, 0);
            }
            weapon_give(inventory, 0xE, 0, 0, 0);
            weapon_give(inventory, 1, 0, 0, 0);
            if (game_difficulty >= 3) {
                alpha_mod_add(inventory, 4, -1, 0);
            } else {
                alpha_mod_add(inventory, 2, -1, 0);
            }
        }
    }
    hero->inventory = inventory;
}
