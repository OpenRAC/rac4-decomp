#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 mp_clan_challenge_text[];
extern s8 mp_clan_challenge_notice_text[];

s32 mp_clan_challenge_game = 0;
s32 mp_clan_challenge_target = 0;
s32 mp_clan_incoming_challenge_id = 0;
s32 D_00220A50 = 0;
s32 mp_clan_challenge_accepted_game_id = 0;
s32 mp_clan_challenge_accepted_world_id = 0;
u8 mp_clan_incoming_challenge_prompted = 0;
u8 mp_clan_challenge_accept_notice_pending = 0;
u8 mp_clan_challenge_decline_notice_pending = 0;
u8 mp_clan_challenge_reply_text_notice_pending = 0;
u8 D_00220A60 = 0;

/* Resets the menu selection state to -1 and clears its flags and strings. */
void mp_clan_challenge_state_reset(void) {
    mp_clan_challenge_game = -1;
    mp_clan_challenge_target = -1;
    mp_clan_incoming_challenge_id = -1;
    D_00220A50 = -1;
    mp_clan_challenge_accepted_game_id = -1;
    mp_clan_challenge_accepted_world_id = -1;
    mp_clan_challenge_text[0] = 0;
    mp_clan_challenge_notice_text[0] = 0;
    mp_clan_incoming_challenge_prompted = 0;
    mp_clan_challenge_accept_notice_pending = 0;
    mp_clan_challenge_decline_notice_pending = 0;
    mp_clan_challenge_reply_text_notice_pending = 0;
    D_00220A60 = 0;
}
