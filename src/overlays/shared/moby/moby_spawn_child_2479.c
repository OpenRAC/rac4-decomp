/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby/moby_spawn_child_2087.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int PackedVector __attribute__((mode(TI)));

typedef struct SpawnCopyObject SpawnCopyObject;
struct SpawnCopyObject {
    u8 pad00[0x10];
    PackedVector f10;
    u8 pad20[0x10];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[4];
    u64 f38;
    u8 pad40[0x78];
    const SpawnCopyObject *parent;
    u8 padBC[0x34];
    PackedVector fF0;
};

extern SpawnCopyObject *moby_spawn(s32 classId, s32 privateSize);
extern void moby_update_bounds(SpawnCopyObject *object);

static inline SpawnCopyObject *spawnCopy(const SpawnCopyObject *parent, s32 classId)
{
    SpawnCopyObject *object = moby_spawn(classId, 0);

    if (object != NULL) {
        object->f30 = parent->f30;
        object->f32 = parent->f32;
        object->f31 = 1;
        object->f38 = parent->f38;
        object->f10 = parent->f10;
        object->fF0 = parent->fF0;
        object->parent = parent;
        moby_update_bounds(object);
    }
    return object;
}

/* Spawns a moby of class 0x2479 that copies the parent's position, rotation and draw settings
   and records the parent. Returns it, or null. */
SpawnCopyObject *moby_spawn_child_2479(const SpawnCopyObject *parent)
{
    return spawnCopy(parent, 0x2479);
}
