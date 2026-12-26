/* cflags: -mvu0-use-vf0-vf14 */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} Slot;

typedef struct {
    u8 pad0[0x38];
    s32 f38[8];
    s32 f58[8];
    s32 f78;
    s32 f7C;
    s32 f80[8];
    s32 fA0[8];
    s32 fC0[8];
    s32 fE0[8];
    u8 pad100[0x60];
    s32 f160;
} Team;

typedef struct {
    s32 f0[64];
    u8 pad100[4];
    s32 f104;
    s32 f108;
} Spawns;

typedef struct {
    s32 time_limit_ms;
    s32 start_time;
    u8 pad8[4];
    s32 match_team_count;
    s32 winning_team;
    s32 winning_player;
    s32 f18;
    s32 kill_feed_count;
        struct {
        u8 pad0[0xC];
        s32 fC;
        u8 pad10[4];
    } kill_feed_lines[3];
    s32 f5C;
    s32 f60;
    s32 end_time;
    s32 objective_count;
    s32 hero_count;
    s32 present_team_count;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80[10];
    s16 weapon_kills[10][9];
    s16 weapon_deaths[10][9];
    s16 f210[10][9];
    s16 f2C4[10][9];
    s32 f378[10];
    s16 f3A0[10];
    s16 f3B4[10];
    s16 f3C8[10];
    s16 f3DC[10];
    s16 f3F0[10];
    s16 f404[10];
    s16 kills[10];
    s16 deaths[10];
    s16 suicides[10];
    s16 f454[10];
    s16 f468[10];
    s16 f47C[10];
    u8 f490[10];
    u8 f49A[10];
    u8 f4A4[10];
    u8 f4AE[10];
    u8 f4B8[10];
    u8 f4C2[10];
    s32 shown_hill_time[10];
    s32 hill_time[10];
    s32 f51C[10];
    s16 f544[10];
    s16 f558[10];
    s16 f56C[10];
    s16 node_points[10];
    u8 f594[10];
    u8 f59E[10];
    u8 f5A8[10];
    s32 f5B4[10];
    s16 f5DC[10];
    u8 captured_count[10];
    s32 f5FC[10];
    s32 f624[10];
    u8 capture_count[10];
    u8 pad656[2];
    Team *f658;
    s32 f65C;
    Spawns *spawns;
} Table;

typedef struct {
    u8 pad0[0x190];
    u8 f190;
} Net;

extern Table match_player_stats;
extern s32 D_002234B8;
extern u8 *moby_array_start;
extern u8 *moby_array_end;
extern Net online_session_state;
extern s32 current_level;

extern void func_L41_0061F7F0(void);
extern void func_L41_00625590(void);
extern void hill_hold_timers_reset(void);
extern void func_L41_00625DE0(void);
extern void func_L41_00625FE0(void);

/* Sets up the multiplayer match state: clears the score table, counts the players and vehicles and picks the number of spawn points. */
void match_state_init(s32 time_limit, Team *team, s32 scores, Spawns *spawns) {
    s32 min_candidates, third;
    u8 *moby;

    match_player_stats.time_limit_ms = time_limit;
    match_player_stats.start_time = -1;
    match_player_stats.kill_feed_count = 0;
    match_player_stats.f5C = 0;
    match_player_stats.f60 = 0;
    match_player_stats.match_team_count = 0;
    match_player_stats.winning_team = -1;
    match_player_stats.winning_player = -1;
    match_player_stats.f18 = 0;
    match_player_stats.end_time = 0;
    match_player_stats.objective_count = 0;
    match_player_stats.hero_count = 0;
    match_player_stats.present_team_count = 0;
    D_002234B8 = 0;
    {
        s32 i;

        for (i = 0; i < 3; i++)
            match_player_stats.kill_feed_lines[i].fC = 0;
    }
    {
        s32 i;

        for (i = 0; i < 8; i++) {
            if (team->f58[i] != -1)
                match_player_stats.objective_count++;
        }
    }
    if (match_player_stats.objective_count <= 0) {
        match_player_stats.objective_count = 0;
        for (moby = moby_array_start; moby != moby_array_end; moby += 0x100) {
            if (*(s16 *)(moby + 0xBC) == 0x2075)
                match_player_stats.objective_count++;
        }
    }
    {
        s32 i;

        for (i = 0; i < 10; i++) {
            match_player_stats.f80[i] = -1;
            match_player_stats.node_points[i] = 0;
            match_player_stats.f594[i] = 0;
            match_player_stats.f59E[i] = 0;
            match_player_stats.f5A8[i] = 0;
            match_player_stats.f5B4[i] = 0;
            match_player_stats.f5DC[i] = 0;
            match_player_stats.captured_count[i] = 0;
            match_player_stats.f5FC[i] = 0;
            match_player_stats.f624[i] = 0;
            match_player_stats.capture_count[i] = 0;
        }
    }
    {
        s32 i, j;

        for (i = 0; i < 10; i++) {
            for (j = 0; j < 9; j++) {
                match_player_stats.weapon_kills[i][j] = 0;
                match_player_stats.weapon_deaths[i][j] = 0;
                match_player_stats.f210[i][j] = 0;
                match_player_stats.f2C4[i][j] = 0;
            }
            match_player_stats.f378[i] = 0;
            match_player_stats.f3A0[i] = 0;
            match_player_stats.f3B4[i] = 0;
            match_player_stats.f3C8[i] = 0;
            match_player_stats.f3DC[i] = 0;
            match_player_stats.f3F0[i] = 0;
            match_player_stats.f404[i] = 0;
            match_player_stats.kills[i] = 0;
            match_player_stats.deaths[i] = 0;
            match_player_stats.suicides[i] = 0;
            match_player_stats.f454[i] = 0;
            match_player_stats.f468[i] = 0;
            match_player_stats.f47C[i] = 0;
            match_player_stats.f490[i] = 0;
            match_player_stats.f49A[i] = 0;
            match_player_stats.f4A4[i] = 0;
            match_player_stats.f4AE[i] = 0;
            match_player_stats.f4B8[i] = 0;
            match_player_stats.f4C2[i] = 0;
            match_player_stats.shown_hill_time[i] = 0;
            match_player_stats.hill_time[i] = 0;
            match_player_stats.f51C[i] = 0;
            match_player_stats.f544[i] = 0;
            match_player_stats.f558[i] = 0;
            match_player_stats.f56C[i] = 0;
        }
    }
    online_session_state.f190 = 0;
    match_player_stats.f658 = team;
    match_player_stats.f65C = scores;
    match_player_stats.f74 = 0;
    match_player_stats.spawns = spawns;
    match_player_stats.f78 = 0;
    match_player_stats.f7C = 0;
    {
        s32 i;

        for (i = 0; i < 8; i++) {
            match_player_stats.f658->f80[i] = 6;
            match_player_stats.f658->fA0[i] = -1;
            match_player_stats.f658->fE0[i] = 100;
            if (match_player_stats.f658->f38[i] != -1)
                match_player_stats.f658->f160++;
        }
    }
    match_player_stats.f658->f80[match_player_stats.f658->f78] = 0;
    match_player_stats.f658->fC0[match_player_stats.f658->f78] = 0;
    match_player_stats.f658->fE0[match_player_stats.f658->f78] = 100;
    match_player_stats.f658->f80[match_player_stats.f658->f7C] = 1;
    match_player_stats.f658->fC0[match_player_stats.f658->f7C] = 1;
    match_player_stats.f658->fE0[match_player_stats.f658->f7C] = 100;
    match_player_stats.spawns->f104 = 0;
    min_candidates = 8;
    if (match_player_stats.spawns->f108 <= min_candidates) {
        s32 i, n = 0;

        for (i = 0; i < 64; i++) {
            if (match_player_stats.spawns->f0[i] != -1)
                n++;
        }
        if ((u32)(current_level - 0x29) <= 0xE)
            min_candidates = 4;
        third = (s32)((f32)n * 0.33f);
        if (third >= min_candidates)
            min_candidates = third;
        match_player_stats.spawns->f108 = min_candidates;
    }
    func_L41_0061F7F0();
    func_L41_00625590();
    hill_hold_timers_reset();
    func_L41_00625DE0();
    func_L41_00625FE0();
}
