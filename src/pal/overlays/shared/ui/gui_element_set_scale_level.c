/* cflags: -O2 -G8 -Wuninitialized -Wreturn-type */
#include "pal/object_callback_resolve.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef s32 (*Callback)(Object *, f32, f32);
extern char gui_set_scale_handlers_level[];
extern Callback gui_handlers_find_float2_small_level(void *, u32);
s32 gui_element_set_scale_level(s32 element_id, f32 a, f32 b)
{
    s32 result = 0;
    Object *obj = resolve(element_id);
    if (obj) {
        u32 type = obj->vtable->getType(obj);
        Callback callback = gui_handlers_find_float2_small_level(gui_set_scale_handlers_level, type);
        if (callback)
            result = callback(obj, a, b);
    }
    return result;
}
