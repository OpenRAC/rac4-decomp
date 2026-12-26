/* cflags: @ee296 -O2 -G8 -fno-schedule-insns */
#include "pal/request_761c88.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_clan_challenge_game;
extern s32 mp_clan_challenge_target;
extern s32 mp_clan_incoming_challenge_id;

extern s32 mp_clan_challenge_accepted_game_id;
extern s32 mp_clan_challenge_accepted_world_id;
extern u8 mp_clan_incoming_challenge_prompted;
extern u8 D_L00_00220B0D;
extern u8 D_L00_00220B0E;
extern u8 D_L00_00220B0F;
extern u8 D_L00_00220B10;
extern u8 mp_clan_challenge_text[];
extern u8 mp_clan_challenge_notice_text_l00[];

void mp_clan_challenge_state_reset(void)
{
    mp_clan_challenge_accepted_world_id = -1;
    mp_clan_challenge_text[0] = 0;
    mp_clan_challenge_notice_text_l00[0] = 0;

    mp_clan_challenge_game = -1;
    mp_clan_challenge_target = -1;
    mp_clan_incoming_challenge_id = -1;
    D_L00_00220B00 = -1;
    mp_clan_challenge_accepted_game_id = -1;

    mp_clan_incoming_challenge_prompted = 0;
    D_L00_00220B0D = 0;
    D_L00_00220B0E = 0;
    D_L00_00220B0F = 0;
    D_L00_00220B10 = 0;
}
