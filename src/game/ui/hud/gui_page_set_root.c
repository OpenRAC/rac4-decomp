/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad[0x14];
    s32 (*is_type)(void *, s32);
} GuiElementVtable;

typedef struct {
    u8 pad[0x8];
    GuiElementVtable *vtable;
} GuiElement;

typedef struct {
    u8 pad[0x58];
    GuiElement *roots[0x23];
} GuiPage;

extern GuiElement *gui_page_find_element(void *arg0, s32 arg1);
extern void gui_object_retain(void *arg0);
extern s32 gui_object_release(void *arg0);

extern s32 gui_element_type;

static inline GuiElement *cast_obj(GuiElement *obj) {
    if (obj != 0 && obj->vtable->is_type(obj, gui_element_type) != 0) {
        return obj;
    }
    return 0;
}

static inline GuiElement *get_slot(GuiElement **slot) {
    return *slot;
}

static inline void set_slot(GuiElement **slot, GuiElement *val) {
    if (*slot != 0) {
        gui_object_release(*slot);
    }
    *slot = val;
    gui_object_retain(val);
}

/* Puts element id element_id into empty root slot arg1 (below 35) of the page and takes a reference to
   it; returns 1 when stored. */
s32 gui_page_set_root(GuiPage **page, s32 slot, s32 element_id) {
    GuiElement *element;

    if ((u32)slot < 0x23) {
        if (get_slot(&(*page)->roots[slot]) != 0) {
            return 0;
        }
        element = cast_obj(gui_page_find_element(page, element_id));
        if (element == 0) {
            return 0;
        }
        set_slot(&(*page)->roots[slot], element);
        return 1;
    }
    return 0;
}
