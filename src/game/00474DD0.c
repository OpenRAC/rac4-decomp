#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 flags;
    u8 pad28[0x18];
} Entry;

typedef struct {
    u8 pad0[0x2C];
    u8 entry;
} Owner;

extern Entry D_002397C0[];

/* The entry of an owner when it has one of the flags; else none, and the owner forgets it unless keep is set. */
Entry *func_00474DD0(Owner *owner, s32 flags, s32 keep) {
    Entry *entry = &D_002397C0[owner->entry];

    if (entry->flags & flags) {
        return entry;
    }
    if (!keep) {
        owner->entry = 0xFF;
    }
    return NULL;
}
