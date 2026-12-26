/* cflags:  */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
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
static inline GuiManager *getManager(void)
{
    GuiManager *p = gui_manager_level;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline GuiElement *valid(GuiElement *p)
{
    if (p && p->vtable->isType(p, gui_element_type_key))
        return p;
    return 0;
}
static inline GuiElement *getTyped(u32 id)
{
    GuiManager *m = getManager();
    char *state = m->table;
    void *table = 0;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return valid(gui_page_find_element(table, id));
}
extern char gui_set_corner_colors_handlers_level[];
static inline Callback handler(u32 kind)
{
    return gui_handlers_find_int4_level(gui_set_corner_colors_handlers_level, kind);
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