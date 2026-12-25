#include "common.h"
#include "names/levels.h"

extern void mp_widget_init(void *arg0, void *arg1);

/* Initializes the base widget, fills up to 16 row elements and two word arrays, and adopts up to
   256 child widgets from the descriptor, notifying those not in state 3. */
void func_L00_00712630(u8 *menu, u8 *desc) {
    s32 i;
    s32 *p;
    u8 *obj;

    mp_widget_init(menu, desc);
    *(s32 *)(menu + 0x5C) = *(s32 *)(desc + 0x40);
    if (*(s32 *)(menu + 0x5C) > 0x10) {
        *(s32 *)(menu + 0x5C) = 0x10;
    }
    for (i = 0; i < *(s32 *)(menu + 0x5C); i++) {
        p = *(s32 **)(desc + 0x44);
        if (p != 0) {
            ((s32 *)(menu + 0x60))[i] = p[i];
        } else {
            ((u32 *)(menu + 0x60))[i] = 0xFFFFFFFF;
        }
        p = *(s32 **)(desc + 0x48);
        if (p != 0) {
            ((s32 *)(menu + 0xA0))[i] = p[i];
        } else {
            ((s32 *)(menu + 0xA0))[i] = 0;
        }
        p = *(s32 **)(desc + 0x4C);
        if (p != 0) {
            ((s32 *)(menu + 0xE0))[i] = p[i];
        } else {
            ((s32 *)(menu + 0xE0))[i] = 0;
        }
    }
    *(s32 *)(menu + 0x120) = *(s32 *)(desc + 0x50);
    if (*(s32 *)(menu + 0x120) > 0x100) {
        *(s32 *)(menu + 0x120) = 0x100;
    }
    for (i = 0; i < *(s32 *)(menu + 0x120); i++) {
        obj = (*(u8 ***)(desc + 0x54))[i];
        if (obj != 0) {
            ((u8 **)(menu + 0x124))[i] = obj;
            if (*(s32 *)(obj + 4) != 3) {
                (*(void (**)(void *, s32, s32))(*(u8 **)(obj + 0x58) + 0x20))(obj, 0, 0);
            }
        } else {
            ((u8 **)(menu + 0x124))[i] = 0;
        }
    }
    *(s32 *)(menu + 0x524) = *(s32 *)(desc + 0x58);
    *(s32 *)(menu + 0x52C) = *(s32 *)(desc + 0x5C);
    *(u8 *)(menu + 0x530) = 1;
    *(u8 *)(menu + 0x531) = 1;
}
