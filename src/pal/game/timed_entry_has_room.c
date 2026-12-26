#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct CreditsState {
    u8 pad00[0x22];
    s16 entry_index;
    s16 position;
} CreditsState;

typedef struct Type2 {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0C[0x40];
} Type2;

typedef struct Type3 {
    Type2 entries[64];
    s32 count;
} Type3;

extern CreditsState credits_state;
extern Type3 timed_entries;

/* Reports whether the current entry of `timed_entries` can take the position `credits_state`.f24 + offset. */
s32 timed_entry_has_room(s32 offset, s32 *index, s32 *value) {
    *index = credits_state.entry_index;
    *value = credits_state.position + offset;
    if (*index >= 0 && *index < timed_entries.count) {
        return timed_entries.entries[*index].f04 + *value <= timed_entries.entries[*index].f08;
    }
    return 0;
}
