#include "common.h"

/* Returns the word at 0x1C, the manager's active flag. */
s32 func_01EEF164(void *manager) {
    return *(s32 *)((u8 *)manager + 28);
}
