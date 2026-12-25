/* cflags: -O2 -G8 -Wuninitialized -Wreturn-type */
#include "pal/object_callback_resolve.h"
#include "names/pal/levels.h"

typedef s32 (*Callback)(Object *, f32, f32);
extern char D_00343DB8[];
extern Callback gui_handlers_find_float2_small_level(void *, u32);
s32 func_L00_006A0070(s32 element_id, f32 a, f32 b)
{
    s32 result = 0;
    Object *obj = resolve(element_id);
    if (obj) {
        u32 type = obj->vtable->getType(obj);
        Callback callback = gui_handlers_find_float2_small_level(D_00343DB8, type);
        if (callback)
            result = callback(obj, a, b);
    }
    return result;
}
