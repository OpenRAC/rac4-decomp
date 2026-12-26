#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x1E];
    u8 flags;
    u8 pad1F;
} TieInstance;

typedef struct {
    u8 pad0[0x16];
    u8 flags;
    u8 pad17[0x9];
} ShrubInstance;

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[0x86];
    s16 id;
    u8 padBE[0x42];
} Moby;

s32 chunk_at_position(void *);

extern Moby *moby_array;
extern Moby *moby_pool_end;
extern ShrubInstance *shrub_instances;
extern ShrubInstance *shrub_instances_end;
extern TieInstance *tie_instances;
extern TieInstance *tie_instances_end;
extern s32 is_multiplayer;

/* Marks every instance and moby outside the given chunk as hidden and clears the mark on those
   inside it. */
void chunk_visibility_update(s32 chunk) {
    TieInstance *a;
    ShrubInstance *b;
    Moby *moby;

    for (a = tie_instances; a != tie_instances_end; a++) {
        if (chunk_at_position(a) != chunk) {
            a->flags |= 4;
        } else {
            a->flags &= ~4;
        }
    }
    for (b = shrub_instances; b != shrub_instances_end; b++) {
        if (chunk_at_position(b) != chunk) {
            b->flags |= 1;
        } else {
            b->flags &= ~1;
        }
    }
    for (moby = moby_array; moby != moby_pool_end; moby++) {
        if (moby->id == 0) {
            continue;
        }
        if (is_multiplayer == 0 && moby->id == 0x23F7) {
            continue;
        }
        if (chunk_at_position(&moby->pad0[0x10]) != chunk) {
            moby->flags |= 0x80;
        } else {
            moby->flags &= ~0x80;
        }
    }
}
