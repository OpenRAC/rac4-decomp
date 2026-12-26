#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_006CB868(void *, s32);
extern s32 hero_pointers_short[];
extern s32 D_00220810;
extern u8 D_171B67[];

// Walks the ten slots at `hero_pointers_short` and updates each record whose mode bits are set.
void heroes_equip_distinct_weapons(void) {
    s32 used_mask;
    s32 i;
    s32 value;
    u8 *hero;
    s32 *r;
    s32 *q;

    used_mask = 0;
    i = 0;
    q = hero_pointers_short;
    hero = (u8 *)*q;
    r = &D_00220810;
    do {
        ++q;
        if (hero != 0) {
            if (((used_mask >> *(s32 *)(hero + 0x2318)) & 1) != 0) {
                value = 2;
                if (((used_mask >> 2) & 1) != 0) {
                    value = 3;
                }
                if (((used_mask >> value) & 1) != 0) {
                    value = 1;
                }
                *r = value;
                *(s32 *)(hero + 0x24B0) = value;
                D_171B67[i] = value;
                *(s32 *)(hero + 0x2674) = value;
                func_L00_006CB868(hero, value);
            }
            if (*(s32 *)(hero + 0x2318) != 1) {
                used_mask |= 1 << *(s32 *)(hero + 0x2318);
            }
        }
        ++i;
        ++r;
        hero = (u8 *)*q;
    } while (i < 10);
}
