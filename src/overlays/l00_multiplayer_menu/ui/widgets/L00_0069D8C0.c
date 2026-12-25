#include "common.h"
#include "names/level_00.h"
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
extern Manager gui_manager_level[];
extern Manager *func_005010E0(void);
extern Object *func_005005E8(void *, s32);
extern u32 D_002203D0;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (gui_manager_level[0].context)
        m = gui_manager_level;
    else
        m = func_005010E0();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = func_005005E8(world, handle);
    if (obj && obj->vtable->supports(obj, D_002203D0))
        return obj;
    return 0;
}
typedef s32 (*Callback)(Object *, float *, float *);
extern char D_00343AE8[];
extern Callback func_L00_006A0550(void *, u32);
/* Looks up the GUI element with this handle and calls the handler registered for its type with
   two float pointers. Returns the handler result, or 0 when the element or handler is missing. */
s32 func_L00_0069D8C0(s32 handle, float *out_a, float *out_b)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        u32 type = obj->vtable->type(obj);
        Callback callback = func_L00_006A0550(D_00343AE8, type);
        if (callback)
            result = callback(obj, out_a, out_b);
    }
    return result;
}
