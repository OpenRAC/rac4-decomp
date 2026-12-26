/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

struct WanderingCharacterLines {
    s32 message_ids[5];
    s32 line_mask;
};

struct MessagePlaybackState {
    u8 pad0[0xC];
    s32 message_index;
};

extern struct WanderingCharacterLines wandering_character_line_table[];
extern struct MessagePlaybackState message_playback_state;
extern s32 wandering_character_has_pending_line(u8 *);
extern s32 message_index_find(s32);

/* Returns 1 when one of the three entries of the pvar's `wandering_character_line_table` row has its mask bit set and
   its message index equals the word at `message_playback_state`+0xC, else 0. */
s32 wandering_character_is_line_playing(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 i;

    if (wandering_character_has_pending_line(moby) == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        s32 entry = wandering_character_line_table[*(s32 *)(pvars + 0x380)].message_ids[i];

        if (entry != -1 && message_playback_state.message_index == message_index_find(entry) &&
            ((wandering_character_line_table[*(s32 *)(pvars + 0x380)].line_mask >> i) & 1) != 0) {
            return 1;
        }
    }
    return 0;
}
