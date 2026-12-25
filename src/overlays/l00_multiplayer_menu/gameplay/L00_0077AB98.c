/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern Type4 online_session_state;

typedef struct Slot {
    u8 x0[0x10];
} Slot;

typedef struct Roster {
    u8 pad0[0x410];
    Slot slot[0x3B];
    s32 team[10];
    s32 rank[10];
} Roster;

extern Roster match_results;

s32 func_L00_0077AB20(s32 i);
s32 mp_slot_team(s32 i);
f32 func_L00_0077A9E0(s32 ta, s32 tb, f32 a, f32 b);
f32 func_L00_0077A8C0(f32 x, f32 lo, f32 hi);

/* Returns a player slot's new rating after the match: the old one plus the average rating change
   against each opponent, limited to the maximum at +0x166C. Returns 0 for an unused slot. */
f32 func_L00_0077AB98(s32 slot) {
    f32 delta;
    f32 opponents;
    f32 rating;
    s32 i;
    f32 change;
    f32 result;
    u8 *g;

    if (match_results.slot[slot].x0[0] != 0) {
    delta = 0.0f;
    opponents = delta;
    rating = match_results.rank[slot];
    for (i = 0; i < 10; i++) {
        if (slot == i || func_L00_0077AB20(i) == 0) {
            continue;
        }
        if (mp_slot_team(slot) != mp_slot_team(i)) {
            opponents += 1.0f;
        }
    }
    for (i = 0; i < 10; i++) {
        if (slot == i || func_L00_0077AB20(i) == 0) {
            continue;
        }
        if (mp_slot_team(slot) == mp_slot_team(i)) {
            continue;
        }
        change = func_L00_0077A9E0(match_results.team[slot], match_results.team[i], match_results.rank[slot], match_results.rank[i]);
        delta += change / opponents;
    }
    g = (u8 *)&online_session_state;
    result = func_L00_0077A8C0(rating + delta, 0.0f, *(f32 *)(g + 0x166C));
    } else {
        result = 0.0f;
    }
    return result;
}
