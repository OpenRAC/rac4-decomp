#include "pal/card_state_001719C8.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x24];
    s32 f24;
    u8 pad28[0xD4 - 0x28];
} StateRecord;

/* Returns the size of the patch file once the write is done, 0 when it failed and -1 while the card is busy. */
s32 memcard_get_patch_write_size(s32 *unused)
{
    const PalCardState *state = &memcard_state_pal[0];

    if (state->f1C4 < 3 && state->f1CC < 0) {
        if (state->f1D4 == 0) {
            const StateRecord *records = (const StateRecord *)state;
            return records[state->selectedRecord].f24;
        }
        return 0;
    }
    return -1;
}
