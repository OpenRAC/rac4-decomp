#include "common.h"
#include "names/pal/levels.h"

typedef struct Entity Entity;

typedef struct {
    u8 pad000[0xD0];
    Entity *children[4];
    u8 pad0E0[0x214];
    Entity *legs;
    u8 pad2F8[0x28];
    s32 request;
    u8 pad324[0x34];
    Entity *shell;
} LocalState;

struct Entity {
    u8 pad00[0x30];
    u8 field30;
    u8 pad31;
    u16 field32;
    u8 pad34[0x78];
    LocalState *state;
};

/* Stores `request` at +0x320 of the walker data and copies the bytes at +0x30 and +0x32 of the
   moby to its legs moby and the legs' four child mobys, or to the shell when there are no legs.
   Returns 1. */
s32 walker_set_owner(Entity *moby, s32 request)
{
    LocalState *state = moby->state;
    Entity *primary = state->legs;
    Entity **slot;
    Entity *child;
    Entity *fallback;

    state->request = request;
    if (primary != NULL) {
        request = 3;
        primary->field30 = moby->field30;
        state->legs->field32 = moby->field32;
        slot = state->legs->state->children;
        do {
            child = *slot;
            --request;
            if (child != NULL)
                child->field32 = moby->field32;
            ++slot;
        } while (request >= 0);
    } else {
        fallback = state->shell;
        if (fallback != NULL)
            fallback->field32 = moby->field32;
    }
    return 1;
}
