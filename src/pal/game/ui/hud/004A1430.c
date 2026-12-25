#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Allocator Allocator;
typedef struct Object Object;
typedef struct {
    u32 unknown0[2];
    void *(*allocate)(Allocator *, s32);
    void (*release)(Allocator *, void *);
} AllocatorVtable;
struct Allocator {
    AllocatorVtable *vtable;
};
typedef struct Manager {
    void *unknown0;
    u8 *table;
} Manager;
typedef struct {
    u32 unknown0[2];
    void (*destroy)(Object *, s32);
} ObjectVtable;
struct Object {
    u32 unknown0[2];
    ObjectVtable *vtable;
    /* Placement allocation is 0x48 bytes; constructor writes through +0x44. */
    u8 unknownC[0x3C];
};

extern Manager gui_manager[];
extern Manager *func_00502150(void);
extern Allocator *func_00502218(Manager *, s32);
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get(void);
extern s32 gui_page_has_element(void *, u32);
extern void *func_0015DB90(u32, void *);
extern Object *func_0050E380(void *);
extern s32 func_00501618(void *, Object *, u32);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return func_00502150();
}

/* If the current page has no element with this key, allocates a 0x48-type object and adds it;
   returns 1 on success. */
s32 func_004A1430(u32 element_id)
{
    s32 result = 0;
    Manager *manager;
    Allocator *allocator;
    u8 *state;
    void *entry;
    s32 size;
    void *block;
    Object *object;

    manager = get_manager();
    state = (u8 *)manager->table;
    entry = state != NULL
                ? *(void **)((u32)state + ((u32) * (s32 *)(state + 0x14) << 2))
                : NULL;
    gui_heap_alloc_size_set(0x48);
    size = gui_heap_alloc_size_get();
    if (entry != NULL && gui_page_has_element(entry, element_id) == 0) {
        allocator = func_00502218(get_manager(), 1);
        block = allocator->vtable->allocate(allocator, size);
        if (block != NULL) {
            object = func_0050E380(func_0015DB90(0x48, block));
            result = func_00501618(entry, object, element_id) != 0;
            if (!result) {
                object->vtable->destroy(object, 2);
                allocator = func_00502218(get_manager(), 1);
                allocator->vtable->release(allocator, block);
            }
        }
    }
    return result;
}
