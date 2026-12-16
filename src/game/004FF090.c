/* cflags: @divpad */
#include "common.h"

typedef struct Manager {
    void *unknown0;
    u8 *table;
} Manager;

typedef struct Object Object;
typedef struct {
    u8 unknown0[0x18];
    void (*set_ratio)(Object *, f32);
} ObjectVtable;
struct Object {
    u32 unknown0[2];
    ObjectVtable *vtable;
    u8 unknownC[0x54];
    f32 scale;
};

extern Manager D_00222038[];
extern Manager *func_005010E0(void);
extern s32 func_00500DF0(Manager *);

static inline Manager *get_manager(void)
{
    Manager *manager = D_00222038;
    if (manager->table) {
        return manager;
    }
    return func_005010E0();
}

void func_004FF090(Object *obj, f32 value)
{
    s32 total = obj->scale * (f32)func_00500DF0(get_manager());
    f32 ratio;

    if (total <= 0) {
        ratio = 0.0f;
    } else {
        f32 t = total;
        ratio = 1.0f;
        if (!(t <= value)) {
            ratio = value;
            ratio = ratio / t;
        }
    }
    obj->vtable->set_ratio(obj, ratio);
}
