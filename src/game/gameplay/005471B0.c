#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(u8 *);
    s32 (*f20)(u8 *);
} Type1;

typedef struct {
    u8 pad0[0x68];
    s32 f68;
} MatchStats;

extern s32 rand_below(s32 a0);
extern void team_scoreboard_set_target_forward(s32 a0);
extern u8 local_is_host[];
extern u8 *match_rules;
extern u8 *moby_array;
extern u8 *moby_list_end;
extern MatchStats match_stats[];

/* When the rules ask for it, counts the class 0x2075 mobys whose class handler reports 0 and
   reports the number; the host may also pick one of the flagged ones at random and reduce it. */
void func_005471B0(void) {
    u8 *candidates[16];
    s32 count;
    Type1 *hooks;
    u8 *moby;

    if (match_rules[0x23] == 0) {
        return;
    }
    if (local_is_host[0] != 0) {
        u8 **sel;
        u8 *p;
        s32 n;
        Type1 *t;
        if (match_stats[0].f68 & 1) {
            return;
        }
        n = 0;
        for (p = moby_array; p != moby_list_end; p += 0x100) {
            if (*(s16 *)(p + 0xBC) == 0x2075 && (*(u8 **)(p + 0xAC))[0x2DD] != 0) {
                candidates[n] = p;
                n++;
            }
        }
        if (n != 0) {
            sel = &candidates[rand_below(n)];
            if (*sel != 0) {
                t = class_vtable_get(0x2075, 0, 0x24);
                if (t != 0 && t->f1C != 0 && t->f1C(*sel) == 1) {
                    match_stats[0].f68--;
                    if (match_stats[0].f68 < 0) {
                        match_stats[0].f68 = 0;
                    }
                    team_scoreboard_set_target_forward(match_stats[0].f68);
                }
            }
        }
    }
    if (match_stats[0].f68 & 1) {
        return;
    }
    count = 0;
    hooks = class_vtable_get(0x2075, 0, 0x24);
    if (hooks != 0 && hooks->f20 != 0) {
        for (moby = moby_array; moby != moby_list_end; moby += 0x100) {
            if (*(s16 *)(moby + 0xBC) == 0x2075) {
                if (hooks->f20(moby) == 0) {
                    count++;
                }
            }
        }
    }
    match_stats[0].f68 = count;
    team_scoreboard_set_target_forward(count);
}
