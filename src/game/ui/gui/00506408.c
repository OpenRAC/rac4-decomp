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
extern Manager *func_005010E0(void);
extern Object *func_005005E8(void *, u32);
extern void ui_text_widget_set_scroll_speed(Object *, f32);
extern void func_0050EF08(Object *, s32);
extern void ui_text_widget_set_scroll_delay(Object *, s32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return func_005010E0();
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
    return valid(func_005005E8(table, id));
}
/* Sets the scroll timing of the text box with this key: the start wait, the end wait and the
   scroll step. Returns 1 when it exists. */
s32 func_00506408(u32 key, s32 start_wait, s32 end_wait, f32 step)
{
    s32 result = 0;
    Object *text_box = getTyped(key);
    if (text_box) {
        ui_text_widget_set_scroll_speed(text_box, step);
        func_0050EF08(text_box, start_wait);
        ui_text_widget_set_scroll_delay(text_box, end_wait);
        result = 1;
    }
    return result;
}
