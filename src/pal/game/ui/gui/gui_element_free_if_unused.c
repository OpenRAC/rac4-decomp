#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;
typedef struct ObjectVtable {
    void *unused[2];
    void (*destroy)(Object *, s32);
    void *fC;
    void *f10;
    s32 (*supports)(Object *, u32);
} ObjectVtable;
struct Object {
    s32 ref_count, f4;
    ObjectVtable *vtable;
};
typedef struct Allocator Allocator;
typedef struct AllocatorVtable {
    void *unused[3];
    void (*release)(Allocator *, void *);
} AllocatorVtable;
struct Allocator {
    AllocatorVtable *vtable;
};
typedef struct Manager {
    void *f0;
    u8 *state;
} Manager;
typedef struct HashEntry {
    u32 key;
    void *value;
} HashEntry;
typedef struct Table {
    s32 f0, f4;
    HashEntry entries[1024];
} Table;
typedef struct Owner {
    u8 unk0[0x3C];
    void **blocks;
} Owner;
typedef struct GuiPage {
    u8 unk0[0x1CC];
    Table table;
} GuiPage;

extern Manager gui_manager[];
extern u8 D_00222210;
extern u32 gui_group_type;
extern s32 gui_page_get(s32 arg0);
extern void *func_00500C20(Table *table, u32 key);
extern void *func_00500AA0(void *arg0);
extern void func_00504CC8(void **blocks, u32 flags);
extern void *func_005010E0(void);
extern s32 func_005011A8(void *arg0, s32 arg1);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->state)
        return manager;
    return func_005010E0();
}

static inline u8 is_free(Table *table, s32 index)
{
    void *value = table->entries[index].value;
    s32 is_tombstone = value == &D_00222210;

    if (value == 0)
        return 1;
    return is_tombstone;
}

static inline void *value_at(Table *table, s32 index)
{
    if (is_free(table, index) || index >= 0x400)
        return 0;
    return table->entries[index].value;
}

static inline u32 key_at(Table *table, s32 index)
{
    if (is_free(table, index) || index >= 0x400)
        return 0;
    return table->entries[index].key;
}

/* Sweep callback: when slot index of the page's element table holds an element with no
   references, removes it, destroys it and returns its memory to its pool; returns 1 then, else
   0. */
s32 gui_element_free_if_unused(s32 page_index, s32 slot)
{
    GuiPage *page = (GuiPage *)gui_page_get(page_index);
    Object *element;
    Owner *owner;
    void **blocks;
    s32 kept;
    Allocator *allocator;
    u32 key;

    element = value_at(&page->table, slot);
    if (element && !element->ref_count) {
        key = key_at(&page->table, slot);
        func_00500C20(&page->table, key);
        owner = func_00500AA0(element);
        if (owner) {
            blocks = owner->blocks;
            if (blocks) {
                func_00504CC8(blocks, 2);
                allocator = (Allocator *)func_005011A8(get_manager(), 2);
                allocator->vtable->release(allocator, blocks);
            }
        }
        kept = element->vtable->supports(element, gui_group_type);
        element->vtable->destroy(element, 2);
        if (kept) {
            allocator = (Allocator *)func_005011A8(get_manager(), 4);
            allocator->vtable->release(allocator, element);
        } else {
            allocator = (Allocator *)func_005011A8(get_manager(), 1);
            allocator->vtable->release(allocator, element);
        }
        return 1;
    }
    return 0;
}
