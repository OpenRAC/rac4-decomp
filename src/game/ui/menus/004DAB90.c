#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void func_00497980(s32 arg0);
extern void func_0049E790(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void func_004DAA78(s32);
extern s32 func_004E6FA0(u8 *arg0);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 D_00322EA4[];
extern s32 D_00322F38[];

/* Acts on the highlighted skin entry: buys at once when free, asks for confirmation when it has
   a price, or plays the refusal sound. */
void func_004DAB90(void) {
    u8 *list;
    u8 *row;
    u8 *item;
    s32 selected;
    s32 allowed;

    list = D_00322EA4;
    if (*(s32 *)(list + 0x50) == 0) {
        return;
    }
    selected = *(s32 *)(list + 0x54);
    if (selected < 0) {
        row = 0;
    } else {
        row = (u8 *)*(s32 *)(list + 0x34) + selected * 0x18;
    }
    item = *(u8 **)(row + 8);
    allowed = 1;
    if (is_online_game == 0 && D_0021EDD8 == 1 && *(s32 *)(item + 0x14) == 0x30EB) {
        if (D_00322F38[0] == 0) allowed = 0;
    }
    if (allowed) {
        if (func_004E6FA0(item)) {
            if (*(s32 *)(item + 8) <= 0) {
                func_004DAA78(1);
            } else {
                func_0049E790(4, (const char *)text_get(0x8D0), func_004DAA78, 3, 0, 0, 0, -1.0f);
            }
        } else {
            func_00497980(4);
        }
    } else {
        func_00497980(4);
    }
}
