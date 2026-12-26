#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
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
extern u32 D_00220AB8;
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
    if (obj && obj->vtable->supports(obj, D_00220AB8))
        return obj;
    return 0;
}
typedef s32 (*Callback)(GuiElement *, s32, s32, s32, s32);
extern char gui_set_corner_colors_handlers[];
extern Callback gui_handlers_find_int4(void *, u32);
/* Finds the element with this key in the current page and calls the four-color handler
   registered for its type. Returns the handler's result, or 0 when there is no such element or
   handler. */
s32 gui_element_set_corner_colors(s32 handle, s32 color0, s32 color1, s32 color2, s32 color3)
{
    s32 result = 0;
    GuiElement *element = resolve(handle);
    if (element) {
        u32 type = element->vtable->type(element);
        Callback method = gui_handlers_find_int4(gui_set_corner_colors_handlers, type);
        if (method)
            result = method(element, color0, color1, color2, color3);
    }
    return result;
}
