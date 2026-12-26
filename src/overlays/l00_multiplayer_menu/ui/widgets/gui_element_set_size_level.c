#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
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
extern Manager gui_manager_level[];
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, s32);
extern u32 gui_element_type_key;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (gui_manager_level[0].context)
        m = gui_manager_level;
    else
        m = gui_manager_init();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = gui_page_find_element(world, handle);
    if (obj && obj->vtable->supports(obj, gui_element_type_key))
        return obj;
    return 0;
}
typedef s32 (*Callback)(Object *, f32, f32);
extern char gui_set_size_handlers_level[];
extern Callback gui_handlers_find_float2_level(void *, u32);
/* Looks up the GUI element with this handle and calls the handler registered for its type with
   two floats. Returns the handler result, or 0 when the element or handler is missing. */
s32 gui_element_set_size_level(s32 handle, f32 a, f32 b)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        u32 type = obj->vtable->type(obj);
        Callback callback = gui_handlers_find_float2_level(gui_set_size_handlers_level, type);
        if (callback)
            result = callback(obj, a, b);
    }
    return result;
}
