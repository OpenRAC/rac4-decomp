#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Object Object;
typedef struct {
    char pad[0x14];
    s32 (*isType)(Object *, u32);
} VTable;
struct Object {
    char pad[8];
    VTable *vtable;
};
typedef struct {
    s32 pad;
    char *table;
} Manager;
extern Manager gui_manager[];
extern u32 gui_text_box_type;
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
extern void ui_text_widget_set_flags(Object *, s32, s32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_text_box_type))
        return p;
    return 0;
}
static inline Object *getTyped(u32 id)
{
    Manager *m = getManager();
    char *state = m->table;
    void *table = 0;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return valid(gui_page_find_element(table, id));
}
/* Sets or clears option bits of the text box with this key. Returns 1 when it exists. */
s32 gui_text_box_set_option(u32 key, s32 mask, s32 enabled)
{
    s32 result = 0;
    Object *text_box = getTyped(key);
    if (text_box) {
        ui_text_widget_set_flags(text_box, mask, enabled);
        result = 1;
    }
    return result;
}
