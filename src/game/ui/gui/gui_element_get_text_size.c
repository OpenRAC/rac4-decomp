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
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, s32);
extern u32 D_00220AB8;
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
    if (obj && obj->vtable->supports(obj, D_00220AB8))
        return obj;
    return 0;
}
typedef s32 (*Callback)(Object *, float *, float *);
extern char gui_get_text_size_handlers[];
extern Callback gui_handlers_find_out_float2(void *, u32);
/* Reads two floats of an element into a and b through the handler for its type, probably a size;
   returns the handler's result, or 0. */
s32 gui_element_get_text_size(s32 element_id, float *a, float *b)
{
    s32 result = 0;
    Object *obj = resolve(element_id);
    if (obj) {
        u32 type = obj->vtable->type(obj);
        Callback callback = gui_handlers_find_out_float2(gui_get_text_size_handlers, type);
        if (callback)
            result = callback(obj, a, b);
    }
    return result;
}
