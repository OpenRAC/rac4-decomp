#include "common.h"

extern u8 *D_L01_003660F8[];
extern void func_00474368(void *, s32, s32);

/* Find a linked player state that requires changing the object's state to five. */
s32 func_L01_0044B218(u8 *object) {
    u8 *player;
    s32 i;

    if (object[0x20] != 1) {
        return 1;
    }
    /* The loop's last read-ahead stays in the overlay's mapped table storage. */
    for (i = 0, player = D_L01_003660F8[0]; i < 10; player = D_L01_003660F8[++i]) {
        if (player != 0 && *(u8 **)(player + 0x2EC) == object &&
            *(s32 *)(player + 0x2F0) >= 3) {
            func_00474368(object, 5, -1);
            return 1;
        }
    }
    return 0;
}
