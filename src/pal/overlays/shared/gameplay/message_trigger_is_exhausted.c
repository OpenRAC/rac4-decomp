#include "pal/object_data.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x50];
    s32 slots[4];
    u8 pad60[0x2C];
    u8 flags[4];
} SlotState;

/* Check that every populated slot has its corresponding byte set. */
s32 message_trigger_is_exhausted(PalObject *object)
{
    SlotState *state = (SlotState *)object->data;
    s32 i = 0;
    s32 empty = -1;
    u8 *flags = state->flags;
    s32 *slot = state->slots;

    do {
        if (*slot != empty && flags[i] == 0) {
            return 0;
        }
        i++;
        slot++;
    } while (i < 4);
    return 1;
}
