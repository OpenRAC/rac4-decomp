#include "common.h"

#include "pal/profile_001721E0.h"
#include "pal/global_00222894.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 time;
    u8 pad4[8];
    s32 count;
    u8 pad10[0x54];
    s32 paused;
    u8 pad68[0x58A - 0x68];
    u8 first[10], second[10], third[10], blocked[10];
    u8 pad5B2[2];
    f32 points[10];
    s16 rate[10];
    u8 value[10];
} Board;

typedef struct {
    u8 pad0[12];
    s32 (*check)(void);
    void (*update)(void);
} Methods;

extern Board match_player_stats_l41;
extern u8 *moby_array_scan_end_l41;
extern u8 *match_rules;
extern void match_state_init(s32, u8 *, u8 *, u8 *);
extern Methods *class_vtable_get(s32, s32, s32);
extern void mp_match_run_frame(void);

static inline Type4 *profile(void)
{
    return &online_session_state_pal;
}

/* Clears the score area and starts the match clock; no time limit gives -1. */
static inline void start(u8 *moby)
{
    s32 time = *(s8 *)(match_rules + 0x18) * 60000;
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (time <= 0) time = -1;
    match_state_init(time, vars, vars + 0x1A8, vars + 0x1F8);
    moby[0x20] = 1;
    moby[0x30] = 255;
}

/* Sets up the hold match on the first frame, then advances each player hold timer. Both branches of the
   f258 test start the match in the same way on PAL; the disc keeps the load of f258. */
void tower_hold_timers_update(u8 *moby)
{
    s32 i;
    if (*(s16 *)((u8 *)profile() + 0x63C)) {
        match_player_stats_l41.time = -1;
    }
    if (moby[0x20] == 0) {
        u8 *p;
        for (p = D_00222894; p < moby_array_scan_end_l41; p += 0x100) {
            if (*(s16 *)(p + 0xBC) == 0x2566) {
                p[0x64] = 0;
                p[0x65] = 0;
            }
        }
        if (*(s32 *)((u8 *)profile() + 0x258) > 0) {
            start(moby);
        } else {
            start(moby);
        }
        return;
    }
    if (!match_player_stats_l41.paused) {
        for (i = 0; i < match_player_stats_l41.count; i++) {
            if ((match_player_stats_l41.points[i] < 60.0f || *(s8 *)(match_rules + 0x28)) &&
                !match_player_stats_l41.blocked[i]) {
                if (!match_player_stats_l41.second[i]) {
                    if (!match_rules[0x28]) {
                        if (match_player_stats_l41.value[i] >= 1)
                            match_player_stats_l41.points[i] += match_player_stats_l41.rate[i] * 0.020000001f;
                        else match_player_stats_l41.points[i] = 0.0f;
                    } else {
                        if (match_player_stats_l41.value[i] >= 1) match_player_stats_l41.points[i] = 60.0f;
                        else match_player_stats_l41.points[i] = 0.0f;
                    }
                } else if (!match_player_stats_l41.third[i]) {
                    if (!match_rules[0x28]) {
                        if (match_player_stats_l41.value[i] >= 2)
                            match_player_stats_l41.points[i] += match_player_stats_l41.rate[i] * 0.020000001f;
                        else match_player_stats_l41.points[i] = 0.0f;
                    } else {
                        if (match_player_stats_l41.value[i] >= 2) match_player_stats_l41.points[i] = 60.0f;
                        else match_player_stats_l41.points[i] = 0.0f;
                    }
                } else {
                    if (!match_rules[0x28]) {
                        if (match_player_stats_l41.value[i] >= 5)
                            match_player_stats_l41.points[i] += match_player_stats_l41.rate[i] * 0.020000001f;
                        else match_player_stats_l41.points[i] = 0.0f;
                    } else {
                        if (match_player_stats_l41.value[i] >= 5) match_player_stats_l41.points[i] = 60.0f;
                        else match_player_stats_l41.points[i] = 0.0f;
                    }
                }
            }
            if (match_player_stats_l41.points[i] >= 60.0f) match_player_stats_l41.points[i] = 60.0f;
        }
        if (profile()->pad22C[0x250 - 0x22C] && *(s8 *)(match_rules + 0x23)) {
            Methods *m = class_vtable_get(0x2075, 0, 0x24);
            if (m && m->check && m->update && m->check() <= 0) m->update();
        }
    }
    mp_match_run_frame();
}
