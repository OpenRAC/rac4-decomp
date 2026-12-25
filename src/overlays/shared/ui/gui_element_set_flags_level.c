#include "common.h"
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
extern GuiManager *func_005010E0(void);
extern GuiElement *func_005005E8(void *, s32);
extern u32 D_002203D0;
/* Looks up an element by id on the current page; returns it when it has the wanted type, else 0. */
static inline GuiElement *resolve(s32 handle)
{
    GuiManager *manager;
    GuiElement *element;
    void *page;
    if (gui_manager_level[0].context)
        manager = gui_manager_level;
    else
        manager = func_005010E0();
    page = 0;
    if (manager->context)
        page = *(void **)((u32)manager->context + ((u32) * (s32 *)((char *)manager->context + 0x14) << 2));
    element = func_005005E8(page, handle);
    if (element && element->vtable->supports(element, D_002203D0))
        return element;
    return 0;
}
typedef s32 (*Callback)(GuiElement *, float *, float *);
extern char D_00343B78[];
extern Callback func_L00_006A01C0(void *, u32);
/* Sets or clears flag bits of the element with this id through the handler for its type: the
   second argument is the mask and the third whether to set. Returns the handler's result, or 0. */
s32 gui_element_set_flags_level(s32 element_id, float *mask, float *set)
{
    s32 result = 0;
    GuiElement *element = resolve(element_id);
    if (element) {
        u32 type = element->vtable->type(element);
        Callback callback = func_L00_006A01C0(D_00343B78, type);
        if (callback)
            result = callback(element, mask, set);
    }
    return result;
}
