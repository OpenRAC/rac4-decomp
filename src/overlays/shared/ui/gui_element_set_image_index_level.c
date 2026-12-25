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
typedef s32 (*Callback)(GuiElement *, u32);
extern char D_003439C8[];
extern Callback gui_handlers_find_word_level(void *, u32);
/* Finds the element with this id in the current page and passes it an image index through the
   handler registered for its type. Returns the handler's result, or 0. */
s32 gui_element_set_image_index_level(s32 element_id, u32 image_index)
{
    s32 result = 0;
    GuiElement *element = resolve(element_id);
    if (element) {
        u32 type = element->vtable->type(element);
        Callback callback = gui_handlers_find_word_level(D_003439C8, type);
        if (callback)
            result = callback(element, image_index);
    }
    return result;
}
