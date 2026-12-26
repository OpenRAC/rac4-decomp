/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct OnlineSessionState {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} OnlineSessionState;
extern OnlineSessionState online_session_state;

typedef struct Player {
    u8 pad00[0xA];
    s8 busy;
    u8 pad0B[0x20];
    u8 rate;
} Player;

typedef struct Timer {
    s32 id;
    s32 pad04;
    s32 last;
    s32 kind;
} Timer;

typedef struct Stats {
    u8 pad000[0x580];
    s16 counts[10];
    u8 pad594[0x624 - 0x594];
    f32 accum[10];
} Stats;

extern Player *match_rules;
extern Timer score_nodes[];
extern Stats match_stats;

/* Adds the elapsed time of each held node to its team's total and turns every full interval, set
   in the match rules, into one point. */
void match_update_node_score(void) {
    Player *rules;
    f32 interval;
    s32 i;
    s16 q;
    s32 time;

    rules = match_rules;
    if (rules->busy != 0) {
        return;
    }
    interval = rules->rate;
    if (interval <= 0.0f) {
        return;
    }
    interval *= 1000.0f;
    for (i = 0; i < 16; i++) {
        if (score_nodes[i].id != -1 && score_nodes[i].kind != 10) {
            time = online_session_state.region20.words.f218;
            match_stats.accum[score_nodes[i].kind] += (f32)(time - score_nodes[i].last);
            score_nodes[i].last = time;
        }
    }
    for (i = 0; i < 10; i++) {
        if (interval < match_stats.accum[i]) {
            q = match_stats.accum[i] / interval;
            match_stats.counts[i] += q;
            match_stats.accum[i] -= q * interval;
        }
    }
}
