#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { char bytes[32]; } Block;
typedef struct { char pad[0xc0]; unsigned char create_pending; char pad2[3]; Block fC4; } MpChannelCreateState;
typedef struct { char pad[0x60]; MpChannelCreateState *channel; } MpChannelCreateReplyLobby;
extern MpChannelCreateReplyLobby *mp_session;
/* Clears a flag and copies the 32-byte payload. */
void mp_channel_create_reply(Block *arg0) {
    MpChannelCreateState *p = mp_session->channel;
    p->create_pending = 0;
    p->fC4 = *arg0;
}
