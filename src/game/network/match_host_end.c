#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_send_app(s32 kind, void *obj, s32 c, s32 e, s32 f, s32 g);
extern s32 match_state_dme_message_type[];

typedef struct { s16 x[9]; } Rec;
typedef struct { s32 x[5]; } FiveWords;
typedef struct { s16 units[10]; } Name;
typedef struct { s16 x[5]; } FiveHalves;
typedef struct { s32 x[10]; } TenWords;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 p9[3];
    u8 fC;
    u8 pD[3];
    s32 f10, f14;
    u8 p18[0xA8 - 0x18];
    Rec rec[4][10];
    u8 p378[0x580 - 0x378];
    Name name;
} MatchStats;

typedef struct {
    TenWords a;
    FiveWords c[12];
    FiveHalves d[6];
    TenWords e;
    TenWords p17C;
    TenWords f;
    FiveWords g;
    FiveWords tail[2];
} MatchStatTables;

typedef struct {
    u8 p0[8];
    s32 connection;
    u8 pC[0x194 - 0xC];
    u8 f194;
    u8 p195[0x218 - 0x195];
    s32 time_ms;
    u8 p21C[0x250 - 0x21C];
    u8 f250;
    u8 p251[7];
    s32 f258;
    u8 p25C[0x7F8 - 0x25C];
    u8 f7F8;
} OnlineSessionState;

typedef struct {
    u8 id;
    u8 p1[3];
    s32 time_limit_ms;
    s32 start_time;
    u8 fC;
    u8 match_team_count;
    Name name;
    u8 f22[8];
    u8 p2A[2];
    s32 winning_team;
    s32 winning_player;
    s32 end_time;
    Rec rec[4][10];
    TenWords a;
    FiveWords c[12];
    FiveHalves d[6];
    TenWords e;
    TenWords f;
    FiveWords g;
    FiveWords tail[2];
} MatchStateMessage;

extern MatchStats match_stats;
extern MatchStatTables match_stat_tables;
extern OnlineSessionState online_session_state;

extern void match_finish(s32, s32);

/* On the host, sends the final match record with the reason the match ended to the clients and
   then ends the match. */
void match_host_end(s32 reason) {
    MatchStateMessage buf;
    Rec (*s)[10];
    s32 i;

    if (!online_session_state.f250)
        return;
    buf.id = reason;
    buf.fC = 0x82;
    buf.match_team_count = match_stats.fC;
    buf.time_limit_ms = match_stats.f0;
    buf.start_time = match_stats.f4;
    buf.winning_team = match_stats.f10;
    buf.winning_player = match_stats.f14;
    buf.end_time = online_session_state.time_ms;
    buf.name = match_stats.name;
    s = match_stats.rec;
    for (i = 0; i < 9; i++) {
        buf.rec[0][i] = s[0][i];
        buf.rec[1][i] = s[1][i];
        buf.rec[2][i] = s[2][i];
        buf.rec[3][i] = s[3][i];
    }
    buf.a = match_stat_tables.a;
    buf.c[0] = match_stat_tables.c[0];
    buf.c[1] = match_stat_tables.c[1];
    buf.c[2] = match_stat_tables.c[2];
    buf.c[3] = match_stat_tables.c[3];
    buf.c[4] = match_stat_tables.c[4];
    buf.c[5] = match_stat_tables.c[5];
    buf.c[6] = match_stat_tables.c[6];
    buf.c[7] = match_stat_tables.c[7];
    buf.c[8] = match_stat_tables.c[8];
    buf.c[9] = match_stat_tables.c[9];
    buf.c[10] = match_stat_tables.c[10];
    buf.c[11] = match_stat_tables.c[11];
    buf.d[0] = match_stat_tables.d[0];
    buf.d[1] = match_stat_tables.d[1];
    buf.d[2] = match_stat_tables.d[2];
    buf.d[3] = match_stat_tables.d[3];
    buf.d[4] = match_stat_tables.d[4];
    buf.d[5] = match_stat_tables.d[5];
    buf.e = match_stat_tables.e;
    buf.f = match_stat_tables.f;
    buf.g = match_stat_tables.g;
    buf.tail[0] = match_stat_tables.tail[0];
    buf.tail[1] = match_stat_tables.tail[1];
    if (online_session_state.f258 == 0) {
        dme_send_app(online_session_state.f7F8 | 0x40, (void *)online_session_state.connection, -1, match_state_dme_message_type[0], 0x4E8, (s32)&buf);
    }
    match_finish(reason, online_session_state.time_ms);
}
