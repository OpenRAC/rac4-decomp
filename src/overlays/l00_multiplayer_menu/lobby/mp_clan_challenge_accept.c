#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void mp_message_send();
extern char mp_clan_challenge_id_format[];
extern s32 mp_clan_challenge_accept_message_type[];

typedef struct {
    s8 pad[0x3C];
    s32 *f3C;
} Glob;
extern Glob *mp_session;

typedef struct {
    s32 message_type;
    s32 f4;
    s32 target_id;
    char fC[0xF];
    char body[0x185];
} NetMessage;

s32 mp_clan_incoming_challenge_id = 0;
s32 D_00220A50 = 0;
s32 mp_clan_challenge_accepted_game_id = 0;
s32 mp_clan_challenge_accepted_world_id = 0;
u8 D_00220A60 = 0;

/* Accepts the pending incoming clan challenge by sending the challenger two ids of the game, our
   id and name, and remembers them. */
void mp_clan_challenge_accept(s32 world_id, s32 game_id) {
    NetMessage request;
    s32 *q;
    s32 v;
    s32 none = -1;
    s32 flag = mp_clan_incoming_challenge_id;
    s32 val = mp_clan_challenge_accept_message_type[0];
    s32 one = 1;

    request.target_id = flag;
    request.message_type = val;
    request.f4 = one;
    q = mp_session->f3C;
    v = *q;
    libc_sprintf(request.body, mp_clan_challenge_id_format, world_id, game_id, v, q + 1);
    mp_message_send(&request);
    mp_clan_incoming_challenge_id = none;
    D_00220A50 = v;
    mp_clan_challenge_accepted_world_id = world_id;
    mp_clan_challenge_accepted_game_id = game_id;
    D_00220A60 = 0;
}
