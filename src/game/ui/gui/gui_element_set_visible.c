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
extern Manager *func_005010E0(void);
extern Object *func_005005E8(void *, u32);

static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return func_005010E0();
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
    return valid(func_005005E8(table, id));
}
/* Sets or clears the visible bit of an element's flags; returns 0 when there is no such element. */
s32 gui_element_set_visible(u32 element_id, s32 visible)
{
    s32 result = 0;
    Object *element = getTyped(element_id);
    if (element) {
        result = 1;
        if (visible)
            element->flags |= 0x1;
        else
            element->flags &= ~1;
    }
    return result;
}
