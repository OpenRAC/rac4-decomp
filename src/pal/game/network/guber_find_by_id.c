#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct Object {
    u32 id;
    u32 unknown4;
    s32 status;
    struct Object *next;
} Object;
extern u32 guber_strides[];
extern Object *guber_pools[];
extern Object *guber_used_lists[];
extern void *hero_find_by_uid(u32 id);
extern void *vehicle_find(u32 id);
/* Returns the object with the given guber id, or null: categories 0 and 2 have their own
   lookups, others check the pool slot and then a list, skipping objects with status 2. */
void *guber_find_by_id(u32 id)
{
    u32 category;
    u32 slot;
    Object *object;
    if (id == 0xFFFFFFFF) {
        return NULL;
    }
    category = (id >> 24) & 15;
    slot = id & 0xFFF;
    if (category == 0) {
        return hero_find_by_uid(id);
    }
    if (category == 2) {
        return vehicle_find(id);
    }
    object = (Object *)((u32)guber_pools[category] + slot * guber_strides[category]);
    if (object->id == id && object->status != 2) {
        return object;
    }
    object = guber_used_lists[category];
    while (object) {
        if (object->id == id && object->status != 2) {
            return object;
        }
        object = object->next;
    }
    return NULL;
}
