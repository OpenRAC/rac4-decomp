#include "common.h"
#include "names/levels.h"

extern s32 node_defense_is_destroyed(s32);

// Return 1 when the linked +0xAC object is ready: its +0x2E0 word is set, both
// required slots at +0x28 pass `node_defense_is_destroyed`, and each optional slot at
// +0x2C0 that is set passes too. Otherwise 0.
s32 node_defenses_all_destroyed(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);
    s32 result = 1;
    s32 i;
    if (*(s32 *)(linked + 0x2E0) == 0) return 0;
    for (i = 0; i < 2; i++) {
        s32 value = *(s32 *)(linked + 0x28 + i * 4);
        if (value == 0 || node_defense_is_destroyed(value) == 0) {
            result = 0;
            break;
        }
    }
    if (result == 1) {
        for (i = 0; i < 2; i++) {
            s32 value = *(s32 *)(linked + 0x2C0 + i * 4);
            if (value != 0 && node_defense_is_destroyed(value) == 0) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
