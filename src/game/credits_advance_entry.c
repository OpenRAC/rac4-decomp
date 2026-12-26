/* cflags: */
/* C from the PAL source src/pal/game/credits_advance_entry.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 D_002214D0;

typedef struct {
    char pad0[0x22];
    s16 entry_index;
    char pad24[0x4];
    s16 state;
    char pad2A[0x2];
    s32 f2C;
    s32 f30;
    s32 f34;
    char pad38[0x340];
    s32 f378;
    s32 f37C;
} CreditsState;

typedef struct {
    char pad0[0x18];
    s32 kind;
    s32 index;
    char pad20[0x28];
    s32 direct_value;
} TimedEntry;

typedef struct {
    TimedEntry entries[64];
    s32 entry_count;
} TimedEntryTable;

extern CreditsState credits_state;
extern TimedEntryTable timed_entries;
extern s32 credits_voice_stream_handle;
extern s32 func_00446B68(void);
extern s32 voice_stream_stop(void *manager, u32 id, f32 duration);

/* Steps to the next entry; its value is stored directly for kind 0, as base plus stride times (index - 1) for
 * kinds 1 and 2. The last entry starts a fade-out over 8.5; when no entry remains the state becomes 7. */
void credits_advance_entry(void) {
    s32 kind;

    if (func_00446B68() != 0) {
        kind = timed_entries.entries[credits_state.entry_index].kind;
        if (kind == 0) {
            credits_state.f2C = timed_entries.entries[credits_state.entry_index].direct_value;
        } else if (kind >= 0) {
            if (kind < 3) {
                credits_state.f2C = credits_state.f37C + credits_state.f378 * (timed_entries.entries[credits_state.entry_index].index - 1);
            }
        }
        credits_state.f30 = credits_state.f2C;
        if (credits_state.entry_index >= timed_entries.entry_count - 1) {
            voice_stream_stop(&D_002214D0, credits_voice_stream_handle, 8.5f);
        }
    } else {
        credits_state.state = 7;
    }
    credits_state.f34++;
}
