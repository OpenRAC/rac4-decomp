#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct PlayerSlotFlags {
    u8 b[16];
} PlayerSlotFlags;

extern PlayerSlotFlags match_results_short[];
extern PlayerSlotFlags online_session_state_short[];

/* Returns 1 if either per-slot byte flag is set. */
s32 mp_skill_slot_in_use(s32 arg0) {
    s32 r = 0;

    if (match_results_short[arg0].b[0x410] != 0 || online_session_state_short[arg0].b[0x803] != 0) {
        r = 1;
    }
    return r;
}
