#include "common.h"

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
extern Manager D_00222138[];
extern void *func_005010E0(void);
extern void *func_005005E8(s32 *, s32);
extern u32 D_00220BE8;
static inline Object *resolve(s32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (D_00222138[0].context)
        m = D_00222138;
    else
        m = func_005010E0();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = func_005005E8(world, handle);
    if (obj && obj->vtable->supports(obj, D_00220BE8))
        return obj;
    return 0;
}
s32 func_00506000(s32 handle, s32 enabled)
{
    s32 result = 0;
    Object *obj = resolve(handle);
    if (obj) {
        result = 1;
        if (enabled)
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
extern s32 func_005015C8(s32 *);

/* Insert a resolved object and update the references as the list shifts. */
s32 func_0050DB58(ObjectList *list, u32 handle, s32 index)
{
    s32 result = 0;
    Object *obj;
    s32 found;
    s32 i;
    s32 j;
    Object *prev;
    Object **p;

    if (list->count < 104) {
        obj = resolve(handle);
        if (obj) {
            found = 0;
            for (j = 0; j < list->count; j++) {
                if (list->slots[j] == obj)
                    found++;
            }
            if (!found && list->count >= index && index < 104) {
                i = list->count - 1;
                if (index == list->count) {
                    p = (Object **)(((u32)index << 2) + (u32)list);
                } else {
                    for (; i >= index; i--) {
                        Object **q = &list->slots[i];
                        prev = q[0];
                        if (q[1])
                            func_005015C8(&q[1]->f0);
                        q[1] = prev;
                        if (prev)
                            func_005015B8(&prev->f0);
                    }
                    p = (Object **)(((u32)index << 2) + (u32)list);
                }
                p = (Object **)((u8 *)p + 0x40);
                if (*p)
                    func_005015C8(&(*p)->f0);
                *p = obj;
                if (obj)
                    func_005015B8(&obj->f0);
                result = 1;
                list->count++;
            }
        }
    }
    return result;
}
