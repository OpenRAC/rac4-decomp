#include "common.h"

/* Returns the on/off byte. */
u8 func_L00_00711610(void *row) {
    return *(u8 *)((u8 *)row + 92);
}
