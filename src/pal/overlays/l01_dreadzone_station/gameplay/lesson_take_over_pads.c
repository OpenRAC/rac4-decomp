#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Slot {
    u128 q[0x5C];
} Slot;

extern s32 current_level;
extern s32 current_mission;
extern s32 game_state;
extern s32 D_0021E894;
extern u8 *moby_array;
extern u8 *moby_array_end;
#include "pal/player_slots.h"
extern s32 control_layout[];
extern Slot lesson_pad_copies_full[];

void func_L01_005C2048(s32);
void func_L01_0055FE88(void *, s32, s32);
void water_start_ripple_patch(s32, s32);

// Add PAL C for `lesson_take_over_pads`
void lesson_take_over_pads(void) {
    u8 *m;
    u8 *pv;
    u8 *pl;
    s32 i;
    s32 idx;

    if (current_level != 1 && current_level != 0x15) {
        return;
    }
    if (current_mission != 8 && game_state != 2 && game_state != 1 && D_0021E894 != 2 && D_0021E894 != 1) {
        return;
    }
    for (m = moby_array; m < moby_array_end; m += 0x100) {
        if (*(s16 *)(m + 0xBC) != 0x2120) {
            continue;
        }
        pv = *(u8 **)(m + 0xAC);
        if (*(u8 **)(pv + 0x48) == 0 || *(s32 *)(pv + 0x4C) != 0 || m[0x20] >= 0xE) {
            continue;
        }
        func_L01_005C2048(*(s32 *)(*(u8 **)(pv + 0x48) + 0x2F00));
        func_L01_0055FE88(*(u8 **)(*(u8 **)(pv + 0x48) + 0x2F00) + 0x354, 0, 0x1C);
        *(u128 *)(*(u8 **)(pv + 0x48) + 0x120) = 0;
        for (i = 0, pl = hero_pointers[0]; i < 10; pl = hero_pointers[++i]) {
            if (pl != 0) {
                *(s16 *)(pl + 0x3BA) = 0x19;
                water_start_ripple_patch(*(s32 *)(pl + 0x2F10), 0x19);
            }
        }
        *(s32 *)(pv + 0x4C) = *(s32 *)(*(u8 **)(pv + 0x48) + 0x2F00);
        lesson_pad_copies_full[pv[0x3C]] = **(Slot **)(pv + 0x4C);
        *(Slot **)(*(u8 **)(pv + 0x48) + 0x2F00) = &lesson_pad_copies_full[pv[0x3C]];
        idx = *(s32 *)(*(u8 **)(pv + 0x48) + 0x2F10);
        pv[0x3E] = *(u8 *)&control_layout[idx];
        if (control_layout[*(s32 *)(*(u8 **)(pv + 0x48) + 0x2F10)] == 0) {
            control_layout[*(s32 *)(*(u8 **)(pv + 0x48) + 0x2F10)] = 1;
        }
    }
}
