#include "common.h"
#include "names/levels.h"

extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

// Stores a pending pair in the object's vars if none is set and the state is not 5, then switches the object to state 2.
s32 wave_spawner_start_wave(u8 *moby, s32 a, s32 b) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 result;

    if (*(s32 *)(vars + 0xF4) == 0 && moby[0x20] != 5) {
        moby[0x30] = 0xFF;
        *(s32 *)(vars + 0xF4) = a;
        *(s32 *)(vars + 0xF8) = b;
        vars[0x108] = 1;
        moby_set_state_level(moby, 2, -1);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
