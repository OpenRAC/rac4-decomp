#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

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
extern Manager *func_005010E0(void);
extern Allocator *func_005011A8(Manager *, s32);
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get(void);
extern s32 gui_page_has_element(void *, u32);
extern void *func_0015DB80(u32, void *);
extern Object *gui_image_init(void *);
extern s32 func_005005A8(void *, Object *, u32);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return func_005010E0();
}

/* If the current page has no element with this key, allocates a new object of type 0x5C and adds
   it under that key. Returns 1 if it was added, else 0. */
s32 func_00430E80(u32 key)
{
    s32 result = 0;
    Manager *manager;
    Allocator *allocator;
    u8 *state;
    void *page;
    s32 size;
    void *block;
    Object *object;

    manager = get_manager();
    state = (u8 *)manager->table;
    page = state != NULL
                ? *(void **)((u32)state + ((u32) * (s32 *)(state + 0x14) << 2))
                : NULL;
    gui_heap_alloc_size_set(0x5C);
    size = gui_heap_alloc_size_get();
    if (page != NULL && gui_page_has_element(page, key) == 0) {
        allocator = func_005011A8(get_manager(), 1);
        block = allocator->vtable->allocate(allocator, size);
        if (block != NULL) {
            object = gui_image_init(func_0015DB80(0x5C, block));
            result = func_005005A8(page, object, key) != 0;
            if (!result) {
                object->vtable->destroy(object, 2);
                allocator = func_005011A8(get_manager(), 1);
                allocator->vtable->release(allocator, block);
            }
        }
    }
    return result;
}
