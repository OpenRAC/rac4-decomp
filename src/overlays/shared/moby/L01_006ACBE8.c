#include "common.h"
#include "names/level_01.h"

extern void *func_L00_005DEBD0(s32 arg0, s32 arg1, s32 arg2);
extern void *vehicle_class_data[];

/* Looks up an object from the first argument, stores it at the index it names and returns that index */
s32 func_L01_006ACBE8(s32 arg0) {
    s32 *p;
    s32 idx;

    p = func_L00_005DEBD0(arg0, 6, 0xD0);
    idx = *p;
    vehicle_class_data[idx] = p;
    return idx;
}
