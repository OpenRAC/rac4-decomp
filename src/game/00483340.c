#include "common.h"

/* Returns byte field 0x33 of the object from func_004765F0, or 0. */
extern s32 func_004765F0(void *);

u8 func_00483340(void *object) {
    u8 *p = (u8 *)func_004765F0(object);

    if (p == 0) {
        return 0;
    }
    return p[0x33];
}
