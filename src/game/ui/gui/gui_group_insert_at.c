#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Object Object;
typedef struct GuiElementVtable {
    void *unused[3];
    u32 (*type)(Object *);
    void *f10;
    s32 (*supports)(Object *, u32);
} GuiElementVtable;
struct Object {
    s32 f0, f4;
    GuiElementVtable *vtable;
    struct {
        u32 f0 : 1;
        u32 rest : 31;
    } flags;
};
typedef struct {
    s32 f0;
    void *context;
} GuiManager;
extern GuiManager gui_manager_short[];
extern void *gui_manager_init(void);
extern void *gui_page_find_element(s32 *, s32);
extern u32 gui_element_type;
static inline Object *resolve(s32 handle)
{
    GuiManager *m;
    Object *obj;
    void *world;
    if (gui_manager_short[0].context)
        m = gui_manager_short;
    else
        m = gui_manager_init();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = gui_page_find_element(world, handle);
    if (obj && obj->vtable->supports(obj, gui_element_type))
        return obj;
    return 0;
}
typedef struct {
    u8 pad0[0x40];
    Object *children[104];
    s32 f1E0, f1E4;
    s32 count;
} GuiGroup;

extern void gui_object_retain(s32 *);
extern s32 gui_object_release(s32 *);

/* Inserts the element with this key into a group's child list at the index, unless the list is
   full (104) or already holds it. Returns 1 on success. */
s32 gui_group_insert_at(GuiGroup *group, u32 key, s32 index)
{
    s32 result = 0;
    Object *child;
    s32 found;
    s32 i;
    s32 j;
    Object *prev;
    Object **p;

    if (group->count < 104) {
        child = resolve(key);
        if (child) {
            found = 0;
            for (j = 0; j < group->count; j++) {
                if (group->children[j] == child)
                    found++;
            }
            if (!found && group->count >= index && index < 104) {
                i = group->count - 1;
                if (index == group->count) {
                    p = (Object **)(((u32)index << 2) + (u32)group);
                } else {
                    for (; i >= index; i--) {
                        Object **q = &group->children[i];
                        prev = q[0];
                        if (q[1])
                            gui_object_release(&q[1]->f0);
                        q[1] = prev;
                        if (prev)
                            gui_object_retain(&prev->f0);
                    }
                    p = (Object **)(((u32)index << 2) + (u32)group);
                }
                p = (Object **)((u8 *)p + 0x40);
                if (*p)
                    gui_object_release(&(*p)->f0);
                *p = child;
                if (child)
                    gui_object_retain(&child->f0);
                result = 1;
                group->count++;
            }
        }
    }
    return result;
}
