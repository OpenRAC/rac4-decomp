#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct CreditsState {
    u8 pad0[0x22];
    s16 entry_index;
    s16 position;
} CreditsState;

typedef struct TimedEntry {
    u8 pad0[4];
    s32 unk4;
    s32 unk8;
    u8 padC[0x40];
} TimedEntry;

typedef struct S4469E8_B {
    TimedEntry items[0x40];
    s32 count;
} S4469E8_B;

extern CreditsState credits_state;
extern S4469E8_B timed_entries;

/* Writes the selected entry index and the position advance past the current offset to the two
   outputs, and returns whether the entry word at +4 plus that position is at most its word at
   +8. Returns 0 for an index outside the table. */
s32 timed_entry_has_room(s32 advance, s32 *index_out, s32 *position_out) {
    s32 idx;
    s32 val;

    *index_out = credits_state.entry_index;
    val = credits_state.position + advance;
    *position_out = val;
    idx = *index_out;
    if (idx >= 0 && idx < timed_entries.count) {
        return timed_entries.items[idx].unk4 + val <= timed_entries.items[idx].unk8;
    }
    return 0;
}
