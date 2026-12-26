#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int s128 __attribute__((mode(TI)));
extern s32 func_L00_005F1208(s128, s32);
extern void *func_L00_005F2FB8(void);
extern u8 *hero_pointers_short[];

/* Tests the heroes and four other objects against the area in the pvars (+0x30, -1 always
   passes). With the byte at +0x3C set, returns 1 only when all are inside; otherwise 1 when any
   is. */
s32 trigger_area_test(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 need_all;
    s32 i;
    u8 **p;
    u8 *object;
    u8 *other;

    if (*(s32 *)(vars + 0x30) == -1) {
        return 1;
    }
    object = hero_pointers_short[0];
    p = hero_pointers_short;
    need_all = *(u8 *)(vars + 0x3C) != 0;
    i = 0;
    do {
        if (object != 0) {
            s32 r = func_L00_005F1208(*(s128 *)(object + 0xA0), *(s32 *)(vars + 0x30)) != 0;
            if (r != need_all) {
                return r;
            }
        }
        p++;
        i++;
        object = *p;
    } while (i < 10);

    i = 0;
    do {
        u8 *base = func_L00_005F2FB8();
        other = *(u8 **)(base + (i << 2) + 0x1D0);
        if (other != 0) {
            s32 r = func_L00_005F1208(*(s128 *)(other + 0x10), *(s32 *)(vars + 0x30)) != 0;
            if (r != need_all) {
                return r;
            }
        }
        i++;
    } while (i < 4);
    return need_all;
}
