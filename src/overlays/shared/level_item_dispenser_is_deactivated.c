#include "common.h"
#include "names/levels.h"

extern u8 *func_00516F88(void);

/* Returns 1 when the moby given by func_00516F88 is in state 3. */
s32 level_item_dispenser_is_deactivated(void) {
    return (*(u8 *)(func_00516F88() + 0x20) ^ 3) == 0;
}
