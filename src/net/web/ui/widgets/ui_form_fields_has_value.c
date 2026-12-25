/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "core_string.h"
#include "net_registry.h"
#include "names/core.h"
#include "names/net.h"

/* Returns 1 when any of five form fields has a non-empty value. */
s32 ui_form_fields_has_value(const RegistryEntry *fields) {
    s32 i = 0;
loop:
    if (libc_strlen(ui_form_field_get_value(fields))) {
        return 1;
    }
    fields++;
    i++;
    if (i < 5) goto loop;
    return 0;
}
