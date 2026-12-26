#include "common.h"
#include "names/level_02.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct Moby {
    char _p0[0x10];
    s128 v10;
    char _p20[0x100 - 0x20];
} Moby;

typedef struct AreaTriggerVars {
    char _p0[0x6C];
    s32 cuboid_index;
    s32 watched_moby_index;
} AreaTriggerVars;

typedef struct AreaTriggerMoby {
    char _p0[0xAC];
    AreaTriggerVars *vars;
} AreaTriggerMoby;

extern s32 func_L00_005F1208(s128, s32);
extern Moby *moby_array;
extern u8 *hero_list_short[];

/* Looks up the object's entry in the 10-slot table at `hero_list_short` (or the indexed table) and tests it. */
s32 func_L02_00493FB8(AreaTriggerMoby *arg0) {
    AreaTriggerVars *p;
    u8 **slot;
    u8 *cur;
    s32 i;
    s32 idx;

    p = arg0->vars;
    idx = p->watched_moby_index;
    if (idx != -1) {
        return func_L00_005F1208(moby_array[idx].v10, p->cuboid_index) != 0;
    }
    i = 0;
    slot = &hero_list_short[0];
    cur = hero_list_short[0];
    do {
        if (cur != 0) {
            if (func_L00_005F1208(*(s128 *)(cur + 0xA0), p->cuboid_index) != 0) {
                return 1;
            }
        }
        slot++;
        i++;
        cur = *slot;
    } while (i < 0xA);
    return 0;
}
