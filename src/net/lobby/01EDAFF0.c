#include "common.h"

/* Returns the number of records. */
u16 func_01EDAFF0(void *record) {
    return *(u16 *)((u8 *)record + 8);
}
