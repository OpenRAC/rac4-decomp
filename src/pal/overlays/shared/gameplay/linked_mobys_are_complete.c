#include "pal/l01_0046DD08.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xBC];
    s16 object_class;
} Entry;

typedef struct {
    u8 pad00[0x6C];
    Entry *entries[8];
    s32 count;
} State;

typedef struct {
    u8 pad00[0xAC];
    State *state;
} Object;

/* Reject if any linked object returns a value below 1.0. */
s32 linked_mobys_are_complete(Object *object)
{
    State *state = object->state;
    s32 i = 0;

    while (i < state->count) {
        const PalObjectQueryCallbacks *callbacks = class_vtable_get(state->entries[i]->object_class, 5, 16);
        if (callbacks->value(state->entries[i]) < 1.0f)
            return 0;
        ++i;
    }
    return 1;
}
