#include "common.h"
#include "names/levels.h"

/* Stores the value element handle. */
void mp_text_field_set_value_element(void *field, s32 element) {
    *(s32 *)((u8 *)field + 92) = element;
}
