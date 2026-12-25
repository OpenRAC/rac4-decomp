#include "common.h"

/* Returns the half-word at +0x114. */
u16 func_01F07688(void *arg0) {
    return *(u16 *)((u8 *)arg0 + 276);
}
