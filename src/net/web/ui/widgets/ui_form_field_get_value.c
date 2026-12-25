/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char ui_form_field_file_name[];

/* Returns a form field's value string; a missing one asserts. */
const char *ui_form_field_get_value(const RegistryEntry *field)
{
    if (field->value == NULL) {
        assert_fail(ui_form_field_file_name, 0x2A);
    }
    return field->value;
}
