#include "common.h"

/* Returns the total size of the record block. */
u16 func_01EDAFF8(void *record) {
    return *(u16 *)((u8 *)record + 10);
}
