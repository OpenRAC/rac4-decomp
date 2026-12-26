#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct UiPageStack {
    s32 pages[5];
    s32 current_page;
} UiPageStack;

typedef struct UiPageOwner {
    s32 f0;
    UiPageStack *page_stack;
} UiPageOwner;

typedef struct GuiElementHandlers {
    s32 f0[5];
    s32 (*supports)(void *, s32);
} GuiElementHandlers;

typedef struct Type3 {
    s32 f0;
    s32 f4;
    GuiElementHandlers *f8;
    u32 fC_0 : 1;
} Type3;

extern UiPageOwner D_00223478[];
extern s32 gui_element_visibility_type_id;
UiPageOwner *func_L00_00698D80(void);
Type3 *func_L00_00698288(s32, s32);

/* Finds a UI element by key on the current page and, when it is of the wanted type, stores its
   low flag bit in the output; returns 1 on success. */
s32 gui_element_get_visible_level(s32 element_id, u8 *flag) {
    UiPageOwner *page_owner;
    UiPageStack *t;
    s32 page;
    Type3 *obj;
    Type3 *found;
    s32 ret = 0;

    if (D_00223478->page_stack != 0) {
        page_owner = D_00223478;
    } else {
        page_owner = func_L00_00698D80();
    }
    t = page_owner->page_stack;
    page = 0;
    if (t != 0) {
        page = t->pages[t->current_page];
    }
    obj = func_L00_00698288(page, element_id);
    if (obj != 0 && obj->f8->supports(obj, gui_element_visibility_type_id) != 0) {
        found = obj;
    } else {
        found = 0;
    }
    if (found != 0) {
        *flag = found->fC_0;
        ret = 1;
    }
    return ret;
}
