#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[8];
    s16 id;
    s32 value;
} Request;

typedef struct {
    u8 pad00[0x2C];
    Request *request;
} State;

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x76];
    const State *state;
} Object;

/* Returns the object's request, or NULL without a state or when flag 0x20 is clear. */
Request *moby_get_command_request(u8 *object)
{
    const Object *entry = (const Object *)object;
    const State *state;

    if (entry == NULL || (state = entry->state) == NULL) {
        return NULL;
    }
    if ((entry->flags & 0x20) == 0) {
        return NULL;
    }
    return state->request;
}
