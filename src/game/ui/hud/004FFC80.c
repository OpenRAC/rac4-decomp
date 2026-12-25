/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad[0x14];
    s32 (*f14)(void *, s32);
} TypeVtable;

typedef struct {
    u8 pad[0x8];
    TypeVtable *f8;
} TypeObj;

typedef struct {
    u8 pad[0x58];
    TypeObj *f58[0x23];
} Type1;

extern TypeObj *func_005005E8(void *arg0, s32 arg1);
extern void func_005015B8(void *arg0);
extern s32 gui_object_release(void *arg0);

extern s32 gui_element_type;

static inline TypeObj *cast_obj(TypeObj *obj) {
    if (obj != 0 && obj->f8->f14(obj, gui_element_type) != 0) {
        return obj;
    }
    return 0;
}

static inline TypeObj *get_slot(TypeObj **slot) {
    return *slot;
}

static inline void set_slot(TypeObj **slot, TypeObj *val) {
    if (*slot != 0) {
        gui_object_release(*slot);
    }
    *slot = val;
    func_005015B8(val);
}

/* Puts element id element_id into empty root slot arg1 (below 35) of the page and takes a reference to
   it; returns 1 when stored. */
s32 func_004FFC80(Type1 **page, s32 slot, s32 element_id) {
    TypeObj *element;

    if ((u32)slot < 0x23) {
        if (get_slot(&(*page)->f58[slot]) != 0) {
            return 0;
        }
        element = cast_obj(func_005005E8(page, element_id));
        if (element == 0) {
            return 0;
        }
        set_slot(&(*page)->f58[slot], element);
        return 1;
    }
    return 0;
}
