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
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, s32);
extern u32 gui_image_type;
extern s32 gui_page_add_element(u32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_image_index(s32, u32);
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
    ok = gui_page_add_element(handle);
    ok = (ok != 0) & (gui_element_set_position(handle, a, b) != 0);
    done = gui_element_set_color(handle, value1) != 0;
    ok &= done;
    done = gui_element_set_size(handle, c, d) != 0;
    ok &= done;
    done = gui_element_set_image_index(handle, value2) != 0;
    ok &= done;
    resolve(handle)->f52 = 0;
    return ok;
}
