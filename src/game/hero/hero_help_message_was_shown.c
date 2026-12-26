#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xE0];
    s32 help_messages_shown[0x40];
} MpProfile;
extern u8 D_00171D3D[];
extern s32 net_idle_timeout_reached;
extern MpProfile mp_profiles_short[];
extern s32 local_player_profile_indices_short;

/* Tells whether the hero's player has already seen the help message with this bit number.
   Returns nonzero also when messages are off or the hero is not local. */
s32 hero_help_message_was_shown(u8 *hero, s32 message) {
    s32 word;
    s32 bit;
    s32 player;

    if (hero[0x266D] != 0) {
        if (D_00171D3D[0] == 0) {
            return 1;
        }
        if (net_idle_timeout_reached == 0) {
            word = message / 32;
            bit = message - (word << 5);
            player = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
            return mp_profiles_short[(&local_player_profile_indices_short)[player]].help_messages_shown[word] & (1 << bit);
        }
    }
    return 1;
}
