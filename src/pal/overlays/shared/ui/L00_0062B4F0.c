#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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
extern Manager *func_00502150(void);
extern Allocator *func_00502218(Manager *, s32);
extern void gui_heap_alloc_size_set_level(s32);
extern s32 gui_heap_alloc_size_get_level(void);
extern s32 gui_page_has_element(void *, u32);
extern void *func_0015DB90(u32, void *);
extern Object *ui_text_widget_init(void *);
extern s32 func_00501618(void *, Object *, u32);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager_level;
    if (manager->table) {
        return manager;
    }
    return func_00502150();
}

/* Adds a new text widget with the given id to the current GUI page unless the page already has
   that id. Returns 1 on success; on failure the widget is destroyed and freed and 0 is returned. */
s32 func_L00_0062B4F0(u32 id)
{
    s32 result = 0;
    Manager *manager;
    Allocator *allocator;
    u8 *manager_data;
    void *page;
    s32 alloc_size;
    void *block;
    Object *object;

    manager = get_manager();
    manager_data = (u8 *)manager->table;
    page = manager_data != NULL
                ? *(void **)((u32)manager_data + ((u32) * (s32 *)(manager_data + 0x14) << 2))
                : NULL;
    gui_heap_alloc_size_set_level(0x50);
    alloc_size = gui_heap_alloc_size_get_level();
    if (page != NULL && gui_page_has_element(page, id) == 0) {
        allocator = func_00502218(get_manager(), 1);
        block = allocator->vtable->allocate(allocator, alloc_size);
        if (block != NULL) {
            object = ui_text_widget_init(func_0015DB90(0x50, block));
            result = func_00501618(page, object, id) != 0;
            if (!result) {
                object->vtable->destroy(object, 2);
                allocator = func_00502218(get_manager(), 1);
                allocator->vtable->release(allocator, block);
            }
        }
    }
    return result;
}
