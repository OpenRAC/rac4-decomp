/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

/* Returns 1 when a form field's value is the empty string. */
s32 ui_form_field_is_value_empty(char *field) {
    return **(char**)(field+4)==0;
}
