#include "common.h"
#include "names/game.h"

extern void func_004A7C50(int arg0);
extern void func_00522868(void *arg0, s32 arg1);
extern void weapon_set_level(s32 arg0, s32 arg1, s32 arg2);
extern s32 alpha_mods_remove_all(s32 arg0, s32 arg1, s32 arg2);
extern u8 D_00171B40[];
extern s32 D_00220D70;

/* Takes each of the four withheld weapons away from the hero: replaces references to it with
   weapon 2, unequips it and removes it from the inventory. */
void func_005271E8(void *hero) {
    u8 *base = D_00171B40;
    u8 *entry;
    s32 *recent;
    s32 i;
    s32 two = 2;
    u8 btwo = 2;

    i = 0;
    entry = base + 0x27;
    recent = &D_00220D70;
    do {
        if (entry[2] != 0) {
            if (*recent == entry[2]) {
                *recent = two;
            }
            if (*(s32 *)((u8 *)hero + 0x24B0) == entry[2]) {
                *(s32 *)((u8 *)hero + 0x24B0) = two;
            }
            if (entry[0] == entry[2]) {
                entry[0] = btwo;
            }
            if (*(s32 *)((u8 *)hero + 0x2318) == entry[2]) {
                func_00522868(hero, 2);
                *(s32 *)((u8 *)hero + 0x268C) = 0;
            }
            func_004A7C50(i);
            if (*(s32 *)((u8 *)hero + 0x268C) == entry[2]) {
                *(s32 *)((u8 *)hero + 0x268C) = 0;
            }
            if (*(s32 *)((u8 *)hero + 0x2674) == entry[2]) {
                *(s32 *)((u8 *)hero + 0x2674) = two;
                *(s32 *)((u8 *)hero + 0x268C) = 0;
            }
            alpha_mods_remove_all(*(s32 *)((u8 *)hero + 0x26E4), entry[2], 1);
            weapon_set_level(*(s32 *)((u8 *)hero + 0x26E4), entry[2], -1);
        }
        i += 1;
        entry += 1;
        recent += 1;
    } while (i < 4);
}
