/* cflags: -O2 -G8 -Wuninitialized -Wreturn-type */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/gui_element_set_position_mp_menu.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/object_lookup_types.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern Manager gui_manager_level[];
extern void *gui_manager_init(void);
extern void *gui_page_find_element(void *, u32);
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
    obj = gui_page_find_element(world, (u32)handle);
    if (obj && obj->vtable->isType(obj, gui_element_type_key))
        return obj;
    return 0;
}

typedef s32 (*Callback)(Object *, f32, f32);
extern char gui_set_position_handlers_level[];
extern s32 gui_handlers_find_float2_level(void *, s32);
/* Resolves the handle to an object of the wanted class, looks up the callback registered for its
   type and calls it with the two floats. Returns its result, or 0. */
s32 gui_element_set_position_mp_menu(s32 handle, f32 a, f32 b)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        u32 type = obj->vtable->getType(obj);
        Callback callback = (Callback)(u32)gui_handlers_find_float2_level(gui_set_position_handlers_level, (s32)type);
        if (callback)
            result = callback(obj, a, b);
    }
    return result;
}
