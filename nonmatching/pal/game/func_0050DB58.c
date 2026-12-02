/* Not matching yet. BYTES 8/468 (4 words differ).
 * Differing instruction offsets include 0x104, 0x11C, 0x16C, 0x170.
 * Reproduce with
 * python tools/check_func.py --version pal func_0050DB58 nonmatching/pal/game/func_0050DB58.c --diff
 */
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
};
typedef struct {
    s32 f0;
    void *context;
} Manager;
typedef struct {
    u8 pad0[0x40];
    Object *slots[104];
    s32 f1E0, f1E4;
    s32 count;
} Type1;
extern Manager D_00222138[];
extern Manager *func_00502150(void);
extern Object *func_00501658(void *, u32);
extern void func_00502628(Object *);
extern s32 func_00502638(Object *);
extern u32 D_00220BE8;
static inline Object *resolve(u32 handle)
{
    Manager *m;
    Object *obj;
    void *world;
    if (D_00222138[0].context)
        m = D_00222138;
    else
        m = func_00502150();
    world = 0;
    if (m->context)
        world = *(void **)((u32)m->context + ((u32) * (s32 *)((char *)m->context + 0x14) << 2));
    obj = func_00501658(world, handle);
    if (obj && obj->vtable->supports(obj, D_00220BE8))
        return obj;
    return 0;
}
s32 func_0050DB58(Type1 *arg0, u32 handle, s32 index)
{
    s32 result = 0;
    Object *obj;
    s32 found;
    s32 i;
    s32 j;
    Object *prev;
    Object **p;

    if (arg0->count < 104) {
        obj = resolve(handle);
        if (obj) {
            found = 0;
            for (j = 0; j < arg0->count; j++) {
                if (arg0->slots[j] == obj)
                    found++;
            }
            if (!found && arg0->count >= index && index < 104) {
                i = arg0->count - 1;
                if (index == arg0->count) {
                    p = (Object **)((u8 *)arg0 + ((u32)index << 2) + 0x40);
                } else {
                    for (; i >= index; i--) {
                        Object **q = &arg0->slots[i];
                        prev = q[0];
                        if (q[1])
                            func_00502638(q[1]);
                        q[1] = prev;
                        if (prev)
                            func_00502628(prev);
                    }
                    p = (Object **)((u8 *)arg0 + ((u32)index << 2) + 0x40);
                }
                if (*p)
                    func_00502638(*p);
                *p = obj;
                if (obj)
                    func_00502628(obj);
                result = 1;
                arg0->count++;
            }
        }
    }
    return result;
}
