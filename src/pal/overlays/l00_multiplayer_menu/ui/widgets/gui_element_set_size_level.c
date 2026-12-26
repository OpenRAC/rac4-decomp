/* cflags: -O2 -G8 -Wuninitialized -Wreturn-type */
#include "pal/object_callback_resolve.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef s32 (*Callback)(Object *, f32, f32);
extern char gui_set_size_handlers_level[];
extern s32 gui_handlers_find_float2_level(void *, s32);
/* Looks up the GUI element with this handle and calls the handler registered for its type with
   two floats. Returns the handler result, or 0 when the element or handler is missing. */
s32 gui_element_set_size_level(s32 handle, f32 a, f32 b)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        u32 type = obj->vtable->getType(obj);
        Callback callback = (Callback)(u32)gui_handlers_find_float2_level(gui_set_size_handlers_level, (s32)type);
        if (callback)
            result = callback(obj, a, b);
    }
    return result;
}
