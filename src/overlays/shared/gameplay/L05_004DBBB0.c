#include "common.h"

typedef int s128 __attribute__((mode(TI)));
extern s32 func_L00_005F1208(s128, s32);
extern void *func_L00_005F2FB8(void);
extern void *D_363038[];

/* Returns 1 when none of the ten heroes and four other listed objects stands inside the area
   picked from the vars, or when there is no area. */
s32 func_L05_004DBBB0(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 area_index;
    s32 i;
    void **p;
    void *hero;
    s32 j;
    void *other;
    u8 *base;

    if (*(u8 *)(vars + 0x54A) != 0) { area_index = *(s32 *)(vars + 0x534); } else { area_index = *(s32 *)(vars + 0x540); }
    if (area_index == -1) {
        return 1;
    }

    i = 0;
    p = D_363038;
    hero = *p;
    do {
        if (hero != 0 && func_L00_005F1208(*(s128 *)((u8 *)hero + 0xA0), area_index) == 0) {
            return 0;
        }
        p++;
        i++;
        hero = *p;
    } while (i < 10);

    j = 0;
    do {
        base = func_L00_005F2FB8();
        base += j * 4;
        other = *(void **)(base + 0x1D0);
        if (other != 0 && func_L00_005F1208(*(s128 *)((u8 *)other + 0x10), area_index) == 0) {
            return 0;
        }
        j++;
    } while (j < 4);

    return 1;
}
