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
extern u32 gui_element_type;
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
    if (obj && obj->vtable->supports(obj, gui_element_type))
        return obj;
    return 0;
}
/* Returns an element's x position (+0x14), or 255 when there is no such element. */
f32 gui_element_get_x(s32 element_id)
{
    f32 x = 255.0f;
    Object *obj = resolve(element_id);
    if (obj)
        x = *(f32 *)((char *)obj + 0x14);
    return x;
}
