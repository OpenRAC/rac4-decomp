#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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

extern Manager gui_manager_level[];
extern Manager *func_005010E0(void);
extern Allocator *func_005011A8(Manager *, s32);
extern void gui_heap_alloc_size_set_level(s32);
extern s32 gui_heap_alloc_size_get_level(void);
extern s32 gui_page_has_element(void *, u32);
extern void *func_0015DB80(u32, void *);
extern Object *func_005105A0(void *);
extern s32 func_005005A8(void *, Object *, u32);

/* Returns the GUI manager, initializing it first when it has no data. */
static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager_level;
    if (manager->table) {
        return manager;
    }
    return func_005010E0();
}

/* Adds a sprite element under the key to the current page unless it already has one, allocating
   it from the manager's pool. Returns 1 when added, else 0. */
s32 gui_page_add_sprite_level(u32 element_id)
{
    s32 result = 0;
    Manager *manager;
    Allocator *allocator;
    u8 *state;
    void *entry;
    s32 size;
    void *block;
    Object *sprite;

    manager = get_manager();
    state = (u8 *)manager->table;
    entry = state != NULL
                ? *(void **)((u32)state + ((u32) * (s32 *)(state + 0x14) << 2))
                : NULL;
    gui_heap_alloc_size_set_level(0x50);
    size = gui_heap_alloc_size_get_level();
    if (entry != NULL && gui_page_has_element(entry, element_id) == 0) {
        allocator = func_005011A8(get_manager(), 1);
        block = allocator->vtable->allocate(allocator, size);
        if (block != NULL) {
            sprite = func_005105A0(func_0015DB80(0x50, block));
            result = func_005005A8(entry, sprite, element_id) != 0;
            if (!result) {
                sprite->vtable->destroy(sprite, 2);
                allocator = func_005011A8(get_manager(), 1);
                allocator->vtable->release(allocator, block);
            }
        }
    }
    return result;
}
