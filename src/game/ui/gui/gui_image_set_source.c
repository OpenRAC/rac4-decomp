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
extern u32 gui_image_type;
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
extern void ui_image_widget_set_source(Object *, u32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_image_type))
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
/* Sets the image source of the image element with this key and resets its four colors to
   0x80808080. Returns 1 when the element exists. */
s32 gui_image_set_source(u32 key, u32 source)
{
    s32 result = 0;
    Object *image = getTyped(key);
    if (image) {
        result = 1;
        ui_image_widget_set_source(image, source);
    }
    return result;
}
