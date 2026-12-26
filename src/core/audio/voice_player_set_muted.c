#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_player_muted_flags[];

/* Stores (a1 != 0) into `voice_player_muted_flags`[a0] when a0 is below ten. */
void voice_player_set_muted(u32 a0, u32 a1) {
    if (a0 < 0xA) {
        voice_player_muted_flags[a0] = a1 != 0;
    }
}
