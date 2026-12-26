#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x18E];
    s16 head;
    s32 count;
    u8 pad194[0x4C];
    s32 samples[30];
} History;

extern History main_pad;

/* Scan recent samples, optionally reporting the age of the first matching mask. */
s32 pad_pressed_within(s32 mask, s32 depth, s32 *ordinal, History *record)
{
    s32 counter;
    s32 *samples;

    if (record == NULL) {
        record = &main_pad;
    }
    if (record->count < depth) {
        depth = record->count;
    }
    depth++;
    for (counter = 1; counter < depth; counter++) {
        s32 index = (record->head - counter + 30) % 30;
        s32 *sample;

        samples = record->samples;
        sample = &samples[index];
        if ((*sample & mask) != 0) {
            if (ordinal != NULL) {
                *ordinal = counter - 1;
            }
            return *sample & mask;
        }
    }
    return 0;
}
