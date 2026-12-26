#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;
typedef struct {
    u8 unknown0[0x14];
    s32 (*isType)(Object *, u32);
} VTable;
struct Object {
    s32 refs;
    s32 f4;
    VTable *vtable;
};
typedef struct {
    u8 unknown0[0x58];
    Object *slots[35];
} SlotTable;
typedef struct {
    SlotTable *table;
} Owner;

extern u32 gui_element_type;
extern void *gui_page_find_element(s32 *, s32);
extern void gui_object_retain(s32 *);
extern s32 gui_object_release(s32 *);

static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_element_type))
        return p;
    return NULL;
}

static inline void assign(Object **slot, Object *obj)
{
    if (*slot)
        gui_object_release(&(*slot)->refs);
    *slot = obj;
    if (obj)
        gui_object_retain(&obj->refs);
}

/* Puts element id arg2 into empty root slot arg1 (below 35) of the page and takes a reference to
   it; returns 1 when stored. */
s32 gui_page_set_root(Owner *owner, u32 index, s32 id)
{
    Object *obj;

    if (index < 35) {
        if (*(owner->table->slots + index))
            return 0;
        obj = valid(gui_page_find_element((s32 *)owner, id));
        if (obj) {
            assign(&owner->table->slots[index], obj);
            return 1;
        }
        return 0;
    }
    return 0;
}
