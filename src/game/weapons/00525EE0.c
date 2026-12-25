#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 rand_below(s32 a0);
extern void func_00522868(void *arg0, s32 arg1);
extern void func_00522AF8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_00525E30();
extern s32 func_00546A20(u32 index);
extern void func_00547A40(s32 a0, s32 a1, s32 a2);
extern s32 random_weapon_ids[];

/* Shuffles the eight-weapon list, then gives the hero up to the requested number of allowed
   weapons, equipping the first one (or weapon 2). If none is allowed, gives and equips the
   fallback weapon. */
void func_00525EE0(void *hero, s32 max_count) {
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
        if (func_00546A20(random_weapon_ids[i]) != 0) {
            func_00522AF8(hero, random_weapon_ids[i], 0, 1);
            if (*(u8 *)((u32)hero + 0x266D) != 0) {
                vt = *(void **)((u32)hero + 0x14);
                r = ((s32 (*)(void *))*(s32 *)((u32)vt + 0x4C))(hero);
                func_00547A40(r, random_weapon_ids[i], -1);
            }
            if (count == 0 || random_weapon_ids[i] == 2) {
                func_00522868(hero, random_weapon_ids[i]);
            }
            count += 1;
            if (count == max_count) {
                break;
            }
        }
        i++;
    } while (i < 8);

    if (count == 0) {
        fallback_id = func_00525E30(hero);
        func_00522AF8(hero, fallback_id, 0, 1);
        func_00522868(hero, fallback_id);
    }
}
