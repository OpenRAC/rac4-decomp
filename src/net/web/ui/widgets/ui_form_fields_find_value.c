/* cflags: @ee296 -O2 -G0 -falign-loops=1 -mno-split-addresses -fno-schedule-insns */
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char ui_form_field_file_name[];

/* Returns the value of the field called `name` among five form fields, or NULL. */
const char *ui_form_fields_find_value(const RegistryEntry *fields, const char *name)
{
    s32 i;
    s32 found;
    if (name == NULL) {
        assert_fail(ui_form_field_file_name, 0xAC);
    }
    i = 0;
    do {
        found = ui_form_field_has_name(fields, name);
        i++;
        if (found != 0) {
            return ui_form_field_get_value(fields);
        }
        fields++;
    } while (i < 5);
    return NULL;
}
