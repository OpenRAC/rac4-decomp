#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct PoolObject {
    s32 active;
    void *vtable;
    u32 first, second, third;
} PoolObject;
extern u8 asset_cache_objects[];
s32 asset_cache_objects_built = 0;
extern void *image_unpacker_init(PoolObject *object);

/* Returns object index of a pool of 20-byte objects, constructing 32 of them on first use. */
PoolObject *asset_cache_get_object(s32 index)
{
    if (asset_cache_objects_built == 0) {
        PoolObject *object = (PoolObject *)asset_cache_objects;
        s32 count = 31;
        do {
            image_unpacker_init(object);
            count--;
            object++;
        } while (count != -1);
        asset_cache_objects_built = 1;
    }
    return (PoolObject *)((u32)asset_cache_objects + (u32)index * 20u);
}
