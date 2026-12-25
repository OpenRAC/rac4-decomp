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
extern u32 D_00220AB8;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (gui_manager[0].context)
        m = gui_manager;
    else
        m = func_005010E0();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = func_005005E8(world, handle);
    if (obj && obj->vtable->supports(obj, D_00220AB8))
        return obj;
    return 0;
}
typedef s32 (*Callback)(Object *, float *, float *);
extern char gui_set_sprite_handlers[];
extern Callback gui_handlers_find_pair(void *, u32);
/* Finds the element with this key in the current page and calls the set-sprite (two words)
   handler registered for its type. Returns the handler's result, or 0 when there is no such
   element or handler. */
s32 func_005057E0(s32 handle, float *sprite, float *param)
{
    s32 result = 0;
    Object *element = resolve(handle);
    if (element) {
        u32 type = element->vtable->type(element);
        Callback method = gui_handlers_find_pair(gui_set_sprite_handlers, type);
        if (method)
            result = method(element, sprite, param);
    }
    return result;
}
