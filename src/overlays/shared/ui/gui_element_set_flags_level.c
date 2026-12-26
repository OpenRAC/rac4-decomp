#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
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
extern GuiManager gui_manager_level[];
extern GuiManager *gui_manager_init(void);
extern GuiElement *gui_page_find_element(void *, s32);
extern u32 gui_element_type_key;
/* Looks up an element by id on the current page; returns it when it has the wanted type, else 0. */
static inline GuiElement *resolve(s32 handle)
{
    GuiManager *manager;
    GuiElement *element;
    void *page;
    if (gui_manager_level[0].context)
        manager = gui_manager_level;
    else
        manager = gui_manager_init();
    page = 0;
    if (manager->context)
        page = *(void **)((u32)manager->context + ((u32) * (s32 *)((char *)manager->context + 0x14) << 2));
    element = gui_page_find_element(page, handle);
    if (element && element->vtable->supports(element, gui_element_type_key))
        return element;
    return 0;
}
typedef s32 (*Callback)(GuiElement *, float *, float *);
extern char gui_set_flags_handlers_level[];
extern Callback gui_handlers_find_flags_level(void *, u32);
/* Sets or clears flag bits of the element with this id through the handler for its type: the
   second argument is the mask and the third whether to set. Returns the handler's result, or 0. */
s32 gui_element_set_flags_level(s32 element_id, float *mask, float *set)
{
    s32 result = 0;
    GuiElement *element = resolve(element_id);
    if (element) {
        u32 type = element->vtable->type(element);
        Callback callback = gui_handlers_find_flags_level(gui_set_flags_handlers_level, type);
        if (callback)
            result = callback(element, mask, set);
    }
    return result;
}
