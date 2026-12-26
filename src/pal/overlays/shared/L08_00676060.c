#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 (*fC)(void *);
    s32 f10;
    s32 f14;
    s32 f18;
    void (*late_update)(void *);
} GroupHandler;

extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern u8 *D_L08_00222714;
extern s32 moby_group_max;
extern u16 *moby_group_lists_l08[];

/* Walks the id list for entry a: for each object whose callback 0xC returns 0, runs its callback 0x1C. */
void func_L08_00676060(s32 a) {
    u16 *p;
    u8 *obj;
    GroupHandler *cb;

    if (a == -1) {
        return;
    }
    p = moby_group_lists_l08[a];
    if ((a & 0xFF) == 0xFF) {
        return;
    }
    if (moby_group_max < a) {
        return;
    }
    if (p == 0) {
        return;
    }
    do {
        obj = D_L08_00222714 + ((*p & 0x7FFF) << 8);
        if (obj == 0) {
            return;
        }
        cb = class_vtable_get(*(s16 *)(obj + 0xBC), 0xC, 0x28);
        if (cb != 0) {
            if (cb->fC(obj) == 0) {
                cb->late_update(obj);
            }
        }
        p++;
        if ((a & 0xFF) == 0xFF) {
            return;
        }
        if (moby_group_max < a) {
            return;
        }
        if (p == 0) {
            return;
        }
    } while ((s16)p[-1] >= 0 || p == moby_group_lists_l08[a]);
}
