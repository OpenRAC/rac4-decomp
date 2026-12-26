#include "ui_object.h"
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
/* Sets an element's horizontal and vertical alignment through the handler for its type; returns
   the handler's result, or 0. */
s32 gui_element_set_alignment_by_id(s32 element_id, s32 horizontal, s32 vertical)
{
    s32 result = 0;
    Object *obj = resolve(element_id);
    if (obj) {
        u32 type = obj->vtable->type(obj);
        UiObjectIntegerCallback *callback = (UiObjectIntegerCallback *)gui_handlers_find_flags(&gui_set_alignment_handlers, type);
        if (callback)
            result = callback(obj, horizontal, vertical);
    }
    return result;
}
