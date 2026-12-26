#include "common.h"
#include "names/levels.h"

extern s32 func_L00_006F3958(void *);
extern s32 weapon_pickup_event0_pending(void *object);

// Return 1 when the object's state allows the action and the optional target check passes.
s32 weapon_pickup_can_be_taken(u8 *obj, void *target, s32 check) {
    s32 result = 0;
    s32 state;
    u8 *p;
    u8 flag;

    if (*(s32 *)(obj + 0x25D4) != 0x14) {
        if (!(*(f32 *)(obj + 0x2E20) <= 0.0f)) {
            state = *(s32 *)(obj + 0x25CC);
            if (state != 0x39 && state != 0x68 && state != 0x6A && state != 0x76 && state != 0x7A &&
                state != 0x7B && state != 0x7E && state != 0x7F && state != 0x94 && state != 0x99) {
                if (func_L00_006F3958(obj) == 0) {
                    p = *(u8 **)(obj + 0x2EFC);
                    if (!(flag = (p != 0 && p[0x27B] != 0 && *(s32 *)(obj + 0x25CC) == 0x31))) {
                        if (*(s32 *)(obj + 0x2EF4) == 0) {
                            if (check == 0 || weapon_pickup_event0_pending(target) == 0) result = 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}
