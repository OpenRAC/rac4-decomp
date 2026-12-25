#include "common.h"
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
extern u32 gui_element_type;
extern Manager *func_005010E0(void);
extern Object *func_005005E8(void *, u32);
extern s32 func_00503FA8(void *, Object *, f32);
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
/* Looks up an element by id on the current page and applies its animation at the given frame,
   using the resource data passed in; returns 0 when there is no such element. */
s32 func_00503EE0(void *resource, u32 element_id, f32 frame)
{
    s32 result = 0;
    Object *element = getTyped(element_id);
    if (element) {
        result = func_00503FA8(resource, element, frame);
    }
    return result;
}
