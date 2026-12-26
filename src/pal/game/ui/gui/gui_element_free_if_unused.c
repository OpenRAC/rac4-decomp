#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct GuiElement GuiElement;
typedef struct GuiElementVtable {
    void *unused[2];
    void (*destroy)(GuiElement *, s32);
    void *fC;
    void *f10;
    s32 (*supports)(GuiElement *, u32);
} GuiElementVtable;
struct GuiElement {
    s32 ref_count, f4;
    GuiElementVtable *vtable;
};
typedef struct Allocator Allocator;
typedef struct AllocatorVtable {
    void *unused[3];
    void (*release)(Allocator *, void *);
} AllocatorVtable;
struct Allocator {
    AllocatorVtable *vtable;
};
typedef struct GuiManager {
    void *f0;
    u8 *state;
} GuiManager;
typedef struct HashEntry {
    u32 key;
    void *value;
} HashEntry;
typedef struct GuiElementTable {
    s32 f0, f4;
    HashEntry entries[1024];
} GuiElementTable;
typedef struct Owner {
    u8 unk0[0x3C];
    void **blocks;
} Owner;
typedef struct GuiPage {
    u8 unk0[0x1CC];
    GuiElementTable table;
} GuiPage;

extern GuiManager gui_manager[];
extern u8 gui_table_removed_marker;
extern u32 gui_group_type;
extern s32 gui_page_get(s32 arg0);
extern void *gui_element_table_remove(GuiElementTable *table, u32 key);
extern void *gui_element_cast(void *arg0);
extern void gui_action_table_destroy(void **blocks, u32 flags);
extern void *gui_manager_init_ntsc(void);
extern s32 gui_manager_get_heap_ntsc(void *arg0, s32 arg1);

static inline GuiManager *get_manager(void)
{
    GuiManager *manager = gui_manager;
    if (manager->state)
        return manager;
    return gui_manager_init_ntsc();
}

static inline u8 is_free(GuiElementTable *table, s32 index)
{
    void *value = table->entries[index].value;
    s32 is_tombstone = value == &gui_table_removed_marker;

    if (value == 0)
        return 1;
    return is_tombstone;
}

static inline void *value_at(GuiElementTable *table, s32 index)
{
    if (is_free(table, index) || index >= 0x400)
        return 0;
    return table->entries[index].value;
}

static inline u32 key_at(GuiElementTable *table, s32 index)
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
    GuiElement *element;
    Owner *owner;
    void **blocks;
    s32 kept;
    Allocator *allocator;
    u32 key;

    element = value_at(&page->table, slot);
    if (element && !element->ref_count) {
        key = key_at(&page->table, slot);
        gui_element_table_remove(&page->table, key);
        owner = gui_element_cast(element);
        if (owner) {
            blocks = owner->blocks;
            if (blocks) {
                gui_action_table_destroy(blocks, 2);
                allocator = (Allocator *)gui_manager_get_heap_ntsc(get_manager(), 2);
                allocator->vtable->release(allocator, blocks);
            }
        }
        kept = element->vtable->supports(element, gui_group_type);
        element->vtable->destroy(element, 2);
        if (kept) {
            allocator = (Allocator *)gui_manager_get_heap_ntsc(get_manager(), 4);
            allocator->vtable->release(allocator, element);
        } else {
            allocator = (Allocator *)gui_manager_get_heap_ntsc(get_manager(), 1);
            allocator->vtable->release(allocator, element);
        }
        return 1;
    }
    return 0;
}
