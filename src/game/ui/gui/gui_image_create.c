#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 *f00[5];
    s32 f14;
} Type2;

typedef struct {
    s32 f00;
    Type2 *f04;
} Type1;

typedef struct {
    void *pad[5];
    s32 (*f14)(void *, s32);
} Type3Vtable;

typedef struct {
    u8 pad00[0x8];
    Type3Vtable *vtable;
    u8 pad0C[0x46];
    s16 f52;
} Type3;

extern s32 func_00430E80(u32 key);
extern void *func_005005E8(s32 *arg0, s32 arg1);
extern void *func_005010E0(void);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);

extern Type1 D_222038[];
extern s32 gui_image_type;

static inline Type1 *get_mgr(void) {
    if (D_222038->f04 != 0) {
        return D_222038;
    }
    return (Type1 *)func_005010E0();
}

/* Adds an image element under the key to the current page, sets its position, color, size and
   image number, then clears the halfword at +0x52. Returns 1 only when every step succeeds. */
s32 gui_image_create(s32 key, u32 color, s32 image_index, f32 x, f32 y, f32 width, f32 height) {
    s32 ok = func_00430E80(key);
    s32 t = gui_element_set_position(key, x, y) != 0;
    Type2 *tbl;
    s32 *arg;
    Type3 *obj;
    Type3 *casted;

    if (!ok) t = 0;
    ok = t;
    t = gui_element_set_color(key, color) != 0;
    ok = ok & t;
    t = gui_element_set_size(key, width, height) != 0;
    ok = ok & t;
    t = gui_element_set_image_index(key, image_index) != 0;
    ok = ok & t;

    tbl = get_mgr()->f04;
    if (tbl != 0) {
        arg = tbl->f00[tbl->f14];
    } else {
        arg = 0;
    }
    obj = (Type3 *)func_005005E8(arg, key);
    if (obj != 0 && obj->vtable->f14(obj, gui_image_type) != 0) {
        casted = obj;
    } else {
        casted = 0;
    }
    casted->f52 = 0;
    return ok;
}
