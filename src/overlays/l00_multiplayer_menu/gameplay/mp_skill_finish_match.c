#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x34 - 0x18];
    s32 account_id;
    u8 pad38[0xB8 - 0x38];
    u8 fB8;
    u8 padB9[0xD8 - 0xB9];
    s32 clan_id;
    u8 padDC[0xFD - 0xDC];
    u8 fFD;
    u8 padFE[0x258 - 0xFE];
    s32 stats_disabled;
} OnlineSession;
typedef struct {
    u8 pad0[8];
    s32 mode;
    u8 padC[0x7E8 - 0xC];
    s32 ratings[1];
} Board;
typedef struct {
    u8 pad0[0x50];
    void *f50;
} Glob;

extern OnlineSession online_session_state;
extern Board match_results;
extern Glob *mp_session;
extern void mp_skill_count_players(s32 *, s32 *, s32 *, s32 *);
extern s32 mp_skill_eligible(s32, s32, s32);
extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern s32 mp_stats_mode_rating_index(s32);
extern void mp_skill_collect_ratings(s32, s32 *, s32);
extern f32 mp_skill_rate_player(s32);
extern void mp_skill_update_player(s32 *, s32 *, s32, f32);
extern void net_upload_skill_record(u8 *, s32);
extern s32 mp_ladder_write_stats(void *, s32, s32 *);

/* At the end of a match, reads the player's stats (and the clan's if wanted), updates them when
   the match counts, and writes them back. Returns 1 if stats are disabled, 2 on success, 3 on
   failure. */
s32 mp_skill_finish_match(void)
{
    s32 stats[100];
    s32 clan_stats[100];
    s32 player_count = 0;
    s32 team_count = 0;
    s32 local_slot = -1;
    s32 member_index = -1;
    s32 arg = online_session_state.f14;

    if (online_session_state.stats_disabled) {
        return 1;
    }
    mp_skill_count_players(&player_count, &team_count, &local_slot, &member_index);
    if (mp_skill_eligible(player_count, team_count, arg)) {
        void *obj = mp_session->f50;
        s32 found = mp_ladder_read_stats(obj, online_session_state.account_id, 0, stats);

        if (online_session_state.fB8 && online_session_state.fFD) {
            mp_ladder_read_stats(obj, online_session_state.clan_id, 1, clan_stats);
        }
        if (!found) {
            return 3;
        }
        {
            Board *board = &match_results;
            s32 column = mp_stats_mode_rating_index(board->mode);
            s32 result;
            f32 value;

            mp_skill_collect_ratings(column, board->ratings, stats[column]);
            value = mp_skill_rate_player(local_slot);
            mp_skill_update_player(stats, clan_stats, local_slot, value);
            net_upload_skill_record((u8 *)&online_session_state + 0x160, 1);
            result = mp_ladder_write_stats(obj, 0, stats);
            if (online_session_state.fB8 && online_session_state.fFD) {
                mp_ladder_write_stats(obj, 1, clan_stats);
            }
            return !result ? 3 : 2;
        }
    } else {
        void *obj = mp_session->f50;

        if (!mp_ladder_read_stats(obj, online_session_state.account_id, 0, stats)) {
            return 3;
        }
        stats[10] = 0;
        return !mp_ladder_write_stats(obj, 0, stats) ? 3 : 2;
    }
}
