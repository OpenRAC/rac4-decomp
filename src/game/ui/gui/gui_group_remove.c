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
typedef struct {
    char pad[0x40];
    Object *slots[0x6A];
    s32 n;
} Holder;
extern Manager gui_manager[];
extern u32 gui_element_type;
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_element_type))
        return p;
    return 0;
}
extern s32 gui_group_remove_at(void *, s32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
/* Removes the element with this key from a group's children. Returns 1 when it was found and
   removed. */
s32 gui_group_remove(Holder *group, u32 key)
{
    s32 result = 0;
    Manager *m = getManager();
    char *state = m->table;
    void *table = 0;
    Object *p;
    s32 i;
    s32 n;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    p = valid(gui_page_find_element(table, key));
    i = 0;
    if (p) {
        while (i < group->n) {
            if (p == *(group->slots + i)) {
                result = gui_group_remove_at(group, i);
                break;
            }
            i++;
        }
    }
    return result;
}
