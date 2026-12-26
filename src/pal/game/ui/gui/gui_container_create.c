#include "common.h"
#include "names/pal/core.h"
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

    u8 unknownC[0x50];
};

extern Manager gui_manager[];
extern Manager *gui_manager_init(void);
extern Allocator *gui_manager_get_heap(Manager *, s32);
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get(void);
extern s32 gui_page_has_element(void *, u32);
extern void *placement_new(u32, void *);
extern Object *gui_group_init(void *);
extern s32 gui_page_insert_element(void *, Object *, u32);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return gui_manager_init();
}

/* Creates a container element with id key on the current page, unless one exists, allocating it
   from the manager's fourth pool; returns 1 when added. */
s32 gui_container_create(u32 element_id)
{
    s32 result = 0;
    Manager *manager;
    Allocator *allocator;
    u8 *state;
    void *entry;
    s32 size;
    void *block;
    Object *container;

    manager = get_manager();
    state = (u8 *)manager->table;
    entry = state != NULL
                ? *(void **)((u32)state + ((u32) * (s32 *)(state + 0x14) << 2))
                : NULL;
    gui_heap_alloc_size_set(0x208);
    size = gui_heap_alloc_size_get();
    if (entry != NULL && gui_page_has_element(entry, element_id) == 0) {
        allocator = gui_manager_get_heap(get_manager(), 0x4);
        block = allocator->vtable->allocate(allocator, size);
        if (block != NULL) {
            container = gui_group_init(placement_new(0x208, block));
            result = gui_page_insert_element(entry, container, element_id) != 0;
            if (!result) {
                container->vtable->destroy(container, 2);
                allocator = gui_manager_get_heap(get_manager(), 0x4);
                allocator->vtable->release(allocator, block);
            }
        }
    }
    return result;
}
