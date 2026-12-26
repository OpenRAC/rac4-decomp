/* cflags: -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 (*net_message_16_game_handler)();

#include "pal/profile_001721E0.h"

/* Copy the word at 0x218 into the table slot selected by the byte at 0x6C9 + the
   third argument, then let the installed hook adjust the result. */
s32 net_on_message_16(s32 a0, s32 a1, s32 sender, s32 a3)
{
    u8 c = online_session_state_pal.f6C9[sender];
    s32 r;

    if (c < 10) {
        online_session_state_pal.f6A0[c] = online_session_state_pal.region20.words.f218;
    }
    r = -1;
    if (net_message_16_game_handler != 0) {
        r = net_message_16_game_handler(a0, a1, sender, a3);
    }
    return r;
}
