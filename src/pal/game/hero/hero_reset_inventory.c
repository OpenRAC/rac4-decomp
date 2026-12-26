#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct Hero Hero;
typedef struct HeroMethods {
    u8 unknown0[0x4C];
    s32 (*context)(Hero *hero);
} HeroMethods;
extern s32 is_online_game;
extern u8 *match_rules;
extern void inventory_clear_weapons(void *inventory, s32 retained, s32 reset);
extern void hero_release_all_item_slots(Hero *hero);
extern void recent_weapons_clear(s32 context);
extern void quick_select_clear_weapon_override(s32 context);
extern void hero_give_weapon(Hero *hero, s32 item, s32 mode, s32 slot);
extern void weapon_give(void *inventory, s32 item, s32 level, s32 force, s32 skip_existing);
#define AT(type, offset) (*(type *)((u32)hero + (offset)))
/* Clears the hero's inventory, quick select and every item slot and request. In multiplayer it
   then equips items 0x12 and, under one rule setting, 0xD. */
void hero_reset_inventory(Hero *hero)
{
    s32 *slot_item, *chosen, *wanted, *previous, *requested, *restore;
    s32 i;
    inventory_clear_weapons(AT(void *, 0x26E4), 1, is_online_game != 1);
    hero_release_all_item_slots(hero);
    if (AT(u8, 0x266D)) {
        recent_weapons_clear(AT(HeroMethods *, 0x14)->context(hero));
        quick_select_clear_weapon_override(AT(HeroMethods *, 0x14)->context(hero));
    }
    restore = (s32 *)((u32)hero + 0x26BC);
    requested = (s32 *)((u32)hero + 0x2674);
    previous = (s32 *)((u32)hero + 0x26A4);
    wanted = (s32 *)((u32)hero + 0x268C);
    chosen = (s32 *)((u32)hero + 0x24B0);
    slot_item = (s32 *)((u32)hero + 0x2318);
    for (i = 5; i >= 0; i--) {
        *slot_item = 0;
        *chosen++ = 0;
        slot_item += 0x14;
        *wanted++ = 0;
        *previous++ = 0;
        *requested++ = 0;
        *restore++ = 0;
    }
    AT(u8, 0x266C) = 0;
    if (is_online_game == 1) {
        hero_give_weapon(hero, 0x12, 0, -1);
        weapon_give(AT(void *, 0x26E4), 0xE, 0, 0, 0);
        if (*(s8 *)(match_rules + 9) != 0 && match_rules[0x2A] == 1)
            hero_give_weapon(hero, 0xD, 0, -1);
    }
}
#undef AT
