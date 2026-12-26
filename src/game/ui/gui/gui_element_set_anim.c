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
extern u32 gui_element_type;
extern void *gui_page_get_resource(void *);
extern void *gui_layout_get_anim(void *, s32);
static inline GuiManager *getManager(void)
{
    GuiManager *p = gui_manager;
    if (p->context)
        return p;
    return gui_manager_init();
}
static inline void *getTable(GuiManager *m)
{
    void *table = 0;
    char *state = m->context;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return table;
}
static inline GuiElement *getTyped(s32 id)
{
    GuiManager *m = getManager();
    GuiElement *obj = gui_page_find_element(getTable(m), id);
    if (obj && obj->vtable->supports(obj, gui_element_type))
        return obj;
    return 0;
}
/* Sets an element's animation index (+0x38) when the resource data has that animation, or to
   none with -1; returns 1 when stored. */
s32 gui_element_set_anim(s32 element_id, s32 anim_index)
{
    s32 result = 0;
    void *resource;
    GuiElement *obj;
    resource = gui_page_get_resource(getTable(getManager()));
    if (resource != 0) {
        obj = getTyped(element_id);
        if (obj != 0) {
            void *status;
            if (anim_index >= 0) {
                status = gui_layout_get_anim(resource, anim_index);
            } else {
                status = 0;
            }
            if (status != 0 || anim_index == -1) {
                *(s32 *)((u8 *)obj + 0x38) = anim_index;
                result = 1;
            }
        }
    }
    return result;
}
