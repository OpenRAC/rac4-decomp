#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_clan_challenge_cancel_message_type[];
s32 mp_clan_challenge_game = 0x73;
s32 mp_clan_challenge_target = -1;
extern s32 libc_strcpy(void *, void *);
extern void mp_message_send(void *);
extern void mp_clan_challenge_clear_replies(void);

typedef struct {
    s8 pad[0x3C];
    s8 *f3C;
} Glob;
extern Glob *mp_session;

typedef struct {
    s32 message_type;
    s32 f4;
    s32 target_id;
    s8 pad[0xF];
    s8 name[0x1A0 - 0x1B];
} State;

/* Cancels the outgoing clan challenge: sends the cancel message to its target and clears the
   pending state. */
void mp_clan_challenge_cancel(void) {
    State request;
    s32 none;

    request.message_type = mp_clan_challenge_cancel_message_type[0];
    request.f4 = 1;
    request.target_id = mp_clan_challenge_target;
    libc_strcpy(request.name, mp_session->f3C + 4);
    none = -1;
    mp_clan_challenge_target = none;
    mp_clan_challenge_game = none;
    mp_clan_challenge_clear_replies();
    mp_message_send(&request);
}
