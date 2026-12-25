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
extern Manager *func_00502150(void);
extern Object *func_00501658(void *, s32);
extern u32 D_00220B50;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (gui_manager[0].context)
        m = gui_manager;
    else
        m = func_00502150();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = func_00501658(world, handle);
    if (obj && obj->vtable->supports(obj, D_00220B50))
        return obj;
    return 0;
}
typedef s32 (*Callback)(Object *, u32);
extern char gui_set_color_handlers[];
extern Callback gui_handlers_find_word(void *, u32);
/* Finds the element with this key in the current page and calls the set-color handler registered
   for its type. Returns the handler's result, or 0 when there is no such element or handler. */
s32 func_005063C0(s32 handle, u32 color)
{
    s32 result = 0;
    Object *element = resolve(handle);
    if (element) {
        u32 type = element->vtable->type(element);
        Callback method = gui_handlers_find_word(gui_set_color_handlers, type);
        if (method)
            result = method(element, color);
    }
    return result;
}
