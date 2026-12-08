/* cflags: @divpad */
#include "common.h"

typedef struct Object Object;
typedef struct ObjectVtable {
    void *unused[6];
    void (*setScale)(Object *, f32);
} ObjectVtable;
struct Object {
    u32 unknown0[2];
    ObjectVtable *vtable;
    u8 unknownC[0x54];
    f32 f60;
};

typedef struct Manager {
    void *unknown0;
    u8 *table;
} Manager;

extern Manager D_00222138[];
extern void *func_005010E0(void);
extern u8 func_00500DF0(u8 *a0);

/* Calls vtable slot 0x18 with value / n, n = (s32)(f60 * byte 0x84 of the manager table): 0 when n <= 0, 1 when value >= n. */
void func_00500100(Object *obj, f32 value)
{
    Manager *manager;
    s32 n;
    f32 ratio;

    if (D_00222138->table != 0)
        manager = D_00222138;
    else
        manager = func_005010E0();
    n = obj->f60 * func_00500DF0((u8 *)manager);
    if (n <= 0)
        ratio = 0.0f;
    else if (value >= n)
        ratio = 1.0f;
    else
        ratio = value / n;
    obj->vtable->setScale(obj, ratio);
}
