#include "common.h"

/* Returns the HTTP status of a download buffer. */
s32 func_01F0C834(void *sink) {
    return *(s32 *)((u8 *)sink + 4);
}
