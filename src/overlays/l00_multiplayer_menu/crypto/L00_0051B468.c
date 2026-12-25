#include "common.h"

extern u8 D_0049FDF0[];

/* Returns one of the digest method descriptors registered at startup. */
u32 func_L00_0051B468(void) {
    return (u32)D_0049FDF0;
}
