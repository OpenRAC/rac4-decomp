#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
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
    u8 unkC[0x52 - 0xC];
    s16 f52;
};
typedef struct {
    s32 f0;
    void *context;
} Manager;
extern Manager gui_manager[];
extern Manager *func_00502150(void);
extern Object *func_00501658(void *, s32);
extern u32 gui_image_type;
extern s32 func_00431308(u32);
extern s32 func_005052D0(s32, f32, f32);
extern s32 func_005063C0(s32, u32);
extern s32 func_00506978(s32, f32, f32);
extern s32 func_00506590(s32, u32);
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (gui_manager[0].context)
        m = gui_manager;
    else
        m = func_00502150();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = func_00501658(world, handle);
    if (obj && obj->vtable->supports(obj, gui_image_type))
        return obj;
    return 0;
}
/* Adds an image element under the key to the current page, sets its position, color, size and
   image number, then clears the halfword at +0x52. Returns 1 only when every step succeeds. */
s32 gui_image_create(s32 handle, u32 value1, u32 value2, f32 a, f32 b, f32 c, f32 d)
{
    s32 ok;
    s32 done;
    ok = func_00431308(handle);
    ok = (ok != 0) & (func_005052D0(handle, a, b) != 0);
    done = func_005063C0(handle, value1) != 0;
    ok &= done;
    done = func_00506978(handle, c, d) != 0;
    ok &= done;
    done = func_00506590(handle, value2) != 0;
    ok &= done;
    resolve(handle)->f52 = 0;
    return ok;
}
