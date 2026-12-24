#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 (*fC)(void *);
    s32 f10;
    s32 f14;
    s32 f18;
    void (*f1C)(void *);
} ActionCallback;

extern void *func_0046D428(s32 object_class, s32 selector, s32 unused);
extern u8 *D_00222694;
extern s32 D_002226E0;
extern u16 *D_L08_00288A20[];

/* Walks the id list for entry a: for each object whose callback 0xC returns 0, runs its callback 0x1C. */
void func_L08_00670FB8(s32 a) {
    u16 *p;
    u8 *obj;
    ActionCallback *cb;

    if (a == -1) {
        return;
    }
    p = D_L08_00288A20[a];
    if ((a & 0xFF) == 0xFF) {
        return;
    }
    if (D_002226E0 < a) {
        return;
    }
    if (p == 0) {
        return;
    }
    do {
        obj = D_00222694 + ((*p & 0x7FFF) << 8);
        if (obj == 0) {
            return;
        }
        cb = func_0046D428(*(s16 *)(obj + 0xBC), 0xC, 0x28);
        if (cb != 0) {
            if (cb->fC(obj) == 0) {
                cb->f1C(obj);
            }
        }
        p++;
        if ((a & 0xFF) == 0xFF) {
            return;
        }
        if (D_002226E0 < a) {
            return;
        }
        if (p == 0) {
            return;
        }
    } while ((s16)p[-1] >= 0 || p == D_L08_00288A20[a]);
}
