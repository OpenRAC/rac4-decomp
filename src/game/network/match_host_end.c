#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_send_app(s32 kind, void *obj, s32 c, s32 e, s32 f, s32 g);
extern s32 D_0021210C[];

typedef struct { s16 x[9]; } Rec;
typedef struct { s32 x[5]; } T20;
typedef struct { s16 units[10]; } Name;
typedef struct { s16 x[5]; } T10;
typedef struct { s32 x[10]; } T40;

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
} Type1;

typedef struct {
    T40 a;
    T20 c[12];
    T10 d[6];
    T40 e;
    T40 p17C;
    T40 f;
    T20 g;
    T20 tail[2];
} Type3;

typedef struct {
    u8 p0[8];
    s32 f8;
    u8 pC[0x194 - 0xC];
    u8 f194;
    u8 p195[0x218 - 0x195];
    s32 f218;
    u8 p21C[0x250 - 0x21C];
    u8 f250;
    u8 p251[7];
    s32 f258;
    u8 p25C[0x7F8 - 0x25C];
    u8 f7F8;
} Type4;

typedef struct {
    u8 id;
    u8 p1[3];
    s32 f4;
    s32 f8;
    u8 fC;
    u8 fD;
    Name name;
    u8 f22[8];
    u8 p2A[2];
    s32 f2C;
    s32 f30;
    s32 f34;
    Rec rec[4][10];
    T40 a;
    T20 c[12];
    T10 d[6];
    T40 e;
    T40 f;
    T20 g;
    T20 tail[2];
} Type5;

extern Type1 match_stats;
extern Type3 match_stat_tables;
extern Type4 online_session_state;

extern void match_finish(s32, s32);

/* On the host, sends the final match record with the reason the match ended to the clients and
   then ends the match. */
void match_host_end(s32 reason) {
    Type5 buf;
    Rec (*s)[10];
    s32 i;

    if (!online_session_state.f250)
        return;
    buf.id = reason;
    buf.fC = 0x82;
    buf.fD = match_stats.fC;
    buf.f4 = match_stats.f0;
    buf.f8 = match_stats.f4;
    buf.f2C = match_stats.f10;
    buf.f30 = match_stats.f14;
    buf.f34 = online_session_state.f218;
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
        dme_send_app(online_session_state.f7F8 | 0x40, (void *)online_session_state.f8, -1, D_0021210C[0], 0x4E8, (s32)&buf);
    }
    match_finish(reason, online_session_state.f218);
}
