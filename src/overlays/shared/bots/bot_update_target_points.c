#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void target_list_update(void *p);

/* Refresh the linked state's cached quads at +0x5D0/+0x5E0 from its current target. */
void bot_update_target_points(u8 *obj) {
    u8 *s = *(u8 **)(obj + 0xAC);
    u8 *t;
    s32 i;

    target_list_update(obj);
    t = *(u8 **)(s + 0x320);
    if (t != 0) {
        *(u128 *)(s + 0x5D0) = *(u128 *)(s + 0x310);
        *(u128 *)(s + 0x5E0) = *(u128 *)(t + 0xF0);
        s[0x61B] = 1;
    } else {
        i = *(s32 *)(s + 0x334);
        if (i >= 0) {
            t = *(u8 **)((u32)s + (i << 2) + 0x360);
            if (t != 0) {
                *(u128 *)(s + 0x5D0) = *(u128 *)(t + 0x10);
                *(u128 *)(s + 0x5E0) = *(u128 *)(t + 0xF0);
                s[0x61B] = 1;
            }
        }
    }
}
