#include "common.h"
#include "names/levels.h"

extern s32 func_L00_006F3958(void *);
extern s32 func_L00_00700708();
extern s32 weapon_pickup_event0_pending(void *object);

// Return 1 when the object may act on the other and one of the other's flagged slots 1..19 fails func_L00_00700708.
s32 weapon_pickup_has_new_weapon(u8 *obj, u8 *other) {
    u8 *linked;
    s32 ok;
    s32 state;
    s32 i;
    u8 *p;
    u8 flag;

    p = *(u8 **)(obj + 0x2EFC);
    linked = *(u8 **)(other + 0xAC);
    ok = 0;
    if (!(flag = (p != 0) ? (p[0x27B] != 0 && *(s32 *)(obj + 0x25CC) == 0x31) : 0) &&
        *(s32 *)(obj + 0x25D4) != 0x14 && !(*(f32 *)(obj + 0x2E20) <= 0.0f)) {
        state = *(s32 *)(obj + 0x25CC);
        if (state != 0x39 && state != 0x68 && state != 0x6A && state != 0x76 && state != 0x7A &&
            state != 0x7B && state != 0x7E && state != 0x7F && state != 0x94 && state != 0x99 &&
            func_L00_006F3958(obj) == 0 && *(s32 *)(obj + 0x2EF4) == 0) {
            ok = weapon_pickup_event0_pending(other) == 0;
        }
    }
    if (ok) {
        for (i = 1; i < 0x14; i++) {
            if ((*(s32 *)(linked + 0xC) >> i) & 1) {
                if ((u8)func_L00_00700708(*(void **)(obj + 0x26E4), i) == 0) return 1;
            }
        }
    }
    return 0;
}
