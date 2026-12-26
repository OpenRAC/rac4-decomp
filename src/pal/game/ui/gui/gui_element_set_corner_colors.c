#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct GuiElement GuiElement;
typedef struct {
    char pad[0xC];
    u32 (*getType)(GuiElement *);
    s32 pad10;
    s32 (*isType)(GuiElement *, u32);
} VTable;
struct GuiElement {
    char pad[8];
    VTable *vtable;
};

typedef struct {
    s32 pad;
    char *table;
} GuiManager;
extern GuiManager gui_manager[];
extern u32 D_00220B50;
extern GuiManager *gui_manager_init(void);
extern GuiElement *gui_page_find_element(void *, u32);
typedef s32 (*Callback)(GuiElement *, s32, s32, s32, s32);
extern Callback gui_handlers_find_int4(void *, u32);
static inline GuiManager *getManager(void)
{
    GuiManager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline GuiElement *valid(GuiElement *p)
{
    if (p && p->vtable->isType(p, D_00220B50))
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
extern char gui_set_corner_colors_handlers[];
static inline Callback handler(u32 kind)
{
    return gui_handlers_find_int4(gui_set_corner_colors_handlers, kind);
}
/* Finds the element with this key in the current page and calls the four-color handler
   registered for its type. Returns the handler's result, or 0 when there is no such element or
   handler. */
s32 gui_element_set_corner_colors(u32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 result = 0;
    GuiElement *p = getTyped(id);
    if (p) {
        Callback callback = handler(p->vtable->getType(p));
        if (callback)
            result = callback(p, arg1, arg2, arg3, arg4);
    }
    return result;
}
