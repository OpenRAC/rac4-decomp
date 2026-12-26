#include "common.h"
#include "names/levels.h"

/* Returns the current value. */
s32 mp_spinner_get_value(void *spinner) {
    return *(s32 *)((u8 *)spinner + 96);
}
