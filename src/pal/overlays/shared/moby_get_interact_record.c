#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x2C];
    u8 *data;
} State;

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x76];
    const State *state;
} Object;

/* Return the object's data only when the corresponding flag is set. */
u8 *moby_get_interact_record(const u8 *object)
{
    const Object *entry = (const Object *)object;
    const State *state;

    if (entry == NULL || (state = entry->state) == NULL) {
        return NULL;
    }
    if ((entry->flags & 0x20) == 0) {
        return NULL;
    }
    return state->data;
}
