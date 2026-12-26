#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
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
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, s32);
extern u32 D_00220B50;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (gui_manager[0].context)
        m = gui_manager;
    else
        m = gui_manager_init();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = gui_page_find_element(world, handle);
    if (obj && obj->vtable->supports(obj, D_00220B50))
        return obj;
    return 0;
}
typedef s32 (*Callback)(Object *, f32, f32);
extern char gui_set_size_handlers[];
extern Callback gui_handlers_find_float2(void *, u32);
/* Finds the element with this key in the current page and calls the set-size handler registered
   for its type. Returns the handler's result, or 0 when there is no such element or handler. */
s32 gui_element_set_size(s32 handle, f32 width, f32 height)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        u32 type = obj->vtable->type(obj);
        Callback callback = gui_handlers_find_float2(gui_set_size_handlers, type);
        if (callback)
            result = callback(obj, width, height);
    }
    return result;
}
