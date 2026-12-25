#include "common.h"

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

/* Return the object's request only when the corresponding flag is set. */
Request *func_0047C950(u8 *object)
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
