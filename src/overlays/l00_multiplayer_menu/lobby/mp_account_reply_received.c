#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x11C];
    s32 f11C;
    u8 f120;
} OnlineSession;
typedef struct {
    s32 words[49];
} Reply;
typedef struct {
    u8 pad[0x24];
    s32 pending;
    u8 flag, gap[3], busy, rest[0x23];
    Reply reply;
} State;
typedef struct {
    u8 pad[16];
    s32 error, first;
    u8 gap[5], skip, rest[0x16];
    State *state;
} Session;
extern Session *mp_session;
extern OnlineSession online_session_state;

/* Records the error of an account reply, then stores the reply and clears the pending state. */
void mp_account_reply_received(Reply *reply) {
    Session *s = mp_session;
    State *p = s->state;
    s32 wait;
    if (s->skip)
        return;
    switch (reply->words[6]) {
    case 0:
        wait = 1;
        while (--wait >= 0) {
        }
        break;
    case -0x3D2:
        s->error = 10;
        if (!s->first)
            s->first = 10;
        break;
    case -0x3E6:
        s->error = 15;
        if (!s->first)
            s->first = 15;
        break;
    case -0x3E5:
        s->error = 16;
        if (!s->first)
            s->first = 16;
        break;
    case -0x3DF:
        s->error = 1;
        if (!s->first)
            s->first = 1;
        break;
    case -0x3DD:
        s->error = 1;
        if (!s->first)
            s->first = 1;
        break;
    case -0x3DC:
        s->error = 1;
        if (!s->first)
            s->first = 1;
        break;
    case -0x3DB:
        s->error = 1;
        if (!s->first)
            s->first = 1;
        break;
    default:
        break;
    }
    p->pending = 0;
    online_session_state.f11C = 0;
    p->flag = 0;
    online_session_state.f120 = 0;
    p->reply = *reply;
    p->busy = 0;
}
