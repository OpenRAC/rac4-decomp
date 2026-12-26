#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_L00_005F1208(u128, s32);
extern void enemy_zone_targets_add(s32 arg0, s32 arg1, s32 arg2);
extern s32 target_moby_count;
extern s32 game_frame_count;
extern s32 D_222C14;
extern s32 level_areas_short;
extern s32 D_247BC0[];
extern s32 D_247DC0[];
extern s32 hero_pointers_short[];

/* Reset the table entry for slot n, then run the registered records against it. */
void enemy_zone_targets_refresh(s32 n) {
    s32 i;
    s32 j;
    u8 *rec;
    u8 *base;
    u8 *p;
    s32 *list;

    rec = (u8 *)level_areas_short + (n * 0x30 + 0x20);
    if (*(s16 *)(rec + 0x1A) == (game_frame_count & 0xFFFF)) {
        return;
    }
    *(s16 *)(rec + 0x1A) = game_frame_count;
    base = (u8 *)D_222C14 + n * 0xE0;
    *(s32 *)base = 0;
    base[4] = 0;
    *(s32 *)(base + 8) = 0;
    list = hero_pointers_short;
    p = (u8 *)*list;
    for (i = 0; i < 10; i++) {
        if (p != 0) {
            if (func_L00_005F1208(*(u128 *)(p + 0xA0), n)) {
                enemy_zone_targets_add(*(s32 *)(p + 0x2EF0), n, 1);
            }
        }
        list++;
        p = (u8 *)*list;
    }
    for (j = 0; j < target_moby_count; j++) {
        if (func_L00_005F1208(*(u128 *)((u8 *)D_247BC0[j] + 0x10), n)) {
            enemy_zone_targets_add(D_247BC0[j], n, D_247DC0[j]);
        }
    }
}
