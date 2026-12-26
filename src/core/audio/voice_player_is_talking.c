#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 voice_roster_find_player(u32 arg0);
extern s32 dme_my_index(s32 arg0, s32 arg1);
extern s32 voice_local_is_talking;
extern s32 online_session_state[];
extern u32 voice_player_sounds_short[];

/* Returns whether a player is talking: for the local player the local transmit flag, for others
   whether a voice sound is playing for them; 0 for a slot of 10 or more. */
s32 voice_player_is_talking(u32 player) {
    s32 *state;
    u32 own_player;
    u32 slot;
    s32 talking;

    state = online_session_state;
    slot = player;
    talking = 0;
    own_player = state[4];
    if (state[2] == 0) {
        dme_my_index((s32)&own_player, state[3]);
        own_player = voice_roster_find_player(own_player);
        slot = voice_roster_find_player(slot);
    }
    if (slot < 0xA) {
        if (slot == own_player) {
            talking = voice_local_is_talking;
        } else {
            talking = voice_player_sounds_short[slot] != 0xFFFFFFFF;
        }
    }
    return talking;
}
