#include "common.h"
#include "names/levels.h"

extern void func_L08_004D1238(void *);
extern void moby_value_set(void *, s32);
extern void moby_set_state_level(void *, s32, s32);

// Run func_L08_004D1238. When none of the three 0x1E0-byte slots (words at
// +0x1F4) holds 2 or more, run `moby_value_set` (object, 1) and move to state
// 2 (-1).
void rocket_chain_pieces_check_finished(void *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    s32 i;
    func_L08_004D1238(object);
    for (i = 0; i < 3; i++) {
        if (*(s32 *)(state + 0x1F4 + i * 0x1E0) >= 2) return;
    }
    moby_value_set(object, 1);
    moby_set_state_level(object, 2, -1);
}
