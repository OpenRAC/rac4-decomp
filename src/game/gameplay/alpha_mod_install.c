#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 weapon_get_level(s32 arg0, s32 arg1);
extern u32 alpha_mod_spare_count(void *p, s32 idx);
extern s32 alpha_mod_take_spare(s32 arg0, s32 arg1);
extern s32 is_online_game;

/* Fits a spare alpha mod into the first empty slot of a weapon. A weapon has one slot more than
   its level, at most 10, and all 10 in mode 1. Returns 0 if there is no spare or no free slot. */
s32 alpha_mod_install(s32 inventory, s32 weapon, s32 mod) {
    s32 i;
    s32 slot_count;
    s32 level;
    s32 offset;
    u8 *base;
    u8 *p;
    u8 *q;

    if ((u32)(mod - 1) < 8U) {
        if (alpha_mod_spare_count((void *)inventory, mod) == 0) {
            return 0;
        }
        level = weapon_get_level(inventory, weapon);
        slot_count = level + 1;
        if ((is_online_game ^ 1) == 0) {
            slot_count = 10;
        }
        i = 0;
        if (slot_count > 0) {
            base = (u8 *)(inventory + 0xA44);
            offset = weapon * 0x44;
            p = (u8 *)(offset + (s32)base);
            q = (u8 *)(offset + inventory);
            do {
                i++;
                if (*p == 0) {
                    q[0xA44] = mod;
                    alpha_mod_take_spare(inventory, mod);
                    return 1;
                }
                p += 4;
                q += 4;
            } while (i < slot_count && i < 10);
        }
    }
    return 0;
}
