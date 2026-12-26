#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strcpy(void *, void *);
extern s32 mp_message_send();
extern s32 mp_session;
extern s32 mp_clan_challenge_refusal_message_type[];
s32 mp_clan_incoming_challenge_id = 0;
u8 D_00220A60 = 0;

/* Builds a 0x1A0-byte request from `mp_clan_challenge_refusal_message_type`[0], 1 and `mp_clan_incoming_challenge_id`, sends it, then clears D_00220A60 and sets `mp_clan_incoming_challenge_id` to -1. */
void mp_clan_challenge_send_refusal(void) {
    u8 frame[0x1A0];
    s32 flag = mp_clan_incoming_challenge_id;
    s32 val = mp_clan_challenge_refusal_message_type[0];
    s32 one = 1;

    *(s32 *)(frame + 8) = flag;
    *(s32 *)frame = val;
    *(s32 *)(frame + 4) = one;
    libc_strcpy(frame + 0x1B, *(u8 **)((u8 *)mp_session + 0x3C) + 4);
    mp_message_send(frame);
    D_00220A60 = 0;
    mp_clan_incoming_challenge_id = -1;
}
