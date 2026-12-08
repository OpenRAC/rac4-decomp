#include "common.h"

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

extern u32 D_00220BE8;
extern void *func_005005E8(s32 *, s32);
extern void func_005015B8(s32 *);
extern s32 func_005015C8(s32 *);

static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, D_00220BE8))
        return p;
    return NULL;
}

static inline void assign(Object **slot, Object *obj)
{
    if (*slot)
        func_005015C8(&(*slot)->refs);
    *slot = obj;
    if (obj)
        func_005015B8(&obj->refs);
}

/* Resolve id and store it in slot index of the owner's table, swapping the references. */
s32 func_00500CF0__pal(Owner *owner, u32 index, s32 id)
{
    Object *obj;

    if (index < 35) {
        if (*(owner->table->slots + index))
            return 0;
        obj = valid(func_005005E8((s32 *)owner, id));
        if (obj) {
            assign(&owner->table->slots[index], obj);
            return 1;
        }
        return 0;
    }
    return 0;
}
