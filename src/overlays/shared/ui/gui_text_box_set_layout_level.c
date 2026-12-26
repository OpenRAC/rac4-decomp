#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct GuiElement GuiElement;
typedef struct {
    char pad[0x14];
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
extern u32 gui_text_box_type_level;
extern GuiManager *gui_manager_init(void);
extern GuiElement *gui_page_find_element(void *, u32);
extern void ui_text_widget_set_alignment(GuiElement *, s32, s32);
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
    if (element && element->vtable->isType(element, gui_text_box_type_level))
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
/* Sets the two alignment option bits of the text box with this id from horizontal and vertical
   values of 0 or 1. Returns 1 when the text box exists. */
s32 gui_text_box_set_layout_level(u32 element_id, s32 horizontal, s32 vertical)
{
    s32 result = 0;
    GuiElement *text_box = getTyped(element_id);
    if (text_box) {
        ui_text_widget_set_alignment(text_box, horizontal, vertical);
        result = 1;
    }
    return result;
}
