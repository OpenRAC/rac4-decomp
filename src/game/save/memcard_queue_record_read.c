#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct State {
    u8 unknown0[0x1B0];
    s32 selected;
    u8 unknown1B4[0x18];
    s32 state;
    s32 pending;
    u8 unknown1D4[8];
    void *buffer;
} State;
typedef struct Record {
    u8 unknown0[0x24];
    u32 size;
} Record;
extern State memcard_state[];
extern void mem_clear_even_range(void *, u32);

/* Clears a buffer and, when the selected card's record fits in size bytes, queues memory card
   operation 0x26 to fill it; returns whether that operation is queued. */
s32 memcard_queue_record_read(void *buffer, u32 size)
{
    State *state;
    Record *record;
    s32 selected;
    mem_clear_even_range(buffer, size);
    state = memcard_state;
    selected = state->selected;
    if (selected == -1)
        return 0;
    record = (Record *)((u32)state + (u32)selected * 0xD4);
    if (size < record->size)
        return 0;
    if (state->state < 0) {
        state->pending = selected;
        state->state = 0x26;
    }
    state->buffer = buffer;
    return state->state == 0x26;
}
