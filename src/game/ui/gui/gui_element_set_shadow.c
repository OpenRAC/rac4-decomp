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
    s32 flags;
};
typedef struct {
    s32 pad;
    char *table;
} Manager;
extern Manager gui_manager[];
extern u32 gui_element_type;
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);

static inline Manager *getManager(void)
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
/* Sets or clears flag 0x40 of the element with this key, which makes a frame draw its shadow.
   Returns 1 when the element exists. */
s32 gui_element_set_shadow(u32 key, s32 enabled)
{
    s32 result = 0;
    Object *element = getTyped(key);
    if (element) {
        result = 1;
        if (enabled)
            element->flags |= 64;
        else
            element->flags &= ~64;
    }
    return result;
}
