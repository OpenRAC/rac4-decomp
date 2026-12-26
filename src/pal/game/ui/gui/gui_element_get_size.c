#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct GuiElement GuiElement;
typedef struct GuiElementVtable {
    void *unused[3];
    u32 (*type)(GuiElement *);
    void *f10;
    s32 (*supports)(GuiElement *, u32);
} GuiElementVtable;
struct GuiElement {
    s32 f0, f4;
    GuiElementVtable *vtable;
};
typedef struct {
    s32 f0;
    void *context;
} GuiManager;
extern GuiManager gui_manager[];
extern GuiManager *gui_manager_init(void);
extern GuiElement *gui_page_find_element(void *, s32);
extern u32 D_00220B50;
static inline GuiElement *resolve(s32 handle)
{
    GuiManager *m;
    GuiElement *obj;
    void *world;
    if (gui_manager[0].context)
        m = gui_manager;
    else
        m = gui_manager_init();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = gui_page_find_element(world, handle);
    if (obj && obj->vtable->supports(obj, D_00220B50))
        return obj;
    return 0;
}
typedef s32 (*Callback)(GuiElement *, float *, float *);
extern char gui_get_size_handlers[];
extern Callback gui_handlers_find_out_float2(void *, u32);
/* Writes an element's width and height to a and height through the handler for its type; returns 1 on
   success. */
s32 gui_element_get_size(s32 element_id, float *width, float *height)
{
    s32 result = 0;
    GuiElement *obj = resolve(element_id);
    if (obj) {
        u32 type = obj->vtable->type(obj);
        Callback callback = gui_handlers_find_out_float2(gui_get_size_handlers, type);
        if (callback)
            result = callback(obj, width, height);
    }
    return result;
}
