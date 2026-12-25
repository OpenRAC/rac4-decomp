#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void func_00522A30(s32 a0, s32 a1);
extern void func_00547A40(s32 a0, s32 a1, s32 a2);
extern void weapon_give(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void func_00549458(s32 a0, s32 a1, s32 a2);
extern u8 *match_rules;
extern s32 is_online_game;

/* Gives the hero a weapon: queues its hints, sets its level in the inventory and, for a local
   player, registers it for the player's slot. */
void func_00522AF8(u8 *hero, s32 weapon_id, s32 level, s32 arg3) {
    s32 slot_value;

    func_00522A30((s32)hero, weapon_id);
    weapon_give(*(s32 *)(hero + 0x26E4), weapon_id, level, 1, 0);
    if (is_online_game == 1 && match_rules[0x32] != 0 &&
        *(s32 *)(hero + 0x2F14) == is_online_game && *(f32 *)(hero + 0x2F24) == 200.0f) {
        slot_value = 0;
        if (*(s32 *)(hero + 0x2318) == weapon_id) {
            slot_value = *(s32 *)(hero + 0x22F0);
        }
        func_00549458(*(s32 *)(hero + 0x26E4), weapon_id, slot_value);
    }
    if (hero[0x266D] != 0) {
        s32 (*hook)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
        func_00547A40(hook(hero), weapon_id, arg3);
    }
}
