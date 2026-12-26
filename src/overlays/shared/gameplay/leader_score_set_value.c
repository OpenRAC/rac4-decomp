#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8[5];
    s32 index;
    s32 f20;
    s32 values[4];
} LeaderScoreEntry;

extern void func_L00_00638070(s32 **a, s32 **b);
extern s8 leader_score_entries_changed[];
extern LeaderScoreEntry leader_score_entries[];

/* Picks slot 0 or 1 by matching the argument against two values, then starts that slot's record
   with the given index and value and clears its word at +4. */
void leader_score_set_value(s32 slot_key, s32 index, s32 value) {
    s32 *ptrs[2];

    func_L00_00638070(&ptrs[0], &ptrs[1]);
    if (*ptrs[0] == slot_key) {
        slot_key = 0;
    } else if (*ptrs[1] == slot_key) {
        slot_key = 1;
    }
    leader_score_entries_changed[0] = 1;
    leader_score_entries[slot_key].index = index;
    leader_score_entries[slot_key].f20 = -1;
    leader_score_entries[slot_key].values[index] = value;
    leader_score_entries[slot_key].f4 = 0;
}
