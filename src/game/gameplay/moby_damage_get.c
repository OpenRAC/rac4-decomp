#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x24];
    s32 flags;
    u8 pad28[0x18];
} Entry;

typedef struct {
    u8 pad0[0x2C];
    u8 entry;
} DamagedMoby;

extern Entry damage_queue[];

/* The entry of an owner when it has one of the flags; else none, and the owner forgets it unless keep is set. */
Entry *moby_damage_get(DamagedMoby *owner, s32 flags, s32 keep) {
    Entry *entry = &damage_queue[owner->entry];

    if (entry->flags & flags) {
        return entry;
    }
    if (!keep) {
        owner->entry = 0xFF;
    }
    return NULL;
}
