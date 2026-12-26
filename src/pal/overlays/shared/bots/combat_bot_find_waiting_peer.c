#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x4D6];
    s16 f4D6;
} CandidateState;

typedef struct {
    u8 pad00[0xAC];
    const void *state;
    u8 padB0[0xC];
    s16 id;
} Object;

typedef struct {
    const Object *items[16];
    s32 count;
} PointerList;

typedef struct {
    u8 pad00[0xD0];
    PointerList objects;
} Owner;

typedef struct {
    u8 pad00[0x410];
    const Owner *owner;
} State;

/* Look for another class 0x2570 object whose state field is zero. */
s32 combat_bot_find_waiting_peer(const Object *object)
{
    const State *state = object->state;
    const Owner *owner = state->owner;

    if (owner != NULL) {
        const PointerList *list = &owner->objects;
        s32 i;

        for (i = 0; i < list->count; i++) {
            const Object *other = list->items[i];
            const CandidateState *otherState;

            if (other == object || other->id != 0x2570) {
                continue;
            }
            otherState = other->state;
            if (otherState->f4D6 == 0) {
                return 1;
            }
        }
    }
    return 0;
}
