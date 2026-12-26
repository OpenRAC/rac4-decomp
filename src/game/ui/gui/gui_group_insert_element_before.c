#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Object Object;
typedef struct {
    char pad[0x14];
    s32 (*isType)(Object *, u32);
} VTable;
struct Object {
    char pad[8];
    VTable *vtable;
};
typedef struct {
    s32 pad;
    char *table;
} Manager;
extern Manager gui_manager[];
extern u32 gui_group_type;
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
extern s32 gui_group_insert_before(Object *, u32, s32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_group_type))
        return p;
    return 0;
}
static inline Object *getTyped(u32 id)
{
    Manager *m = getManager();
    char *state = m->table;
    void *table = 0;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return valid(gui_page_find_element(table, id));
}
/* Inserts the element with the child key into the group, in front of the element with the third
   key. Returns 1 on success. */
s32 gui_group_insert_element_before(u32 group_key, u32 child_key, s32 before_key)
{
    s32 result = 0;
    Object *group = getTyped(group_key);
    if (group)
        result = gui_group_insert_before(group, child_key, before_key);
    return result;
}
