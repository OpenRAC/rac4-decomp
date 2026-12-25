#include "common.h"

/* Returns the manager's frame rate byte (+0x84 of its data), probably frames per second. */
u8 func_00500DF0(u8 *manager) {
    return *(u8 *)(*(u8 **)(manager + 4) + 0x84);
}
