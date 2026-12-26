#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[8];
    s32 f08;
    u8 pad0C[4];
    s32 f10;
    u8 pad14[0x1B0 - 0x14];
    s32 selectedRecord;
    u8 pad1B4[0x10];
    s32 f1C4;
    s32 f1C8;
    s32 pending_request;
    s32 f1D0;
    s32 last_result;
    u8 pad1D8[0x1E4 - 0x1D8];
    s32 f1E4;
} PalCardState;

extern PalCardState memcard_state[];

typedef struct {
    u8 pad00[0x24];
    s32 f24;
    u8 pad28[0xD4 - 0x28];
} StateRecord;

/* Returns the size of the patch file once the write is done, 0 when it failed and -1 while the card is busy. */
s32 memcard_get_patch_write_size(s32 *unused)
{
    const PalCardState *state = &memcard_state[0];

    if (state->f1C4 < 3 && state->pending_request < 0) {
        if (state->last_result == 0) {
            const StateRecord *records = (const StateRecord *)state;
            return records[state->selectedRecord].f24;
        }
        return 0;
    }
    return -1;
}
