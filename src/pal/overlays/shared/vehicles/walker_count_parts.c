#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x2F1];
    u8 flags;
} LocalState;

typedef struct {
    u8 pad00[0xAC];
    LocalState *state;
} LocalEntity;

s32 walker_count_parts(const LocalEntity *entity)
{
    u8 flags = entity->state->flags;
    s32 count = 0;
    s32 index;

    for (index = 0; index < 6; ++index) {
        s32 next = count + 1;
        u32 mask = 1u << index;
        if ((flags & mask) != 0)
            count = next;
    }
    return count;
}
