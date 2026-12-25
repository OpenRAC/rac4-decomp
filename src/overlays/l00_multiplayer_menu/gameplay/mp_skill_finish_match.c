#include "common.h"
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
} Setup;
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

extern Setup online_session_state;
extern Board match_results;
extern Glob *mp_session;
extern void func_L00_0077AE40(s32 *, s32 *, s32 *, s32 *);
extern s32 func_L00_0077AF10(s32, s32, s32);
extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern s32 mp_stats_mode_rating_index(s32);
extern void func_L00_0077AF20(s32, s32 *, s32);
extern f32 func_L00_0077AB98(s32);
extern void mp_skill_update_player(s32 *, s32 *, s32, f32);
extern void func_0015BC70(u8 *, s32);
extern s32 func_L00_00772480(void *, s32, s32 *);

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
    func_L00_0077AE40(&player_count, &team_count, &local_slot, &member_index);
    if (func_L00_0077AF10(player_count, team_count, arg)) {
        void *obj = mp_session->f50;
        s32 found = func_L00_00772630(obj, online_session_state.account_id, 0, stats);

        if (online_session_state.fB8 && online_session_state.fFD) {
            func_L00_00772630(obj, online_session_state.clan_id, 1, clan_stats);
        }
        if (!found) {
            return 3;
        }
        {
            Board *board = &match_results;
            s32 column = mp_stats_mode_rating_index(board->mode);
            s32 result;
            f32 value;

            func_L00_0077AF20(column, board->ratings, stats[column]);
            value = func_L00_0077AB98(local_slot);
            mp_skill_update_player(stats, clan_stats, local_slot, value);
            func_0015BC70((u8 *)&online_session_state + 0x160, 1);
            result = func_L00_00772480(obj, 0, stats);
            if (online_session_state.fB8 && online_session_state.fFD) {
                func_L00_00772480(obj, 1, clan_stats);
            }
            return !result ? 3 : 2;
        }
    } else {
        void *obj = mp_session->f50;

        if (!func_L00_00772630(obj, online_session_state.account_id, 0, stats)) {
            return 3;
        }
        stats[10] = 0;
        return !func_L00_00772480(obj, 0, stats) ? 3 : 2;
    }
}
