/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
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
s32 gui_text_box_set_options(u32 id, s32 f4, s32 f20, s32 f8, s32 f10, s32 f40, s32 f80, s32 f100, u8 f200) STACK_ARGS;

/* Sets or clears the eight option bits (0x4 to 0x200) of the text box with this key, one
   argument per bit. Returns 1 when there is such a text box, else 0. */
s32 gui_text_box_set_options(u32 key, s32 opt_4, s32 opt_20, s32 opt_8, s32 opt_10, s32 opt_40, s32 opt_80, s32 opt_100, u8 opt_200)
{
    s32 result = 0;
    Object *text_box = getTyped(key);
    if (text_box) {
        result = 1;
        ui_text_widget_set_flags(text_box, 0x4, opt_4);
        ui_text_widget_set_flags(text_box, 0x8, opt_8);
        ui_text_widget_set_flags(text_box, 0x10, opt_10);
        ui_text_widget_set_flags(text_box, 0x20, opt_20);
        ui_text_widget_set_flags(text_box, 0x40, opt_40);
        ui_text_widget_set_flags(text_box, 0x80, opt_80);
        ui_text_widget_set_flags(text_box, 0x100, opt_100);
        ui_text_widget_set_flags(text_box, 0x200, opt_200);
    }
    return result;
}
