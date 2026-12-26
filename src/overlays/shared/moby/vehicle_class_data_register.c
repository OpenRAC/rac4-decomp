#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32 arg0, s32 arg1, s32 arg2);
extern void *vehicle_class_data[];

/* Looks up an object from the first argument, stores it at the index it names and returns that index */
s32 vehicle_class_data_register(s32 arg0) {
    s32 *p;
    s32 idx;

    p = func_L00_005DEBD0(arg0, 6, 0xD0);
    idx = *p;
    vehicle_class_data[idx] = p;
    return idx;
}
