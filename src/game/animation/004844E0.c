#include "common.h"
typedef struct Object Object;
typedef struct {
    char pad[0x38];
    u64 *first;
    u64 *second;
    char pad40[0x1C];
    Object *held;
} Data;
extern Data *func_004765F0(Object *);
extern void func_00484320(Object *, u64 *);
static inline s32 initialized(u64 *p)
{
    return *p != 0;
}
/* Stores a moby's two animation set tables in its motion data and classifies the animations into
   each table that is still empty, using the carried moby for the second. */
void func_004844E0(Object *moby, u64 *own_sets, u64 *held_sets)
{
    Data *motion = func_004765F0(moby);
    if (motion) {
        motion->second = held_sets;
        motion->first = own_sets;
        if (own_sets && !initialized(own_sets))
            func_00484320(moby, own_sets);
        if (motion->held && motion->second && !initialized(motion->second))
            func_00484320(motion->held, motion->second);
    }
}
