#include "pal/profile_001721E0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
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
extern Session *D_L00_002234A4;

void mp_account_reply_received(Reply *reply) {
    Session *s = D_L00_002234A4;
    State *p = s->state;
    s32 wait;
    if (s->skip)
        return;
    switch (reply->words[6]) {
    case 0:
        /* The success path counts down before clearing the pending reply (0x76B108). */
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
    online_session_state_pal.region20.words.f11C = 0;
    p->flag = 0;
    online_session_state_pal.region20.words.f120 = 0;
    p->reply = *reply;
    p->busy = 0;
}
