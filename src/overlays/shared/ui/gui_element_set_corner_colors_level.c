#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct GuiElement GuiElement;
typedef struct {
    char pad[0xC];
    u32 (*getType)(GuiElement *);
    s32 pad10;
    s32 (*isType)(GuiElement *, u32);
} GuiElementVtable;
struct GuiElement {
    char pad[8];
    GuiElementVtable *vtable;
};

typedef struct {
    s32 pad;
    char *table;
} GuiManager;
extern GuiManager gui_manager_level[];
extern u32 gui_element_type_key;
extern GuiManager *gui_manager_init(void);
extern GuiElement *gui_page_find_element(void *, u32);
typedef s32 (*Callback)(GuiElement *, s32, s32, s32, s32);
extern Callback gui_handlers_find_int4_level(void *, u32);
/* Returns the GUI manager, initializing it first when it has no data. */
static inline GuiManager *getManager(void)
{
    GuiManager *manager = gui_manager_level;
    if (manager->table)
        return manager;
    return gui_manager_init();
}
/* Returns the element when it passes its type check, else 0. */
static inline GuiElement *valid(GuiElement *element)
{
    if (element && element->vtable->isType(element, gui_element_type_key))
        return element;
    return 0;
}
/* Looks up an element by id on the current page; returns it when it has the wanted type, else 0. */
static inline GuiElement *getTyped(u32 id)
{
    GuiManager *manager = getManager();
    char *data = manager->table;
    void *page = 0;
    if (data)
        page = *(void **)(data + (*(s32 *)(data + 0x14) << 2));
    return valid(gui_page_find_element(page, id));
}
extern char gui_set_corner_colors_handlers_level[];
/* Returns the handler registered for an element type, or null. */
static inline Callback handler(u32 type_id)
{
    return gui_handlers_find_int4_level(gui_set_corner_colors_handlers_level, type_id);
}
/* Finds the element with this id in the current page and passes it four corner colors through
   the handler registered for its type. Returns the handler's result, or 0. */
s32 gui_element_set_corner_colors_level(u32 element_id, s32 color0, s32 color1, s32 color2, s32 color3)
{
    s32 result = 0;
    GuiElement *element = getTyped(element_id);
    if (element) {
        Callback callback = handler(element->vtable->getType(element));
        if (callback)
            result = callback(element, color0, color1, color2, color3);
    }
    return result;
}
