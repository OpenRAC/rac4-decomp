/* cflags: -O2 -G8 -Wuninitialized -Wreturn-type */
#include "pal/object_callback_resolve.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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
