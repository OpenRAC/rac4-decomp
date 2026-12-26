#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_send_app(s32 kind, void *obj, s32 c, s32 e, s32 f, s32 g);
extern s32 match_state_dme_message_type_short[];

typedef struct { s16 x[9]; } Rec;
typedef struct { s32 x[5]; } FiveWords;
typedef struct { s16 x[5]; } FiveHalves;
typedef struct { s32 x[10]; } TenWords;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 p9[3];
    u8 fC;
    u8 pD[0xA8 - 0xD];
    Rec rec[4][10];
} MatchStats;

typedef struct {
    u8 b;
    u8 p1[3];
} Type2;

typedef struct {
    TenWords a;
    FiveWords c[12];
    FiveHalves d[6];
    TenWords e;
    TenWords p17C;
    TenWords f;
    FiveWords g;
    u8 p1E0[0x100];
    Type2 *f2E0;
} MatchStatTables;

typedef struct {
    u8 p0[8];
    s32 connection;
    u8 pC[0x194 - 0xC];
    u8 f194;
    u8 p195[0x258 - 0x195];
    s32 f258;
    u8 p25C[0x7F8 - 0x25C];
    u8 f7F8;
} OnlineSessionState;

typedef struct {
    u8 p0[4];
    s32 time_limit_ms;
    s32 start_time;
    u8 state;
    u8 match_team_count;
    u8 pE[0x22 - 0xE];
    u8 f22[8];
    u8 p2A[2];
    s32 winning_team;
    s32 winning_player;
    s32 f34;
    Rec rec[4][10];
    TenWords a;
    FiveWords c[12];
    FiveHalves d[6];
    TenWords e;
    TenWords f;
    FiveWords g;
    u8 p4C0[0x4E8 - 0x4C0];
} MatchStateMessage;

extern MatchStats match_stats_short;
extern MatchStatTables match_stat_tables_short;
extern OnlineSessionState online_session_state;

/* When this console is the host, packs the match counters and result tables into a 0x4E8-byte
   block and sends it to a client (-1 for all). */
void match_send_state(s32 client) {
    MatchStateMessage buf;
    Rec (*s)[10];
    s32 i;

    buf.winning_team = -1;
    buf.state = match_stats_short.f8;
    buf.match_team_count = match_stats_short.fC;
    buf.time_limit_ms = match_stats_short.f0;
    buf.start_time = match_stats_short.f4;
    buf.winning_player = -1;
    online_session_state.f194 = 0;
    buf.f34 = 0;
    s = match_stats_short.rec;
    for (i = 0; i < 9; i++) {
        buf.rec[0][i] = s[0][i];
        buf.rec[1][i] = s[1][i];
        buf.rec[2][i] = s[2][i];
        buf.rec[3][i] = s[3][i];
    }
    buf.a = match_stat_tables_short.a;
    buf.c[0] = match_stat_tables_short.c[0];
    buf.c[1] = match_stat_tables_short.c[1];
    buf.c[2] = match_stat_tables_short.c[2];
    buf.c[3] = match_stat_tables_short.c[3];
    buf.c[4] = match_stat_tables_short.c[4];
    buf.c[5] = match_stat_tables_short.c[5];
    buf.c[6] = match_stat_tables_short.c[6];
    buf.c[7] = match_stat_tables_short.c[7];
    buf.c[8] = match_stat_tables_short.c[8];
    buf.c[9] = match_stat_tables_short.c[9];
    buf.c[10] = match_stat_tables_short.c[10];
    buf.c[11] = match_stat_tables_short.c[11];
    buf.d[0] = match_stat_tables_short.d[0];
    buf.d[1] = match_stat_tables_short.d[1];
    buf.d[2] = match_stat_tables_short.d[2];
    buf.d[3] = match_stat_tables_short.d[3];
    buf.d[4] = match_stat_tables_short.d[4];
    buf.d[5] = match_stat_tables_short.d[5];
    buf.e = match_stat_tables_short.e;
    buf.f = match_stat_tables_short.f;
    buf.g = match_stat_tables_short.g;
    for (i = 0; i < 8; i++) {
        buf.f22[i] = match_stat_tables_short.f2E0[i + 0x20].b;
    }
    if (online_session_state.f258 == 0) {
        dme_send_app(online_session_state.f7F8 | 0x40, (void *)online_session_state.connection, client, match_state_dme_message_type_short[0], 0x4E8, (s32)&buf);
    }
}
