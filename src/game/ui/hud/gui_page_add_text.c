#include "common.h"
#include "names/core.h"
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
extern Manager *gui_manager_init(void);
extern Allocator *gui_manager_get_heap(Manager *, s32);
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get(void);
extern s32 gui_page_has_element(void *, u32);
extern void *placement_new(u32, void *);
extern Object *ui_label_widget_init(void *);
extern s32 gui_page_insert_element(void *, Object *, u32);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return gui_manager_init();
}

/* If the current page has no element with this key, allocates a 0x70-type object (used for row
   text) and adds it; returns 1 on success. */
s32 gui_page_add_text(u32 element_id)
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
    gui_heap_alloc_size_set(0x70);
    size = gui_heap_alloc_size_get();
    if (entry != NULL && gui_page_has_element(entry, element_id) == 0) {
        allocator = gui_manager_get_heap(get_manager(), 1);
        block = allocator->vtable->allocate(allocator, size);
        if (block != NULL) {
            object = ui_label_widget_init(placement_new(0x70, block));
            result = gui_page_insert_element(entry, object, element_id) != 0;
            if (!result) {
                object->vtable->destroy(object, 2);
                allocator = gui_manager_get_heap(get_manager(), 1);
                allocator->vtable->release(allocator, block);
            }
        }
    }
    return result;
}
