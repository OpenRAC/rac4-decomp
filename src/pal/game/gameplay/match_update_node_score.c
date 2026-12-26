/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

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
    Player *pl;
    f32 unit;
    s32 i;
    s16 q;
    s32 now;

    pl = match_rules;
    if (pl->busy != 0) {
        return;
    }
    unit = pl->rate;
    if (unit <= 0.0f) {
        return;
    }
    unit *= 1000.0f;
    for (i = 0; i < 16; i++) {
        if (score_nodes[i].id != -1 && score_nodes[i].kind != 10) {
            now = online_session_state_pal.region20.words.f218;
            match_stats.accum[score_nodes[i].kind] += (f32)(now - score_nodes[i].last);
            score_nodes[i].last = now;
        }
    }
    for (i = 0; i < 10; i++) {
        if (unit < match_stats.accum[i]) {
            q = match_stats.accum[i] / unit;
            match_stats.counts[i] += q;
            match_stats.accum[i] -= q * unit;
        }
    }
}
