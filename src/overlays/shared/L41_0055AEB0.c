#include "common.h"
#include "names/level_41.h"

typedef struct LeaderScoreEntry {
    u8 pad0[0x30];
    s32 third_value;
} LeaderScoreEntry;

extern void func_L00_00638070();
extern u8 leader_score_entries_changed[];
extern LeaderScoreEntry leader_score_entries[];

// Map the id to slot 0 or 1 by the two fetched pointers, then store the value into that slot and flag a change.
void func_L41_0055AEB0(s32 id, s32 value) {
    s32 *p[2];

    func_L00_00638070(&p[0], &p[1]);
    if (*p[0] == id) {
        id = 0;
    } else if (*p[1] == id) {
        id = 1;
    }
    if (leader_score_entries[id].third_value != value) {
        leader_score_entries[id].third_value = value;
        leader_score_entries_changed[0] = 1;
    }
}
