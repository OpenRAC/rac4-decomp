#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 rand_below(s32 a0);
extern void hero_equip_weapon_slot(void *arg0, s32 arg1);
extern void hero_give_weapon(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 weapon_get_first_allowed();
extern s32 match_rules_allow_item(u32 index);
extern void recent_weapons_try_add_allowed(s32 a0, s32 a1, s32 a2);
extern s32 random_weapon_ids[];

/* Shuffles the eight-weapon list, then gives the hero up to the requested number of allowed
   weapons, equipping the first one (or weapon 2). If none is allowed, gives and equips the
   fallback weapon. */
void hero_give_random_weapons(void *hero, s32 max_count) {
    s32 i;
    s32 n;
    s32 d;
    s32 count;
    s32 swapped_id;
    s32 swap_index;
    s32 r;
    s32 fallback_id;
    void *vt;

    i = 0;
    n = rand_below(4) + 3;
    d = 8;
    for (; i < n && i < 8; i++) {
        swapped_id = random_weapon_ids[i];
        if (i < 3) {
            swap_index = rand_below(5) + 3;
        } else {
            swap_index = rand_below(8);
        }
        swap_index %= d;
        random_weapon_ids[i] = random_weapon_ids[swap_index];
        random_weapon_ids[swap_index] = swapped_id;
    }

    count = 0;
    i = 0;
    do {
        if (match_rules_allow_item(random_weapon_ids[i]) != 0) {
            hero_give_weapon(hero, random_weapon_ids[i], 0, 1);
            if (*(u8 *)((u32)hero + 0x266D) != 0) {
                vt = *(void **)((u32)hero + 0x14);
                r = ((s32 (*)(void *))*(s32 *)((u32)vt + 0x4C))(hero);
                recent_weapons_try_add_allowed(r, random_weapon_ids[i], -1);
            }
            if (count == 0 || random_weapon_ids[i] == 2) {
                hero_equip_weapon_slot(hero, random_weapon_ids[i]);
            }
            count += 1;
            if (count == max_count) {
                break;
            }
        }
        i++;
    } while (i < 8);

    if (count == 0) {
        fallback_id = weapon_get_first_allowed(hero);
        hero_give_weapon(hero, fallback_id, 0, 1);
        hero_equip_weapon_slot(hero, fallback_id);
    }
}
