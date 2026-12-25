/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "core_string.h"
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char ui_form_field_file_name[];

/* Returns 1 when the form field's name equals `name`. */
s32 ui_form_field_has_name(const RegistryEntry *field, const char *name)
{
    if (name == NULL) {
        assert_fail(ui_form_field_file_name, 0x36);
    }
    return libc_strcmp(name, field->name) == 0;
}
