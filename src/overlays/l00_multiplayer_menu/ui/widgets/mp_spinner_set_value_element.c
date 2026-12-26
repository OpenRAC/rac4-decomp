#include "common.h"
#include "names/levels.h"

/* Stores the value element handle. */
void mp_spinner_set_value_element(void *spinner, s32 element) {
    *(s32 *)((u8 *)spinner + 92) = element;
}
