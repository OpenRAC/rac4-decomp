#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;
typedef struct {
    u8 unknown0[0x14];
    s32 (*isType)(Object *, u32);
} VTable;
struct Object {
    u8 unknown0[8];
    VTable *vtable;
};
typedef struct {
    s32 unknown0;
    char *table;
} Manager;
typedef struct {
    u8 unknown0[0x1E8];
    s32 count;
} Container;

extern Manager gui_manager[];
u32 gui_element_type = 1;
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
extern s32 gui_group_insert_at(Container *, u32, s32);

static inline Manager *manager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_element_type))
        return p;
    return NULL;
}
static inline Object *lookup(u32 id)
{
    Manager *p = manager();
    char *state = p->table;
    void *table = NULL;
    if (state)
        table = *(void **)((u32)state + ((u32) * (s32 *)(state + 0x14) << 2));
    return valid(gui_page_find_element(table, id));
}

/* Finds the element with the third key among a group's children and inserts the child key at its
   position. Returns 1 on success. */
s32 gui_group_insert_before(Container *group, u32 child_key, u32 before_key)
{
    s32 result = 0;
    Object *p = lookup(before_key);
    s32 i;
    if (p) {
        for (i = 0; i < (s32)((u32)group->count - 1); i++) {
            if (p == *(Object **)((u32)group + 0x40 + ((u32)i << 2))) {
                result = gui_group_insert_at(group, child_key, i);
                break;
            }
        }
    }
    return result;
}
