#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;
typedef struct Vtable {
    void *unused[3];
    u32 (*type)(Object *);
    void *f10;
    s32 (*supports)(Object *, u32);
} Vtable;
struct Object {
    s32 f0, f4;
    Vtable *vtable;
    struct {
        u32 f0 : 1;
        u32 rest : 31;
    } flags;
};
typedef struct {
    s32 f0;
    void *context;
} Manager;
extern Manager gui_manager[];
extern void *func_005010E0(void);
extern void *gui_timeline_update(s32 *, s32);
extern u32 gui_element_type;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (gui_manager[0].context)
        m = gui_manager;
    else
        m = func_005010E0();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = gui_timeline_update(world, handle);
    if (obj && obj->vtable->supports(obj, gui_element_type))
        return obj;
    return 0;
}
/* Sets or clears the visible bit of an element's flags; returns 0 when there is no such element. */
s32 func_00506000(s32 handle, s32 visible)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        result = 1;
        if (visible)
            obj->flags.f0 = 1;
        else
            obj->flags.f0 = 0;
    }
    return result;
}

typedef struct {
    u8 pad0[0x40];
    Object *slots[104];
    s32 f1E0, f1E4;
    s32 count;
} ObjectList;

extern void func_005015B8(s32 *);
extern s32 gui_object_release(s32 *);

/* Inserts the element with this key into a group's child list at the index, unless the list is
   full (104) or already holds it. Returns 1 on success. */
s32 gui_group_insert_at(ObjectList *group, u32 key, s32 index)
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
                if (group->slots[j] == child)
                    found++;
            }
            if (!found && group->count >= index && index < 104) {
                i = group->count - 1;
                if (index == group->count) {
                    p = (Object **)(((u32)index << 2) + (u32)group);
                } else {
                    for (; i >= index; i--) {
                        Object **q = &group->slots[i];
                        prev = q[0];
                        if (q[1])
                            gui_object_release(&q[1]->f0);
                        q[1] = prev;
                        if (prev)
                            func_005015B8(&prev->f0);
                    }
                    p = (Object **)(((u32)index << 2) + (u32)group);
                }
                p = (Object **)((u8 *)p + 0x40);
                if (*p)
                    gui_object_release(&(*p)->f0);
                *p = child;
                if (child)
                    func_005015B8(&child->f0);
                result = 1;
                group->count++;
            }
        }
    }
    return result;
}
