#include "common.h"

/* Returns the byte at +0x11E of the object. */
u8 func_L00_0071A3B0(void *object) {
    return *(u8 *)((u8 *)object + 286);
}
