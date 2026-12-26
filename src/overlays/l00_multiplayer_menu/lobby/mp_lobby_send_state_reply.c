#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 voice_headset_is_open(void);
extern s32 dme_my_index(s32 arg0, s32 arg1);
extern void mp_message_send(void *);

extern char mp_lobby_state_accept_format[];
extern char mp_lobby_state_refusal_text[];
extern s32 mp_lobby_state_reply_message_type[];
extern s32 online_session_state_short[];

s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_id = 0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} LobbyMessage;

typedef struct {
    s8 a;
    s8 b;
} Two;

/* Sends the answer to a lobby state message: an accept carries the headset flag, local player
   count, lobby id and connection index, otherwise a refusal. */
void mp_lobby_send_state_reply(s32 player_id, s32 accept) {
    LobbyMessage request;
    s32 dme_index;

    request.f0 = mp_lobby_state_reply_message_type[0];
    request.f4 = 1;
    request.f8 = player_id;
    if (accept != 0) {
        dme_index = -1;
        if (mp_lobby_destination_kind == 1) {
            dme_my_index((s32)&dme_index, online_session_state_short[3]);
        }
        libc_sprintf(request.f1B, mp_lobby_state_accept_format,
                      voice_headset_is_open() != 0 ? 0x2B : 0x2D,
                      online_session_state_short[5] == 1 ? 0x31 : 0x32,
                      mp_lobby_id, dme_index);
    } else {
        *(Two *)request.f1B = *(Two *)mp_lobby_state_refusal_text;
    }
    mp_message_send(&request);
}
