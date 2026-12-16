/* cflags: -O2 -G8 -Wuninitialized -Wreturn-type */
/* C from the PAL source src/pal/overlays/shared/L00_0069F6B8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/object_lookup_types.h"

extern Manager D_00223148[];
extern void *func_005010E0(void);
extern void *func_005005E8(void *, u32);
extern u32 D_002203D0;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (D_00223148[0].context)
        m = D_00223148;
    else
        m = func_005010E0();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = func_005005E8(world, (u32)handle);
    if (obj && obj->vtable->isType(obj, D_002203D0))
        return obj;
    return 0;
}

typedef s32 (*Callback)(Object *, f32, f32);
extern char D_00343620[];
extern s32 func_L00_0069FE90(void *, s32);
s32 func_L00_0069BED8(s32 handle, f32 a, f32 b)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        u32 type = obj->vtable->getType(obj);
        Callback callback = (Callback)(u32)func_L00_0069FE90(D_00343620, (s32)type);
        if (callback)
            result = callback(obj, a, b);
    }
    return result;
}
