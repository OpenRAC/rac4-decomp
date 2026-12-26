#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Object Object;
typedef struct {
    char pad[0xC];
    u32 (*getType)(Object *);
    s32 pad10;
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
extern u32 D_00220AB8;
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
typedef s32 (*Callback)(Object *, s32, s32, s32, s32);
extern Callback gui_handlers_find_rect(void *, u32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, D_00220AB8))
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
extern char gui_get_rect_handlers[];
static inline Callback handler(u32 kind)
{
    return gui_handlers_find_rect(gui_get_rect_handlers, kind);
}
/* Finds the element with this key in the current page and calls the rectangle query handler
   registered for its type. Returns the handler's result, or 0 when there is no such element or
   handler. */
s32 gui_element_get_rect(u32 key, s32 out_left, s32 out_top, s32 out_right, s32 out_bottom)
{
    s32 result = 0;
    Object *element = getTyped(key);
    if (element) {
        Callback method = handler(element->vtable->getType(element));
        if (method)
            result = method(element, out_left, out_top, out_right, out_bottom);
    }
    return result;
}
