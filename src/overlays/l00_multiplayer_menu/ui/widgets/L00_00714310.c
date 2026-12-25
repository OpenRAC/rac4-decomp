#include "common.h"

/* Returns the active byte. */
u8 func_L00_00714310(u8 *list) {
    return *(u8 *)(list + 0x10E78);
}
