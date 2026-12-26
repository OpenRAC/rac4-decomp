#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_strlen(u8 *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);

extern u8 online_session_state[];
u8 *match_setup = 0;
extern u8 net_player_name_format[];

/* Receive handler: stores the message's first word when it is addressed to this client; for
   message kind 1, also copies the non-empty names and tags of the ten slots into the session.
   Returns 0xF8, the message size. */
s32 net_on_player_names(u8 *arg0, u8 *arg1, u8 *arg2, u8 *message) {
    u8 *state;
    s32 i;

    state = online_session_state;
    if (*(s32 *)(state + 0x10) == message[4]) {
        s32 v;
        v = *(s32 *)message;
        state[0x634] = 0;
        *(s32 *)(state + 0x638) = v;
    }
    if (*(s32 *)message == 1) {
        for (i = 0; i < 10; i++) {
            if (libc_strlen(message + 5 + i * 16) != 0) {
                libc_sprintf(match_setup + i * 16, net_player_name_format, message + 5 + i * 16);
                libc_sprintf(match_setup + 0xA0 + i * 8, net_player_name_format, message + 0xA5 + i * 8);
            }
        }
    }
    return 0xF8;
}
