#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mp_message_queue_remove(s32, s32);
extern s32 mp_clan_challenge_message_types[];
extern s8 mp_clan_challenge_accept_notice_pending;
extern s8 mp_clan_challenge_decline_notice_pending;
s8 mp_clan_challenge_reply_text_notice_pending = 0;

/* Calls 0070A010 on entries 1 to 3 of `mp_clan_challenge_message_types` with -1, clearing a flag byte after each of the first three calls. */
void mp_clan_challenge_clear_replies(void) {
    s32 *p;

    p = mp_clan_challenge_message_types;
    mp_message_queue_remove(p[1], -1);
    mp_clan_challenge_accept_notice_pending = 0;
    mp_message_queue_remove(p[2], -1);
    mp_clan_challenge_decline_notice_pending = 0;
    mp_message_queue_remove(p[3], -1);
    mp_clan_challenge_reply_text_notice_pending = 0;
}
