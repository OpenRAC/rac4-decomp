#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Object Object;
typedef struct Vtable {
    void *unused[3];
    u32 (*type)(Object *);
    void *f10;
    s32 (*supports)(Object *, u32);
} Vtable;
struct Object {
    s32 f0, f4;
    Vtable *vtable;
};
typedef struct {
    s32 f0;
    void *context;
} Manager;
extern Manager gui_manager[];
extern Manager *func_005010E0(void);
extern Object *func_005005E8(void *, s32);
extern u32 gui_element_type;
extern void *func_004FF8E0(void *);
extern void *func_00502848(void *, s32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->context)
        return p;
    return func_005010E0();
}
static inline void *getTable(Manager *m)
{
    void *table = 0;
    char *state = m->context;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return table;
}
static inline Object *getTyped(s32 id)
{
    Manager *m = getManager();
    Object *obj = func_005005E8(getTable(m), id);
    if (obj && obj->vtable->supports(obj, gui_element_type))
        return obj;
    return 0;
}
/* Sets an element's animation index (+0x38) when the resource data has that animation, or to
   none with -1; returns 1 when stored. */
s32 gui_element_set_anim(s32 element_id, s32 anim_index)
{
    s32 result = 0;
    void *resource;
    Object *obj;
    resource = func_004FF8E0(getTable(getManager()));
    if (resource != 0) {
        obj = getTyped(element_id);
        if (obj != 0) {
            void *status;
            if (anim_index >= 0) {
                status = func_00502848(resource, anim_index);
            } else {
                status = 0;
            }
            if (status != 0 || anim_index == -1) {
                *(s32 *)((u8 *)obj + 0x38) = anim_index;
                result = 1;
            }
        }
    }
    return result;
}
