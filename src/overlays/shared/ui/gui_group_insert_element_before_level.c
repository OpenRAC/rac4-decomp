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
extern u32 gui_group_type_level;
extern GuiManager *gui_manager_init(void);
extern GuiElement *gui_page_find_element(void *, u32);
extern s32 gui_group_insert_before(GuiElement *, u32, s32);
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
    if (element && element->vtable->isType(element, gui_group_type_level))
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
/* Inserts the element with the child id into the group, in front of the element given by the
   third id. Returns 1 on success. */
s32 gui_group_insert_element_before_level(u32 group_id, u32 child_id, s32 before_id)
{
    s32 result = 0;
    GuiElement *group = getTyped(group_id);
    if (group)
        result = gui_group_insert_before(group, child_id, before_id);
    return result;
}
