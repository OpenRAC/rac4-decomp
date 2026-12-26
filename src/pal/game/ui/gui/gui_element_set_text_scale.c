#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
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
extern u32 D_00220B50;
extern void *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
typedef s32 (*Callback)(Object *, f32);
extern void *gui_handlers_find_float_small(void *, u32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, D_00220B50))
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
extern char gui_set_text_scale_handlers[];
static inline Callback handler(u32 kind)
{
    return (Callback)gui_handlers_find_float_small(gui_set_text_scale_handlers, kind);
}
/* Passes a float to the handler registered for the element's type in the table at `gui_set_text_scale_handlers`;
   returns its result, or 0. */
s32 gui_element_set_text_scale(u32 element_id, f32 amount)
{
    s32 result = 0;
    Object *element = getTyped(element_id);
    if (element) {
        Callback callback = handler(element->vtable->getType(element));
        if (callback)
            result = callback(element, amount);
    }
    return result;
}
