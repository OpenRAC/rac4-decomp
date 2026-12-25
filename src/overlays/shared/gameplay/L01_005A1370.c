#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_L00_005F1208(u128, s32);
extern void enemy_zone_targets_add(s32 arg0, s32 arg1, s32 arg2);
extern s32 D_0021E894;
extern s32 game_frame_count;
extern s32 D_222C14;
extern s32 D_222C18;
extern s32 D_247BC0[];
extern s32 D_247DC0[];
extern s32 D_3660F8[];

/* Reset the table entry for slot n, then run the registered records against it. */
void func_L01_005A1370(s32 n) {
    s32 i;
    s32 j;
    u8 *rec;
    u8 *base;
    u8 *p;
    s32 *list;

    rec = (u8 *)D_222C18 + (n * 0x30 + 0x20);
    if (*(s16 *)(rec + 0x1A) == (game_frame_count & 0xFFFF)) {
        return;
    }
    *(s16 *)(rec + 0x1A) = game_frame_count;
    base = (u8 *)D_222C14 + n * 0xE0;
    *(s32 *)base = 0;
    base[4] = 0;
    *(s32 *)(base + 8) = 0;
    list = D_3660F8;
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
    for (j = 0; j < D_0021E894; j++) {
        if (func_L00_005F1208(*(u128 *)((u8 *)D_247BC0[j] + 0x10), n)) {
            enemy_zone_targets_add(D_247BC0[j], n, D_247DC0[j]);
        }
    }
}
