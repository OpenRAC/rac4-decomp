#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct LeaderScoreEntry {
    u8 pad0[0x1C];
    s32 selected_row;
    s32 f20;
    s32 row_marks[4];
} LeaderScoreEntry;

extern void func_L00_00638070(s32 **a, s32 **b);
extern s8 leader_score_entries_changed[];
extern LeaderScoreEntry leader_score_entries[];

// Find which of the two returned slots holds id, flag `leader_score_entries_changed` and clear that row's current entry.
void leader_score_clear_selected_mark(s32 id)
{
    s32 *slots[2];

    func_L00_00638070(&slots[0], &slots[1]);
    if (*slots[0] == id) {
        id = 0;
    } else if (*slots[1] == id) {
        id = 1;
    }
    leader_score_entries[id].row_marks[leader_score_entries[id].selected_row] = 0;
    leader_score_entries[id].selected_row = -1;
    leader_score_entries_changed[0] = 1;
}
