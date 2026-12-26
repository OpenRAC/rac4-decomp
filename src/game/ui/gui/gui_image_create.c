#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 *pages[5];
    s32 current_page;
} GuiPageStack;

typedef struct {
    s32 f00;
    GuiPageStack *data;
} GuiManager;

typedef struct {
    void *pad[5];
    s32 (*supports)(void *, s32);
} GuiElementVtable;

typedef struct {
    u8 pad00[0x8];
    GuiElementVtable *vtable;
    u8 pad0C[0x46];
    s16 f52;
} GuiImageElement;

extern s32 gui_page_add_element(u32 key);
extern void *gui_page_find_element(s32 *arg0, s32 arg1);
extern void *gui_manager_init(void);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);

extern GuiManager gui_manager_short[];
extern s32 gui_image_type;

static inline GuiManager *get_mgr(void) {
    if (gui_manager_short->data != 0) {
        return gui_manager_short;
    }
    return (GuiManager *)gui_manager_init();
}

/* Adds an image element under the key to the current page, sets its position, color, size and
   image number, then clears the halfword at +0x52. Returns 1 only when every step succeeds. */
s32 gui_image_create(s32 key, u32 color, s32 image_index, f32 x, f32 y, f32 width, f32 height) {
    s32 ok = gui_page_add_element(key);
    s32 t = gui_element_set_position(key, x, y) != 0;
    GuiPageStack *tbl;
    s32 *arg;
    GuiImageElement *obj;
    GuiImageElement *casted;

    if (!ok) t = 0;
    ok = t;
    t = gui_element_set_color(key, color) != 0;
    ok = ok & t;
    t = gui_element_set_size(key, width, height) != 0;
    ok = ok & t;
    t = gui_element_set_image_index(key, image_index) != 0;
    ok = ok & t;

    tbl = get_mgr()->data;
    if (tbl != 0) {
        arg = tbl->pages[tbl->current_page];
    } else {
        arg = 0;
    }
    obj = (GuiImageElement *)gui_page_find_element(arg, key);
    if (obj != 0 && obj->vtable->supports(obj, gui_image_type) != 0) {
        casted = obj;
    } else {
        casted = 0;
    }
    casted->f52 = 0;
    return ok;
}
