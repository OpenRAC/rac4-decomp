#include "common.h"
#include "names/levels.h"

extern s32 volume_contains_any_player(s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

// Store a byte on the linked object, then pick a follow-up state for states 11..13.
void npc_try_wake(u8 *object, s32 value) {
    u8 *linked = *(u8 **)(object + 0xAC);
    u8 state;
    linked[0x342] = value;
    state = object[0x20];
    if ((u32)(state - 11) < 3) {
        if (linked[0x48B] != 0 ||
            (state != 13 && *(s32 *)(linked + 0x468) != -1 &&
             volume_contains_any_player(*(s32 *)(linked + 0x468)) != 0)) {
            *(s32 *)(linked + 0x33C) = 3;
            if ((u32)(object[0x20] - 12) < 2) {
                moby_set_state_level(object, 8, -1);
            } else if (linked[0x460] != 0 && *(s32 *)(linked + 0x470) != -1) {
                moby_set_state_level(object, 6, -1);
            } else {
                moby_set_state_level(object, 1, -1);
            }
        }
    }
}
