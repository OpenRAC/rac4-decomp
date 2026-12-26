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
typedef s32 (*Callback)(GuiElement *, u32);
extern char gui_set_color_handlers[];
extern Callback gui_handlers_find_word(void *, u32);
/* Finds the element with this key in the current page and calls the set-color handler registered
   for its type. Returns the handler's result, or 0 when there is no such element or handler. */
s32 gui_element_set_color(s32 handle, u32 color)
{
    s32 result = 0;
    GuiElement *element = resolve(handle);
    if (element) {
        u32 type = element->vtable->type(element);
        Callback method = gui_handlers_find_word(gui_set_color_handlers, type);
        if (method)
            result = method(element, color);
    }
    return result;
}
